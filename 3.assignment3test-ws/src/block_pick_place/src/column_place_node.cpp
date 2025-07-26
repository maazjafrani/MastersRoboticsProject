#include <ros/ros.h>

#include <block_pick_place/ColumnCommand.h>

#include <franka_ros_example/frankX_move.h>

#include <franka_ros_example/frankX_gripper.h>

 

// Constants

//const double BASE_COLUMN_X = 0.482;
const double BASE_COLUMN_X = 0.51;

const double COLUMN_SPACING = 0.035;

//const double Y_POS = 0.26;
const double Y_POS = 0.385;

const double Z_POS = 0.330;
//const double Z_POS = 0.34;


 

ros::ServiceClient move_client;

ros::ServiceClient gripper_client;

 

bool moveRobot(double x, double y, double z, double a, double b, double c, double speed) {

    franka_ros_example::frankX_move srv;

    srv.request.x = x;

    srv.request.y = y;

    srv.request.z = z;

    srv.request.a = a;

    srv.request.b = b;

    srv.request.c = c;

    srv.request.speed = speed;

    srv.request.elbow = 0.0;

    srv.request.force_limit = 10.0;

 

    if (move_client.call(srv)) {

        return true;

    } else {

        ROS_ERROR("Move failed to (%.3f, %.3f, %.3f)", x, y, z);

        return false;

    }

}

 

bool controlGripper(std::string option, double move_width, double clamp_width, double release_width) {

    franka_ros_example::frankX_gripper srv;

    srv.request.option = option;

    srv.request.move_width = move_width;

    srv.request.clamp_width = clamp_width;

    srv.request.release_width = release_width;

 

    if (gripper_client.call(srv)) {

        return true;

    } else {

        ROS_ERROR("Gripper %s failed.", option.c_str());

        return false;

    }

}

 

void columnCallback(const block_pick_place::ColumnCommand::ConstPtr& msg) {

    int column = msg->column;

 

    if (column < 1 || column > 7) {

        ROS_WARN("Invalid column number: %d", column);

        return;

    }

 

    double target_x = BASE_COLUMN_X - (column - 1) * COLUMN_SPACING;

    ROS_INFO("Placing in column %d at x = %.3f", column, target_x);

 

    // 1. Move to pick position

   // if (!moveRobot(0.68, 0.028, 0.072, 1.5708, 0.0, 0.0, 0.04)){
     //   ROS_ERROR("Failed to move to pick position.");
       // return;
   // } else {
     //   ROS_INFO("Moved to pick position successfully.");
    //}

    if (!moveRobot(0.705, -0.07, 0.072, 1.5708, 0.0, 0.0, 0.10)){
        ROS_ERROR("Failed to move to pick position.");
        return;
    } else {
        ROS_INFO("Moved to pick position successfully.");
    }

    ros::Duration(1.0).sleep();

 

    // 2. Clamp the piece

    if (!controlGripper("clamp", 0.0, 0.001, 0.0)) {
        ROS_ERROR("Failed to clamp piece.");
        return;
    }else {
        ROS_INFO("Piece clamped successfully.");
    }

 

    ros::Duration(1.0).sleep();

 

    // 3. Move up

    //if (!moveRobot(0.68, 0.028, 0.15, 1.5708, 0.0, 0.0, 0.05)){
      //  ROS_ERROR("Failed to move up after clamping.");
        //return;
    //} else {
      //  ROS_INFO("Moved up successfully after clamping.");  
    //} 

    if (!moveRobot(0.705, -0.07, 0.15, 1.5708, 0.0, 0.0, 0.10)){
        ROS_ERROR("Failed to move up after clamping.");
        return;
    } else {
        ROS_INFO("Moved up successfully after clamping.");  
    } 

 

    ros::Duration(1.0).sleep();

 

    // 4. Move to home

    if (!moveRobot(0.307, 0.0, 0.490, 0.0, 0.0, 0.0, 0.10)){
        ROS_ERROR("Failed to move to home position.");
        return;
    } else {
        ROS_INFO("Moved to home position successfully.");
    } 

 

    ros::Duration(2.0).sleep();

 

    // 5. Move above target column

    if (!moveRobot(target_x, Y_POS, Z_POS, 0.0, 0.0, 0.0, 0.10)) {
        ROS_ERROR("Failed to move above target column at x = %.3f", target_x);
        return;
    } else {
        ROS_INFO("Moved above target column at x = %.3f successfully.", target_x);
    }
 

    ros::Duration(1.0).sleep();

 

    // 6. Release piece

    if (!controlGripper("release", 0.08, 0.0, 0.08)) {
        ROS_ERROR("Failed to release piece.");
        return;
    } else {
        ROS_INFO("Piece released successfully.");
    }

 

    ros::Duration(1.0).sleep();

 

    // 7. Return to home

    moveRobot(0.307, 0.0, 0.490, 0.0, 0.0, 0.0, 0.10);

    ROS_INFO("Moved to Home Position after placing piece.");

    ros::Duration(1.0).sleep();

}

 

int main(int argc, char** argv) {

    ros::init(argc, argv, "column_place_node");

    ros::NodeHandle nh;

 

    move_client = nh.serviceClient<franka_ros_example::frankX_move>("/frankX_service_node/frankX_move");

    gripper_client = nh.serviceClient<franka_ros_example::frankX_gripper>("/frankX_service_node/frankX_gripper");

 

    ros::Subscriber sub = nh.subscribe("/column_command", 10, columnCallback);

 

    ROS_INFO("Waiting for column command...");

    ros::spin();

 

    return 0;

}
