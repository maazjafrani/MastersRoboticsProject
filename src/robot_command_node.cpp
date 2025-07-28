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
#include <sstream>
#include <ros/package.h>
#include <connect4/SendRobotCommand.h>

std::atomic<bool> image_saved(false);

void imageCallback(const sensor_msgs::ImageConstPtr& msg) {
    try {
        cv_bridge::CvImagePtr cv_ptr = cv_bridge::toCvCopy(msg, sensor_msgs::image_encodings::BGR8);
        std::string save_path = ros::package::getPath("connect4") + "/src/pics/robot_board_image.png";
        cv::imwrite(save_path, cv_ptr->image);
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
    int chip_index = 0;
    int column_index = 0;
};

// Helper to parse command string for pick_and_place
RobotCommandJob parseCommand(const std::string& cmd_str) {
    RobotCommandJob job;
    std::istringstream iss(cmd_str);
    iss >> job.command;
    if (job.command == "pick_and_place") {
        iss >> job.chip_index >> job.column_index;
    }
    ROS_INFO("[RobotCommandNode] parseCommand: raw='%s' parsed command='%s' chip_index=%d column_index=%d", cmd_str.c_str(), job.command.c_str(), job.chip_index, job.column_index);
    return job;
}

bool handleRobotCommand(connect4::SendRobotCommand::Request& req,
                        connect4::SendRobotCommand::Response& res,
                        ros::NodeHandle& nh) {
    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");
    ros::ServiceClient gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");
    franka_ros_example::frankX_move move_srv;
    franka_ros_example::frankX_gripper gripper_srv;
    RobotCommandJob job = parseCommand(req.command);
    std::string dummy;
    ROS_INFO("[RobotCommandNode] Service received command: '%s' (chip_index=%d, column_index=%d)", job.command.c_str(), job.chip_index, job.column_index);
    bool ok = true;
    if (job.command == "move_to_board") {
        ok &= move_robot(move_client, move_srv, 0.40, -0.1, 0.35, 1.5708, -1.5708, 0.0, 0.10, 0.0, 10.0, "Moving to safe height...", dummy);
        ros::Duration(1.0).sleep();
        ok &= move_robot(move_client, move_srv, 0.40, -0.1, 0.15, 1.5708, -1.5708, 0.0, 0.10, 0.0, 10.0, "Moving down to checkerboard pose...", dummy);
        ros::Duration(1.0).sleep();
        res.success = ok;
        res.message = ok ? "move_to_board completed" : "move_to_board failed";
    } else if (job.command == "capture_image") {
        ROS_INFO("[RobotCommandNode] Starting image capture...");
        image_saved = false;
        image_transport::ImageTransport it(nh);
        image_transport::Subscriber sub = it.subscribe("/camera/color/image_raw", 1, imageCallback);
        while (ros::ok() && !image_saved) { ros::spinOnce(); ros::Duration(0.1).sleep(); }
        ros::Duration(3.0).sleep();
        res.success = true;
        res.message = "capture_image completed";
    } else if (job.command == "move_home") {
        ok &= move_robot(move_client, move_srv, 0.3, 0.0, 0.490, 0.0, 0.0, 0.0, 0.10, 0.0, 10.0, "Returning to initial position...", dummy);
        res.success = ok;
        res.message = ok ? "move_home completed" : "move_home failed";
    } else if (job.command == "pick_and_place") {
        // Parameters
        double x_pick = 0.705;
        double y_pick_base = -0.07;
        double y_pick = y_pick_base - ((job.chip_index ) * 0.0346);
        double z_pick_base = 0.072;
        double z_pick = z_pick_base + ((job.chip_index ) * 0.005);
        double x_place_base = 0.51; // first column
        double y_place = 0.335;
        double x_place = x_place_base - (job.column_index * 0.035);
        double z_place = 0.34;
        ok &= move_robot(move_client, move_srv, x_pick, y_pick, z_pick, 1.5708, 0.0, 0.0, 0.10, 0.0, 10.0, "Moving above selected chip...", dummy);
        ros::Duration(1.0).sleep();
        ok &= gripper_action(gripper_client, gripper_srv, "clamp", 0.0, 0.001, 0.0, "Clamping the block...", dummy);
        ros::Duration(1.0).sleep();
        ok &= move_robot(move_client, move_srv, x_pick, y_pick, 0.2, 1.5708, 0.0, 0.0, 0.10, 0.0, 10.0, "Move up along z-axis", dummy);
        ros::Duration(2.0).sleep();
        ok &= move_robot(move_client, move_srv, x_place, y_place, z_place, 0.0, 0.0, 0.0, 0.10, 0.0, 10.0, "Moving above the place location...", dummy);
        ros::Duration(2.0).sleep();
        ok &= gripper_action(gripper_client, gripper_srv, "release", 0.08, 0.0, 0.08, "Releasing the block...", dummy);
        ros::Duration(1.0).sleep();
        ok &= move_robot(move_client, move_srv, x_place, y_place, 0.4, 0.0, 0.0, 0.0, 0.10, 0.0, 10.0, "Moving up a little bit for safty...", dummy);
        ros::Duration(1.0).sleep();
        res.success = ok;
        res.message = ok ? "pick_and_place completed" : "pick_and_place failed";
    } else {
        res.success = false;
        res.message = "Unknown command: " + job.command;
    }
    ROS_INFO("[RobotCommandNode] Service response: success=%d, message=%s", res.success, res.message.c_str());
    return true;
}

int main(int argc, char **argv) {
    ros::init(argc, argv, "robot_command_node");
    ros::NodeHandle nh;
    ros::ServiceServer service = nh.advertiseService<connect4::SendRobotCommand::Request, connect4::SendRobotCommand::Response>(
        "send_robot_command",
        boost::bind(&handleRobotCommand, _1, _2, boost::ref(nh))
    );
    ROS_INFO("Robot command service node is ready.");
    ros::spin();
    return 0;
}
