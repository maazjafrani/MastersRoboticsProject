#include <ros/ros.h>
#include <geometry_msgs/Point.h>
#include <geometry_msgs/PoseStamped.h>
#include <franka_ros_example/frankX_move.h>
#include <franka_ros_example/frankX_gripper.h>
#include <franka_msgs/FrankaState.h>
#include <std_srvs/Trigger.h>

struct Force {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};


geometry_msgs::PoseStamped current_block_pos;
bool block_detected = false;
Force latest_force;

// Error Case: Non-Reachability of the Object (check whether the target object is within the pre defined workspace)
bool isWithinReach(double x, double y, double z) {
    return (x > 0.20 && x < 0.80) && // to the front
           (y > -0.30 && y < 0.30) && // to the sides
           (z > 0.05 && z < 0.40);
}

//Error Case: Collision with the Environment
void forceCallBack(const franka_msgs::FrankaState::ConstPtr& msg) {
    latest_force.x = msg->O_F_ext_hat_K[0]; //msg->o:F_ext_hat_K is an array with 6 values: [Fx, Fy, Fz, Tx, Ty, Tz]
    latest_force.y = msg->O_F_ext_hat_K[1]; // F force in Newton, T torque in Nm
    latest_force.z = msg->O_F_ext_hat_K[2];
}

bool collisionDetected() {
    double force_threshold = 2.0; //2 measured in newton
    return (std::abs(latest_force.x) > force_threshold ||
            std::abs(latest_force.y) > force_threshold ||
            std::abs(latest_force.z) > force_threshold);
}

void stopRobot(ros::ServiceClient& stop_client) {
    std_srvs::Trigger stop_srv;
    if (stop_client.call(stop_srv)) {
        if (stop_srv.response.success) {
            ROS_WARN("Robot stop command issued successfully.");
        } else {
            ROS_WARN("Stop service responded, but reported failure: %s", stop_srv.response.message.c_str());
        }
    } else {
        ROS_ERROR("Failed to call stop service.");
    }
}


void sendMoveCommand(double x, double y, double z, double a, double b, double c, ros::ServiceClient& move_client, ros::ServiceClient& stop_client) {
    franka_ros_example::frankX_move move_srv;
    move_srv.request.x = x;
    move_srv.request.y = y;
    move_srv.request.z = z;
    move_srv.request.a = a;
    move_srv.request.b = b;
    move_srv.request.c = c;
    move_srv.request.speed = 0.10;
    move_srv.request.elbow = 0.0;
    move_srv.request.force_limit = 5.0;

    //if (!isWithinReach(x, y, z)) {
    //    ROS_ERROR("Target Position is out of the Workspace");
    //    return;
    //}

    // if (move_client.call(move_srv)) {
    //     ROS_INFO("Sent movement command to robot.");

    //     ros::Rate check_rate(50); // 50 Hz
    //     double motion_duration = 3.0; // seconds (estimated duration of motion)
    //     ros::Time start_time = ros::Time::now();

    //     while ((ros::Time::now() - start_time).toSec() < motion_duration) {
    //         if (collisionDetected()) {
    //             ROS_ERROR("Collision during motion detected!");
    //             // Optional: stop robot if supported
    //             stopRobot(stop_client);
    //             break;
    //         }
    //         ros::spinOnce();
    //         check_rate.sleep();
    //     }
    // } else {
    //     ROS_ERROR("Failed to call move service.");
    // }

    if (move_client.call(move_srv)) {
        ROS_INFO("Moved the arm above the block.");
    } else {
        ROS_ERROR("Failed to move above the block.");
        return ;
    }
}


void blockCallback(const geometry_msgs::PoseStamped::ConstPtr& msg) {
    current_block_pos = *msg;
    block_detected = true;
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "pick_place");
    ros::NodeHandle nh;
    ros::Subscriber force_sub = nh.subscribe("/franka_state_controller/franka_states", 1, forceCallBack); // Error Case: Collision with the environment via force measuring


    // Service clients for robot and gripper
    ros::ServiceClient move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");
    ros::ServiceClient stop_client = nh.serviceClient<std_srvs::Trigger>("/frankX_service_node/stop");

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


    //franka_ros_example::frankX_move move_srv;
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
    //along x axis it didnt move to the center so thats why we subtract 0.045 m // 4.5 cm to move the gripper to the center of block along x-axis 
    //below works for both red blocks
    //move_srv.request.x = (0.307 + (x_axis + current_block_pos.pose.position.x))-0.045;
    //Below works for green cylinder
    // move_srv.request.x = (0.307 + (x_axis + current_block_pos.pose.position.x))-0.035;
    //move_srv.request.y = current_block_pos.pose.position.y;
    //move_srv.request.z = (gripperToBase0 - (current_block_pos.pose.position.z + z_axis)) + gripperToFingers;
    //move_srv.request.a = 0.0;
    //move_srv.request.b = 0.0;
    //move_srv.request.c = 0.0;
    //move_srv.request.speed = 0.10;
    //move_srv.request.elbow = 0.0;
    //move_srv.request.force_limit = 5.0;

    
    double target_x = (0.307 + (x_axis + current_block_pos.pose.position.x)) - 0.045;
    double target_y = current_block_pos.pose.position.y;
    double target_z = (gripperToBase0 - (current_block_pos.pose.position.z + z_axis)) + gripperToFingers;
    double target_a = 0.0;
    double target_b = 0.0;
    double target_c = 0.0;

    sendMoveCommand(target_x, target_y, target_z, target_a, target_b, target_c, move_client, stop_client);


    //Transform to base coordinates
    ROS_INFO("Transformed base frame coordinates:");
    ROS_INFO("  x: %.3f m", target_x);
    ROS_INFO("  y: %.3f m", target_y);
    ROS_INFO("  z: %.3f m", target_z);
    
    //check whether target position of the block is outside the workspace
    //if (!isWithinReach(move_srv.request.x, move_srv.request.y, move_srv.request.z)) {
    //    ROS_ERROR("Target Position is out of the Workspace");
    //    return 1;
    ////if (move_client.call(move_srv)) {
        //ROS_INFO("Moved the arm above the block.");
    //} else {
        //ROS_ERROR("Failed to move above the block.");
        //return 1;
    //}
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
    //move_srv.request.z = current_block_pos.pose.position.z + 0.10;

    target_z = current_block_pos.pose.position.z + 0.10;
    sendMoveCommand(target_x, target_y, target_z, target_a, target_b, target_c, move_client, stop_client);
    //move_srv.request.elbow = 0.0;        
    //move_srv.request.force_limit = 5.0;  
    //if (move_client.call(move_srv)) {
    //    ROS_INFO("Lifted the block.");
    //} else {
    //    ROS_ERROR("Failed to lift the block.");
    //    return 1;
    //}
    ros::Duration(1.0).sleep();

    // ----- PLACE -----
    // 6. Move above the place tray (example coordinates)
    //move_srv.request.x = 0.504103;
    //move_srv.request.y = 0.219654;
    //move_srv.request.z = 0.2;
    //move_srv.request.a = 0.0;
    //move_srv.request.b = 0.0;
    //move_srv.request.c = 0.0;
    //move_srv.request.speed = 0.10;
    //move_srv.request.elbow = 0.0;        
    //move_srv.request.force_limit = 5.0;
    target_x = 0.504103;
    target_y = 0.219654;
    target_z = 0.2;
    
    sendMoveCommand(target_x, target_y, target_z, target_a, target_b, target_c, move_client, stop_client);

    //if (move_client.call(move_srv)) {
    //    ROS_INFO("Moved above the place tray.");
    //} else {
    //    ROS_ERROR("Failed to move above the place tray.");
    //    return 1;
    //}
    ros::Duration(1.0).sleep();

    // 7. Lower to the tray
    //move_srv.request.z = 0.055348; // Tray height (adjust for the tray)
    target_z = 0.055348;

    sendMoveCommand(target_x, target_y, target_z, target_a, target_b, target_c, move_client, stop_client);
    
    //if (move_client.call(move_srv)) {
    //    ROS_INFO("Lowered to the tray.");
    //} else {
    //    ROS_ERROR("Failed to lower to tray.");
    //    return 1;
    //}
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

    target_z = 0.2;
    sendMoveCommand(target_x, target_y, target_z, target_a, target_b, target_c, move_client, stop_client);
    //move_srv.request.z = 0.2;
    //if (move_client.call(move_srv)) {
        //ROS_INFO("Lifted the gripper after placing the block.");
    //} else {
        //ROS_ERROR("Failed to lift after placing.");
        //return 1;
    //}
    ros::Duration(1.0).sleep();

    ROS_INFO("Pick and Place completed successfully!");
    return 0;
}