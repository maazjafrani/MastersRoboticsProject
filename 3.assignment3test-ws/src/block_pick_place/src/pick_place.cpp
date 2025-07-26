#include <ros/ros.h>
#include <geometry_msgs/PoseStamped.h>
#include <franka_ros_example/frankX_move.h>
#include <franka_ros_example/frankX_gripper.h>
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <tf/transform_listener.h>
#include <cmath>

// State variables
geometry_msgs::PoseStamped surface_pos;
bool surface_detected = false;
geometry_msgs::PoseStamped current_pick_pos;
bool pick_detected = false;
geometry_msgs::PoseStamped current_place_pos;
bool place_detected = false;

// Callbacks
void surfaceCallback(const geometry_msgs::PoseStamped::ConstPtr& msg) {
    surface_pos = *msg;
    surface_detected = true;
    ROS_INFO("Surface pose received.");
}
void pickCallback(const geometry_msgs::PoseStamped::ConstPtr& msg) {
    current_pick_pos = *msg;
    pick_detected = true;
    ROS_INFO("Pick pose received.");
}
void placeCallback(const geometry_msgs::PoseStamped::ConstPtr& msg) {
    current_place_pos = *msg;
    place_detected = true;
    ROS_INFO("Place pose received.");
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "pick_place");
    ros::NodeHandle nh;

    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");
    ros::ServiceClient gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");

    // Subscribe to three topics: surface, pick, place
    ros::Subscriber surface_sub = nh.subscribe("surface_pose", 1, surfaceCallback);
    ros::Subscriber pick_sub = nh.subscribe("pick_pose", 1, pickCallback);
    ros::Subscriber place_sub = nh.subscribe("place_pose", 1, placeCallback);

    ros::Rate rate(10);

    // === Wait for surface click ===
    ROS_INFO("Click the surface next to the block to set pick_surface_z...");
    while (ros::ok() && !surface_detected) {
        ros::spinOnce();
        rate.sleep();
    }

    // === Wait for block top click ===
    ROS_INFO("Now click the top of the block to pick...");
    while (ros::ok() && !pick_detected) {
        ros::spinOnce();
        rate.sleep();
    }

    // === Print original camera coordinates ===
    ROS_INFO("Original camera frame coordinates:");
    ROS_INFO("  x: %.3f m", current_pick_pos.pose.position.x);
    ROS_INFO("  y: %.3f m", current_pick_pos.pose.position.y);
    ROS_INFO("  z: %.3f m", current_pick_pos.pose.position.z);

    // === TRANSFORMATION ===
    Eigen::Matrix4d T_gripper_camera;
    T_gripper_camera <<
        1, 0, 0,  0.050,
        0, 1, 0,  0.000,
        0, 0, 1,  0.065,
        0, 0, 0,  1;

    double gripper_x = 0.307;
    double gripper_y = 0.000;
    double gripper_z = 0.590;
    double roll = 3.141;
    double pitch = 0.001;
    double yaw = 0.0;

    Eigen::Matrix3d R;
    R = Eigen::AngleAxisd(roll, Eigen::Vector3d::UnitX()) *
        Eigen::AngleAxisd(pitch, Eigen::Vector3d::UnitY()) *
        Eigen::AngleAxisd(yaw, Eigen::Vector3d::UnitZ());

    Eigen::Matrix4d T_base_gripper = Eigen::Matrix4d::Identity();
    T_base_gripper.block<3,3>(0,0) = R;
    T_base_gripper(0,3) = gripper_x;
    T_base_gripper(1,3) = gripper_y;
    T_base_gripper(2,3) = gripper_z;

    // Final transform: camera -> base
    Eigen::Matrix4d T_base_camera = T_base_gripper * T_gripper_camera;

    // Transform surface, pick, and place points to base frame
    Eigen::Vector4d surface_camera;
    surface_camera << surface_pos.pose.position.x,
                      surface_pos.pose.position.y,
                      surface_pos.pose.position.z,
                      1.0;
    Eigen::Vector4d surface_base = T_base_camera * surface_camera;
    double pick_surface_z = surface_base(2);

    Eigen::Vector4d block_camera;
    block_camera << current_pick_pos.pose.position.x,
                    current_pick_pos.pose.position.y,
                    current_pick_pos.pose.position.z,
                    1.0;
    Eigen::Vector4d pick_pose = T_base_camera * block_camera;

    // === PICK ===
    const double gripper_finger_offset_Y = 0.040;

    franka_ros_example::frankX_move move_srv;
    franka_ros_example::frankX_gripper gripper_srv;

    //1. Move above block

    move_srv.request.x = pick_pose(0) - 0.0080;
    move_srv.request.y = pick_pose(1) + gripper_finger_offset_Y;
    move_srv.request.z = pick_pose(2);
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;

    //Pick coordinates in base:
    ROS_INFO("Transformed base frame coordinates:");
    ROS_INFO("  x: %.3f m", move_srv.request.x);
    ROS_INFO("  y: %.3f m", move_srv.request.y);
    ROS_INFO("  z: %.3f m", move_srv.request.z);

    ROS_INFO("Moving to pick block...");
    if (move_client.call(move_srv)) {
        ROS_INFO("Moved above the block.");
    } else {
        ROS_ERROR("Failed to move above block.");
        return 1;
    }
    ros::Duration(1.0).sleep();



    // 2. Clamp the block to pick the block up:

    gripper_srv.request.option = "clamp";
    gripper_srv.request.move_width = 0.0;
    gripper_srv.request.clamp_width = 0.027;
    gripper_srv.request.release_width = 0.0;
    if (gripper_client.call(gripper_srv)) {
        ROS_INFO("Closed the gripper to grab the block.");
    } else {
        ROS_ERROR("Failed to clamp the block.");
        return 1;
    }
    ros::Duration(1.0).sleep();





    // 3. Lift the arm back up to its initial postion while holding the block:

     /*
        As for placing the block, move the robot arm back to initial postion
        so that camera has a wider view and user can see a wider area to place the block
    */


    //Move arm back to initial position

    // Move arm back to initial position for visibility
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



    // ----- PLACE -----


    // ------ Wait for place location ------
    ROS_INFO("Pick complete. Click placement location in image:");
    place_detected = false;
    while (ros::ok() && !place_detected) {
        ros::spinOnce();
        rate.sleep();
    }

    Eigen::Vector4d place_camera;
    place_camera << current_place_pos.pose.position.x,
                    current_place_pos.pose.position.y,
                    current_place_pos.pose.position.z,
                    1.0;
    Eigen::Vector4d place_base = T_base_camera * place_camera;

    ROS_INFO("Place location in base frame before move:");

    ROS_INFO("x: %.3f, y: %.3f, z: %.3f", place_base(0), place_base(1), place_base(2));

    // Calculate block height
    double block_height = pick_pose(2) - pick_surface_z;  



    // 4. Place the block:


    // Place the block so its bottom sits on the new surface
    move_srv.request.x = place_base(0);
    move_srv.request.y = place_base(1) + 0.055;
    move_srv.request.z = place_base(2) + block_height +0.003;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;


    //Final coordinates in base:
    ROS_INFO("Final Transformed base frame coordinates:");
    ROS_INFO("  x: %.3f m", move_srv.request.x);
    ROS_INFO("  y: %.3f m", move_srv.request.y);
    ROS_INFO("  z: %.3f m", move_srv.request.z);



    ROS_INFO("Moving block to place location...");
    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the block to the place location");
    } else {
        ROS_ERROR("Failed to move above the place location");
        return 1;
    }
    ros::Duration(1.0).sleep();



    // 5. Release the block:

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




    // 6. Move arm back to initial position

    // Return to initial position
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

    ROS_INFO("Pick and Place completed successfully!");
    return 0;
}
