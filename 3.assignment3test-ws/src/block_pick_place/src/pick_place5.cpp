#include <ros/ros.h>
#include <geometry_msgs/Point.h>
#include <geometry_msgs/PoseStamped.h>
#include <franka_ros_example/frankX_move.h>
#include <franka_ros_example/frankX_gripper.h>


geometry_msgs::PoseStamped current_block_pos;
bool block_detected = false;

void blockCallback(const geometry_msgs::PoseStamped::ConstPtr& msg) {
    current_block_pos = *msg;
    block_detected = true;
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "pick_place");
    ros::NodeHandle nh;


    // Service clients for robot and gripper
    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");
    ros::ServiceClient gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");

    // Subscribe to block position
    ros::Subscriber block_sub = nh.subscribe("block_pose", 1, blockCallback);

    // Wait for block detection
    ros::Rate rate(10);
    ROS_INFO("Waiting for block detection...");
    while (ros::ok() && !block_detected) {
        ros::spinOnce();
        rate.sleep();
    }
    // Print original camera coordinates
    ROS_INFO("Original camera frame coordinates:");
    ROS_INFO("  x: %.3f m", current_block_pos.pose.position.x);
    ROS_INFO("  y: %.3f m", current_block_pos.pose.position.y); 
    ROS_INFO("  z: %.3f m", current_block_pos.pose.position.z);


    franka_ros_example::frankX_move move_srv;
    franka_ros_example::frankX_gripper gripper_srv;
    /*
     x-axis 0.050 is value from camera to middle of gripper along x-axis difference
     and the z-axis 0.065 is from camera to gripper along z-axis difference
    */
    double x_axis= 0.050;
    double z_axis= 0.065;

    //from gripper center to fingers is 10 cm
    double gripperToFingers = 0.010;

    //The z axis values from gripper center to base 0 is 0.590 m
    double gripperToBase0= 0.590;


    // 1. Move above the block
    // move_srv.request.x = (0.307 + (x_axis + current_block_pos.pose.position.x))-0.045;
    move_srv.request.x = (0.307 + (x_axis + current_block_pos.pose.position.x))-0.055;
    move_srv.request.y = current_block_pos.pose.position.y;
    move_srv.request.z = (gripperToBase0 - (current_block_pos.pose.position.z + z_axis))-gripperToBase0;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.05;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;  

    //Transform to base coordinates
    ROS_INFO("Transformed base frame coordinates:");
    ROS_INFO("  x: %.3f m", move_srv.request.x);
    ROS_INFO("  y: %.3f m", move_srv.request.y);
    ROS_INFO("  z: %.3f m", move_srv.request.z);
    

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the arm above the block.");
    } else {
        ROS_ERROR("Failed to move above the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // // 2. Open the gripper
    // gripper_srv.request.option = "release";
    // gripper_srv.request.move_width = 0.08;
    // gripper_srv.request.clamp_width = 0.0;
    // gripper_srv.request.release_width = 0.08;

    // if (gripper_client.call(gripper_srv)) {
    //     ROS_INFO("Opened the gripper.");
    // } else {
    //     ROS_ERROR("Failed to open gripper.");
    //     return 1;
    // }
    // ros::Duration(1.0).sleep();

    // // 3. Move down to the block
    // move_srv.request.z = current_block_pos.pose.position.z;
    // move_srv.request.elbow = 0.0;        
    // move_srv.request.force_limit = 5.0;  
    // if (move_client.call(move_srv)) {
    //     ROS_INFO("Moved the arm down to the block.");
    // } else {
    //     ROS_ERROR("Failed to move down to the block.");
    //     return 1;
    // }
    // ros::Duration(1.0).sleep();

    // 4. Clamp the block
    gripper_srv.request.option = "clamp";
    gripper_srv.request.move_width = 0.0;
    gripper_srv.request.clamp_width = 0.027; // adjust for the block
    gripper_srv.request.release_width = 0.0;

    if (gripper_client.call(gripper_srv)) {
        ROS_INFO("Closed the gripper to grab the block.");
    } else {
        ROS_ERROR("Failed to clamp the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 5. Lift the block
    move_srv.request.z = current_block_pos.pose.position.z + 0.10;
    move_srv.request.elbow = 0.0;        
    move_srv.request.force_limit = 5.0;  
    if (move_client.call(move_srv)) {
        ROS_INFO("Lifted the block.");
    } else {
        ROS_ERROR("Failed to lift the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // ----- PLACE -----
    // 6. Move above the place tray (example coordinates)
    move_srv.request.x = 0.504103;
    move_srv.request.y = 0.219654;
    move_srv.request.z = 0.2;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;        
    move_srv.request.force_limit = 5.0;  

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved above the place tray.");
    } else {
        ROS_ERROR("Failed to move above the place tray.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 7. Lower to the tray
    move_srv.request.z = 0.055348; // Tray height (adjust for the tray)
    
    if (move_client.call(move_srv)) {
        ROS_INFO("Lowered to the tray.");
    } else {
        ROS_ERROR("Failed to lower to tray.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 8. Release the block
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

    // 9. Lift the gripper back up
    move_srv.request.z = 0.2;
    if (move_client.call(move_srv)) {
        ROS_INFO("Lifted the gripper after placing the block.");
    } else {
        ROS_ERROR("Failed to lift after placing.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    ROS_INFO("Pick and Place completed successfully!");
    return 0;
}