#include <ros/ros.h>

#include <geometry_msgs/PoseStamped.h>

#include <franka_ros_example/frankX_move.h>

#include <franka_ros_example/frankX_gripper.h>

#include <Eigen/Dense>

#include <Eigen/Geometry>
#include <tf/transform_listener.h>

 

geometry_msgs::PoseStamped current_block_pos;

bool block_detected = false;

 

void blockCallback(const geometry_msgs::PoseStamped::ConstPtr& msg) {

    current_block_pos = *msg;

    block_detected = true;

}

 

int main(int argc, char** argv) {

    ros::init(argc, argv, "pick_place");

    ros::NodeHandle nh;

 

    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");

    ros::ServiceClient gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");

    ros::Subscriber block_sub = nh.subscribe("block_pose", 1, blockCallback);

 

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

 

    // === TRANSFORMATION ===

    // Fixed transform from camera to gripper center

    Eigen::Matrix4d T_gripper_camera;

    T_gripper_camera <<

        1, 0, 0,  0.050,   // 5 cm in front

        0, 1, 0,  0.000,

        0, 0, 1, 0.065,   // 6.5 cm below gripper

        0, 0, 0,  1;

 

    //Current pose of gripper center at the default location:

    // Actual pose of gripper center from tf_echo
    double gripper_x = 0.307;
    double gripper_y = 0.000;
    double gripper_z = 0.590;

    // Convert RPY (radians): roll = 3.141, pitch = 0.001, yaw = 0.000
    // double roll = 3.141;
    // double pitch = 0.001;
    // double yaw = 3.141;
    double roll = 3.141;
    double pitch = 0.001;
    double yaw = 0.0;



    // tf::TransformListener listener;
    // tf::StampedTransform transform;

    // try {
    //     listener.waitForTransform("panda_link0", "panda_hand", ros::Time(0), ros::Duration(2.0));
    //     listener.lookupTransform("panda_link0", "panda_hand", ros::Time(0), transform);
    // } catch (tf::TransformException &ex) {
    //     ROS_ERROR("TF error: %s", ex.what());
    //     return 1;
    // }

    // double gripper_x = transform.getOrigin().x();
    // double gripper_y = transform.getOrigin().y();
    // double gripper_z = transform.getOrigin().z();

    // tf::Matrix3x3 rot(transform.getRotation());
    // double roll, pitch, yaw;
    // rot.getRPY(roll, pitch, yaw);



 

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

    Eigen::Vector4d Test_tf_z; 
    Test_tf_z << 0,0,0.59,1;
    Eigen::Vector4d Test_tf = T_base_gripper * Test_tf_z;

    ROS_INFO("T_base_gripper:");
    for (int i = 0; i < 4; ++i) {
        ROS_INFO("[ %f, %f, %f, %f ]",
                 T_base_gripper(i,0), T_base_gripper(i,1),
                 T_base_gripper(i,2), T_base_gripper(i,3));
    }

    ROS_INFO("T_gripper_camera:");
    for (int i = 0; i < 4; ++i) {
        ROS_INFO("[ %f, %f, %f, %f ]",
                T_gripper_camera(i,0), T_gripper_camera(i,1),
                T_gripper_camera(i,2), T_gripper_camera(i,3));
    }



    ROS_INFO("T_base_camera:");
    for (int i = 0; i < 4; ++i) {
        ROS_INFO("[ %f, %f, %f, %f ]",
                T_base_camera(i,0), T_base_camera(i,1),
                T_base_camera(i,2), T_base_camera(i,3));
    }

    ROS_INFO("x: %.3f, y: %.3f, z: %.3f", T_base_camera(0), T_base_camera(1), T_base_camera(2));

    ROS_INFO("T_base_gripper*Testvector:");

    ROS_INFO("x: %.3f, y: %.3f, z: %.3f", Test_tf(0), Test_tf(1), Test_tf(2));

    Eigen::Vector4d Test_tf_z_camera; 
    Test_tf_z_camera << 0,0,0.59-0.065,1;
    Test_tf = T_base_camera * Test_tf_z_camera;
    
    ROS_INFO("T_base_camera*Testvector:");

    ROS_INFO("x: %.3f, y: %.3f, z: %.3f", Test_tf(0), Test_tf(1), Test_tf(2));




 

    // Get block pose in camera frame

    Eigen::Vector4d block_camera;

    block_camera << current_block_pos.pose.position.x,

                    current_block_pos.pose.position.y,

                    current_block_pos.pose.position.z,

                    1.0;                

 

    // Transform block to base frame

    Eigen::Vector4d block_base = T_base_camera * block_camera;

 

    ROS_INFO("Block detected in base frame:");

    ROS_INFO("x: %.3f, y: %.3f, z: %.3f", block_base(0), block_base(1), block_base(2));

 

    //2 fingers/clamps are 10cm below the gripper center:

    const double gripper_finger_offset_z = 0.15;

 

    // === PICK & PLACE ===

    franka_ros_example::frankX_move move_srv;

    franka_ros_example::frankX_gripper gripper_srv;

 

    //1. Move above block

    move_srv.request.x = block_base(0);

    move_srv.request.y = block_base(1) + 0.045;

    move_srv.request.z = block_base(2);

    move_srv.request.a = roll;

    move_srv.request.b = pitch;

    move_srv.request.c = yaw;
    move_srv.request.a = 0.0;

    move_srv.request.b = 0.0;

    move_srv.request.c = 0.0;


    move_srv.request.speed = 0.10;

    move_srv.request.elbow = 0.0;

    move_srv.request.force_limit = 5.0;

    //Final Pick coordinates
    ROS_INFO("Transformed base frame coordinates:");
    ROS_INFO("  x: %.3f m", move_srv.request.x);
    ROS_INFO("  y: %.3f m", move_srv.request.y);
    ROS_INFO("  z: %.3f m", move_srv.request.z);


 

    if (move_client.call(move_srv)) {

        ROS_INFO("Moved above the block.");

    } else {

        ROS_ERROR("Failed to move above block.");

        return 1;

    }

    ros::Duration(1.0).sleep();
    

 

    // // 2. Open gripper

    // gripper_srv.request.option = "release";

    // gripper_srv.request.move_width = 0.08;

    // gripper_srv.request.clamp_width = 0.0;

    // gripper_srv.request.release_width = 0.08;

 

    // gripper_client.call(gripper_srv);

    // ros::Duration(1.0).sleep();

 

    // if (gripper_client.call(gripper_srv)) {

    //     ROS_INFO("Opened the gripper.");

    // } else {

    //     ROS_ERROR("Failed to open gripper.");

    //     return 1;

    // }

    // ros::Duration(1.0).sleep();

 

    // // 3. Move down to block

    // move_srv.request.z = block_base(2) + 0.01; // approach surface

    // if (move_client.call(move_srv)) {

    //     ROS_INFO("Moved down to block.");

    // } else {

    //     ROS_ERROR("Failed to move to block.");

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

 

    // 5. Lift block

    move_srv.request.z = block_base(2) + 0.15+ gripper_finger_offset_z;

    move_srv.request.elbow = 0.0;        

    move_srv.request.force_limit = 5.0;  

 

    if (move_client.call(move_srv)) {

        ROS_INFO("Lifted block.");

    } else {

        ROS_ERROR("Failed to lift block.");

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