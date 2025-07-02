#include <ros/ros.h>
#include <std_srvs/Empty.h>
#include <franka_ros_example/frankX_move.h>
#include <franka_ros_example/frankX_gripper.h>
#include <image_transport/image_transport.h>
#include <sensor_msgs/Image.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/highgui/highgui.hpp>
#include <string>

// Global flag and node handle for image saving
bool image_saved = false;

// Callback to save the first image received
void imageCallback(const sensor_msgs::ImageConstPtr& msg) {
    if (image_saved) return; // Only save one image

    try {
        cv::Mat img = cv_bridge::toCvShare(msg, "bgr8")->image;
        std::string filename = "/home/redcobras/tmp_images/checkerboard_image.png";
        if (cv::imwrite(filename, img)) {
            ROS_INFO("Saved one image to %s", filename.c_str());
            image_saved = true;
        } else {
            ROS_ERROR("Failed to save image to %s", filename.c_str());
        }
    } catch (cv_bridge::Exception& e) {
        ROS_ERROR("cv_bridge exception: %s", e.what());
    }
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "tasksheet4_pick_place");
    ros::NodeHandle nh;

    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");
    ros::ServiceClient gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");

    // 1. Move to checkerboard pose (hardcoded example values)
    franka_ros_example::frankX_move move_srv;
    franka_ros_example::frankX_gripper gripper_srv;

    // move_srv.request.x = 0.40;
    // move_srv.request.y = -0.10;
    // move_srv.request.z = 0.35;
    // move_srv.request.a = 1.5708;
    // move_srv.request.b = -1.5708;
    // move_srv.request.c = 0.0;
    // move_srv.request.speed = 0.05;
    // move_srv.request.elbow = 0.0;
    // move_srv.request.force_limit = 10.0;
    // if (!move_client.call(move_srv)) { 
    //     ROS_ERROR("Failed to move to safe height"); 
    //     return 1; 
    // }
    // ros::Duration(1.0).sleep();

    // //2. Move down to checkerboard with final orientation
    // move_srv.request.x = 0.40;
    // move_srv.request.y = -0.10;
    // move_srv.request.z = 0.15;
    // move_srv.request.speed = 0.05;
    // move_srv.request.elbow = 0.0;
    // move_srv.request.force_limit = 10.0;
    // if (!move_client.call(move_srv)) { 
    //     ROS_ERROR("Failed to move down to checkerboard pose"); 
    //     return 1; 
    // }
    // ros::Duration(1.0).sleep();

   


    // // 3. Subscribe to camera and save one image
    // ROS_INFO("Waiting for camera image to save...");
    // image_transport::ImageTransport it(nh);
    // image_transport::Subscriber sub = it.subscribe("/camera/color/image_raw", 1, imageCallback);

    // // Wait until image is saved before continuing
    // while (ros::ok() && !image_saved) {
    //     ros::spinOnce();
    //     ros::Duration(0.1).sleep();
    // }
    // ros::Duration(1.0).sleep(); // Just to be sure the image is written


    // //4. Move back to initial/home pose
    // move_srv.request.x = 0.307;
    // move_srv.request.y = 0.0;
    // move_srv.request.z = 0.490;
    // move_srv.request.a = 0.0;
    // move_srv.request.b = 0.0;
    // move_srv.request.c = 0.0;
    // move_srv.request.speed = 0.10;
    // move_srv.request.elbow = 0.0;
    // move_srv.request.force_limit = 10.0;

    // if (move_client.call(move_srv)) {
    //     ROS_INFO("Returned to initial position.");
    // } else {
    //     ROS_ERROR("Failed to return to initial position.");
    //     return 1;
    // }

    // ros::Duration(2.0).sleep(); 

    //5. Move above pieces fixed pick position
    move_srv.request.x = 0.68;  // Fixed pick X
    move_srv.request.y = 0.028;   // Y
    move_srv.request.z = 0.072;  // Z (above pieces)
    move_srv.request.a = 1.5708; // roll
    move_srv.request.b = 0.0;   // pitch
    move_srv.request.c = 0.0;   // yaw
    move_srv.request.speed = 0.04;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 10.0;

    ROS_INFO("Moving above pieces to fixed pick position...");
    if (!move_client.call(move_srv)) {
        ROS_ERROR("Failed to move above pieces");
        return 1;
    }
    ros::Duration(1.0).sleep();


    //6. Clamp the piece to pick the piece up:

    gripper_srv.request.option = "clamp";

    gripper_srv.request.move_width = 0.0;

    gripper_srv.request.clamp_width = 0.001;

    gripper_srv.request.release_width = 0.0;
    

 

    if (gripper_client.call(gripper_srv)) {

        ROS_INFO("Closed the gripper to grab the block.");

    } else {

        ROS_ERROR("Failed to clamp the block.");

        return 1;

    }

    ros::Duration(1.0).sleep();




    //7. Move up along z axis first to pick the piece up:

    move_srv.request.z = 0.15;
    move_srv.request.speed = 0.05;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 10.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Move up along z-axis");
    } else {
        ROS_ERROR("Failed to move up along zaxis");
        return 1;
    }

    ros::Duration(2.0).sleep(); 


    //8. Move back to initial/home pose
    move_srv.request.x = 0.307;
    move_srv.request.y = 0.0;
    move_srv.request.z = 0.490;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 10.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Returned to initial position.");
    } else {
        ROS_ERROR("Failed to return to initial position.");
        return 1;
    }

    ros::Duration(2.0).sleep(); 


    //8. Move above the place location:
    // move_srv.request.x = 0.307;
    move_srv.request.x = 0.342;
    move_srv.request.y = 0.26;
    move_srv.request.z = 0.330;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 10.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Returned to initial position.");
    } else {
        ROS_ERROR("Failed to return to initial position.");
        return 1;
    }

    ros::Duration(2.0).sleep(); 


     //9. Release the piece:

     gripper_srv.request.option = "release";

     gripper_srv.request.move_width = 0.08;
 
     gripper_srv.request.clamp_width = 0.0;
 
     gripper_srv.request.release_width = 0.08;
 
  
 
     if (gripper_client.call(gripper_srv)) {
 
         ROS_INFO("Released the block.");
 
     } else {
 
         ROS_ERROR("Failed to release the block.");
 
         return 1;
 
     }
 
     ros::Duration(1.0).sleep();


     //10. Move back to initial/home pose
    move_srv.request.x = 0.307;
    move_srv.request.y = 0.0;
    move_srv.request.z = 0.490;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 10.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Returned to initial position.");
    } else {
        ROS_ERROR("Failed to return to initial position.");
        return 1;
    }

    ros::Duration(2.0).sleep(); 


   

    return 0;
}
