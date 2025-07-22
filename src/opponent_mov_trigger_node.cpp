#include <ros/ros.h>
#include <std_msgs/Empty.h>
#include <iostream>

int main(int argc, char** argv) {
    ros::init(argc, argv, "opponent_move_trigger_node");
    ros::NodeHandle nh;

    // Publisher to signal opponent has moved
    ros::Publisher opponent_turn_pub = nh.advertise<std_msgs::Empty>("/opponent_turn", 1);

    std::cout << " Press Enter when the opponent has made a move..." << std::endl;

    while (ros::ok()) {
        std::cin.get();  // Waits for Enter key
        std_msgs::Empty msg;
        opponent_turn_pub.publish(msg);
        ROS_INFO_STREAM("[Trigger] Published to /opponent_turn");
        std::cout << "Opponent move sent. Press Enter again for next..." << std::endl;

        ros::spinOnce();
    }

    return 0;
}
