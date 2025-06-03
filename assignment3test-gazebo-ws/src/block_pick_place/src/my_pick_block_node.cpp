#include <ros/ros.h>
#include <geometry_msgs/Point.h>
#include <franka_ros_example/frankX_move.h>
#include <franka_ros_example/frankX_gripper.h>

geometry_msgs::Point current_block_pos;
bool block_detected = false;

void blockCallback(const geometry_msgs::Point::ConstPtr& msg) {
    current_block_pos = *msg;
    block_detected = true;
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "my_pick_block_node");
    ros::NodeHandle nh;

    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");
    ros::ServiceClient gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");

    ros::Subscriber block_sub = nh.subscribe("block_position", 1, blockCallback);

    // Wait for block detection
    ros::Rate rate(10);
    ROS_INFO("Waiting for block detection...");
    while (ros::ok() && !block_detected) {
        ros::spinOnce();
        rate.sleep();
    }
    ROS_INFO("Block detected at: x=%.3f, y=%.3f, z=%.3f", current_block_pos.x, current_block_pos.y, current_block_pos.z);

    franka_ros_example::frankX_move move_srv;
    franka_ros_example::frankX_gripper gripper_srv;

    // 1. Move above the block
    move_srv.request.x = current_block_pos.x;
    move_srv.request.y = current_block_pos.y;
    move_srv.request.z = 0.2;      // Height above block
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.8;

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the arm above the block!!!");
    } else {
        ROS_ERROR("Failed to move above the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 2. Open the gripper
    gripper_srv.request.option = "release";
    gripper_srv.request.move_width = 0.08;
    gripper_srv.request.clamp_width = 0.0;
    gripper_srv.request.release_width = 0.08;

    if (gripper_client.call(gripper_srv)) {
        ROS_INFO("Opened the Gripper to grab the block!!!");
    } else {
        ROS_ERROR("Failed to open gripper.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 3. Move down to the block
    move_srv.request.z = current_block_pos.z; // Block height (center of block)

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the arm to the center of block to grab it!!!");
    } else {
        ROS_ERROR("Failed to move down to the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 4. Clamp the block
    gripper_srv.request.option = "clamp";
    gripper_srv.request.move_width = 0.0;
    gripper_srv.request.clamp_width = 0.027;
    gripper_srv.request.release_width = 0.0;

    if (gripper_client.call(gripper_srv)) {
        ROS_INFO("Closing the gripper/clamp to grab the block!!!");
    } else {
        ROS_ERROR("Failed to clamp the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 5. Lift the block
    move_srv.request.z = 0.2; // Lift back up

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the arm back up and lifting the block!!!");
    } else {
        ROS_ERROR("Failed to lift the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    ROS_INFO("Block picked successfully!");

    // ----- PLACE -----

    // 6. Move above the place tray (hardcoded example)
    move_srv.request.x = 0.504103;
    move_srv.request.y = 0.219654;
    move_srv.request.z = 0.2; // Above tray
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.8;

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the arm above the place_tray while lifting the block!!!");
    } else {
        ROS_ERROR("Failed to move above the place tray.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 7. Lower to the tray
    move_srv.request.z = 0.055348; // Same height as block center

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the arm down with the block to place it!!!");
    } else {
        ROS_ERROR("Failed to move down to the place tray.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 8. Release the block
    gripper_srv.request.option = "release";
    gripper_srv.request.move_width = 0.08;
    gripper_srv.request.clamp_width = 0.0;
    gripper_srv.request.release_width = 0.08;

    if (gripper_client.call(gripper_srv)) {
        ROS_INFO("Opening the gripper to release the block after placing it!!!");
    } else {
        ROS_ERROR("Failed to release the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 9. Lift the gripper back up
    move_srv.request.z = 0.2;

    if (move_client.call(move_srv)) {
        ROS_INFO("After placing the block moving the arm back up!!!");
    } else {
        ROS_ERROR("Failed to lift after placing.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    ROS_INFO("Pick and Place completed successfully!");
    return 0;
}
