#include <ros/ros.h>
#include <franka_ros_example/frankX_move.h>
#include <franka_ros_example/frankX_gripper.h>

int main(int argc, char** argv) {
    ros::init(argc, argv, "pick_place_hardcoded");
    ros::NodeHandle nh;

    // Service clients
    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");
    ros::ServiceClient gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");

    franka_ros_example::frankX_move move_srv;
    franka_ros_example::frankX_gripper gripper_srv;

    // 1. Move above the block to its center
    move_srv.request.x = 0.340;
    move_srv.request.y = 0.221;
    move_srv.request.z = 0.087;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the arm above the block to block's center.");
    } else {
        ROS_ERROR("Failed to move above the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    


    // 2. Close the gripper to grasp the block
    gripper_srv.request.option = "clamp";
    gripper_srv.request.move_width = 0.05;
    gripper_srv.request.clamp_width = 0.010;
    gripper_srv.request.release_width = 0.0;

    if (gripper_client.call(gripper_srv)) {
        ROS_INFO("Closed the gripper to grasp the block.");
    } else {
        ROS_ERROR("Failed to close gripper.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 3. Lift the block
    move_srv.request.x = 0.407;
    move_srv.request.y = 0.0;
    move_srv.request.z = 0.390;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Lifted the block.");
    } else {
        ROS_ERROR("Failed to lift the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 4. Move to a different location by changing y value
    move_srv.request.x = 0.407;
    move_srv.request.y = 0.100;
    move_srv.request.z = 0.390;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved to a different location by changing y value.");
    } else {
        ROS_ERROR("Failed to move to place location.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 5. Move down to place the block
    move_srv.request.x = 0.407;
    move_srv.request.y = 0.100;
    move_srv.request.z = 0.080;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved to a different location by changing y value.");
    } else {
        ROS_ERROR("Failed to move to place location.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 6. Open the gripper to release the block
    gripper_srv.request.option = "release";
    gripper_srv.request.move_width = 0.0;
    gripper_srv.request.clamp_width = 0.0;
    gripper_srv.request.release_width = 0.05;

    if (gripper_client.call(gripper_srv)) {
        ROS_INFO("Opened the gripper to release the block.");
    } else {
        ROS_ERROR("Failed to open gripper for release.");
        return 1;
    }
    ros::Duration(1.0).sleep();

    // 7. Move arm back to initial position
    move_srv.request.x = 0.307;
    move_srv.request.y = 0.0;
    move_srv.request.z = 0.490;
    move_srv.request.a = 0.0;
    move_srv.request.b = 0.0;
    move_srv.request.c = 0.0;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;

    if (move_client.call(move_srv)) {
        ROS_INFO("Returned to initial position.");
    } else {
        ROS_ERROR("Failed to return to initial position.");
        return 1;
    }

    ROS_INFO("Pick and place sequence completed.");
    return 0;
}
