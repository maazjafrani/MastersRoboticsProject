#include <ros/ros.h>
#include "connect4/RobotCommand.h" 
#include <franka_ros_example/frankX_move.h>
#include <franka_ros_example/frankX_gripper.h>
#include <sensor_msgs/Image.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/highgui/highgui.hpp>
#include <image_transport/image_transport.h>
#include <atomic>
#include <string>
#include <queue>
#include <mutex>
#include <thread>
#include <condition_variable>

std::atomic<bool> image_saved(false);

void imageCallback(const sensor_msgs::ImageConstPtr& msg) {
    try {
        cv_bridge::CvImagePtr cv_ptr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::BGR8);
        cv::imwrite("/tmp/robot_board_image.png", cv_ptr->image);
        image_saved = true;
        ROS_INFO("Image saved to /tmp/robot_board_image.png");
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("cv_bridge exception: %s", e.what());
    }
}

// Helper for moving the robot
bool move_robot(ros::ServiceClient& move_client, franka_ros_example::frankX_move& move_srv, double x, double y, double z, double a, double b, double c, double speed, double elbow, double force_limit, const std::string& info_msg, std::string& error_msg) {
    move_srv.request.x = x;
    move_srv.request.y = y;
    move_srv.request.z = z;
    move_srv.request.a = a;
    move_srv.request.b = b;
    move_srv.request.c = c;
    move_srv.request.speed = speed;
    move_srv.request.elbow = elbow;
    move_srv.request.force_limit = force_limit;
    ROS_INFO("%s", info_msg.c_str());
    if (!move_client.call(move_srv)) {
        ROS_ERROR("%s", error_msg.c_str());
        return false;
    }
    return true;
}

// Helper for gripper actions
bool gripper_action(ros::ServiceClient& gripper_client, franka_ros_example::frankX_gripper& gripper_srv, const std::string& option, double move_width, double clamp_width, double release_width, const std::string& info_msg, std::string& error_msg) {
    gripper_srv.request.option = option;
    gripper_srv.request.move_width = move_width;
    gripper_srv.request.clamp_width = clamp_width;
    gripper_srv.request.release_width = release_width;
    ROS_INFO("%s", info_msg.c_str());
    if (!gripper_client.call(gripper_srv)) {
        ROS_ERROR("%s", error_msg.c_str());
        return false;
    }
    return true;
}

struct RobotCommandJob {
    std::string command;
};

std::queue<RobotCommandJob> command_queue;
std::mutex queue_mutex;
std::condition_variable queue_cv;
bool running = true;

void commandProcessor(ros::NodeHandle& nh) {
    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");
    ros::ServiceClient gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");
    franka_ros_example::frankX_move move_srv;
    franka_ros_example::frankX_gripper gripper_srv;
    while (running && ros::ok()) {
        RobotCommandJob job;
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            queue_cv.wait(lock, []{ return !command_queue.empty() || !running; });
            if (!running) break;
            job = command_queue.front();
            command_queue.pop();
        }
        // Reuse the logic from handle_robot_command for each command
        std::string dummy;
        if (job.command == "move_to_board") {
            move_robot(move_client, move_srv, 0.40, -0.10, 0.35, 1.5708, -1.5708, 0.0, 0.05, 0.0, 10.0, "Moving to safe height...", dummy);
            ros::Duration(1.0).sleep();
            move_robot(move_client, move_srv, 0.40, -0.10, 0.15, 1.5708, -1.5708, 0.0, 0.05, 0.0, 10.0, "Moving down to checkerboard pose...", dummy);
            ros::Duration(1.0).sleep();
        } else if (job.command == "capture_image") {
            image_saved = false;
            image_transport::ImageTransport it(nh);
            image_transport::Subscriber sub = it.subscribe("/camera/color/image_raw", 1, imageCallback);
            while (ros::ok() && !image_saved) { ros::spinOnce(); ros::Duration(0.1).sleep(); }
            ros::Duration(1.0).sleep();
        } else if (job.command == "move_home") {
            move_robot(move_client, move_srv, 0.307, 0.0, 0.490, 0.0, 0.0, 0.0, 0.10, 0.0, 10.0, "Returning to initial position...", dummy);
        } else if (job.command == "pick_and_place") {
            // 1. Move above pieces fixed pick position
            move_robot(move_client, move_srv, 0.68, 0.028, 0.072, 1.5708, 0.0, 0.0, 0.04, 0.0, 10.0, "Moving above pieces to fixed pick position...", dummy);
            ros::Duration(1.0).sleep();
            // 2. Clamp the piece
            gripper_action(gripper_client, gripper_srv, "clamp", 0.0, 0.001, 0.0, "Clamping the block...", dummy);
            ros::Duration(1.0).sleep();
            // 3. Move up along z axis
            move_robot(move_client, move_srv, 0.68, 0.028, 0.15, 1.5708, 0.0, 0.0, 0.05, 0.0, 10.0, "Move up along z-axis", dummy);
            ros::Duration(2.0).sleep();
            // 4. Move back to initial/home pose
            move_robot(move_client, move_srv, 0.307, 0.0, 0.490, 0.0, 0.0, 0.0, 0.10, 0.0, 10.0, "Returning to initial position...", dummy);
            ros::Duration(2.0).sleep();
            // 5. Move above the place location
            move_robot(move_client, move_srv, 0.342, 0.26, 0.330, 0.0, 0.0, 0.0, 0.10, 0.0, 10.0, "Moving above the place location...", dummy);
            ros::Duration(2.0).sleep();
            // 6. Release the piece
            gripper_action(gripper_client, gripper_srv, "release", 0.08, 0.0, 0.08, "Releasing the block...", dummy);
            ros::Duration(1.0).sleep();
        }
    }
}

// New topic callback to enqueue commands
void commandQueueCallback(const connect4::RobotCommand::ConstPtr& msg) {
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        command_queue.push(RobotCommandJob{msg->command});
    }
    queue_cv.notify_one();
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "robot_command_node");
    ros::NodeHandle nh;
    // Start the command processor thread
    std::thread processor(commandProcessor, std::ref(nh));
    // Subscribe to a topic for commands
    ros::Subscriber cmd_sub = nh.subscribe("robot_command_queue", 10, commandQueueCallback);
    ROS_INFO("Robot command queue node is ready.");
    ros::spin();
    // Shutdown
    running = false;
    queue_cv.notify_all();
    processor.join();
    return 0;
}
