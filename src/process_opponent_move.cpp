#include <ros/ros.h>
#include <connect4/GameState.h>
#include <connect4/RobotCommand.h>
#include <std_msgs/Int32MultiArray.h>
#include <sensor_msgs/Image.h>
#include <std_msgs/Empty.h>
#include <std_msgs/String.h>
#include <std_msgs/Header.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/highgui/highgui.hpp>
#include <atomic>
#include <string>
#include <vector>
#include <ros/package.h>
#include <connect4/SendRobotCommand.h>
#include <franka_ros_example/frankX_move.h>
#include <franka_ros_example/frankX_gripper.h>

// Board encoding: 'E' = empty, 'B' = blue chip, 'R' = player1 (Red), 'Y' = player2 (Yellow)
// NOTE: 'R' is for player1, 'Y' is for player2

class ProcessOpponentMove {
public:
    ProcessOpponentMove(ros::NodeHandle& nh)
        : nh_(nh), received_new_board(false), blockers_per_player_(2), board_detection_received_(false) {
            opponent_turn_sub_ = nh_.subscribe("/opponent_turn", 1, &ProcessOpponentMove::opponentTurnCallback, this);
            game_state_sub_ = nh_.subscribe("/game_state", 1, &ProcessOpponentMove::gameStateCallback, this);
            current_board_sub_ = nh_.subscribe("/current_board", 1, &ProcessOpponentMove::currentBoardCallback, this);
            board_detection_sub_ = nh_.subscribe("/detected_board_state", 1, &ProcessOpponentMove::boardDetectionCallback, this);
            board_img_pub_ = nh_.advertise<sensor_msgs::Image>("/board_image_for_detection", 1);
            cheating_pub_ = nh_.advertise<std_msgs::String>("/cheating_detected", 1);
            board_matrix_pub_ = nh_.advertise<std_msgs::Int32MultiArray>("/board_state/opponent", 1);
            robot_cmd_client_ = nh_.serviceClient<connect4::SendRobotCommand>("/send_robot_command");
        }

private:
    ros::NodeHandle nh_;
    ros::Subscriber opponent_turn_sub_;
    ros::Subscriber game_state_sub_;
    ros::Subscriber current_board_sub_;
    ros::Subscriber board_detection_sub_;
    ros::Publisher board_img_pub_;
    ros::Publisher cheating_pub_;
    ros::Publisher board_matrix_pub_;
    ros::ServiceClient robot_cmd_client_;

    // Board encoding: 0 = empty, 1 = player1 (Red), 2 = player2 (Yellow), 3 = blue chip
    std::vector<int32_t> new_board;
    bool received_new_board;
    std::atomic<bool> board_detection_received_;  // Flag for detection completion
    std::string robot_player_;
    std::string current_turn_;
    int robot_blockers_used_ = 0;
    int blockers_per_player_ = 2;
    connect4::GameState last_game_state_;

    void gameStateCallback(const connect4::GameState::ConstPtr& msg) {
        last_game_state_ = *msg;
        robot_player_ = msg->robot_player;
        current_turn_ = msg->current_turn;
        robot_blockers_used_ = msg->robot_blockers_used;
        blockers_per_player_ = msg->blockers_per_player;
    }

    void opponentTurnCallback(const std_msgs::Empty::ConstPtr& msg) {
        ROS_INFO("callback received of opponet_turn");
        // Use last_game_state_ to get previous board
        processOpponentMove(last_game_state_.board);
    }

    void currentBoardCallback(const std_msgs::Int32MultiArray::ConstPtr& msg) {
        new_board = msg->data;
        received_new_board = true;
    }

    void boardDetectionCallback(const std_msgs::Int32MultiArray::ConstPtr& msg) {
        ROS_INFO("Received detected board state from image processing node");
        new_board = msg->data;
        board_detection_received_ = true;
        received_new_board = true;
    }

    // Cheating detection helper
    bool detect_cheating(const std::vector<int32_t>& board_before_flat,
                        const std::vector<int32_t>& board_after_flat,
                        int robot_blockers_used,
                        std::string& reason) {
        const int ROWS = 6, COLS = 7;
        // Convert flat to 2D
        auto to2D = [](const std::vector<int32_t>& flat) {
            std::vector<std::vector<int>> board(6, std::vector<int>(7, 0));
            for (int i = 0; i < 6; ++i)
                for (int j = 0; j < 7; ++j)
                    board[i][j] = flat[i * 7 + j];
            return board;
        };
        auto board_before = to2D(board_before_flat);
        auto board_after = to2D(board_after_flat);
        // Count pieces
        auto count_pieces = [](const std::vector<std::vector<int>>& board) {
            std::vector<int> counts(4, 0);
            for (const auto& row : board) {
                for (int cell : row) {
                    if (cell >= 1 && cell <= 3)
                        counts[cell]++;
                }
            }
            return counts;
        };
        // Gravity rule
        auto gravity_valid = [&](const std::vector<std::vector<int>>& board) {
            for (int c = 0; c < COLS; ++c) {
                bool found_empty = false;
                for (int r = ROWS - 1; r >= 0; --r) {
                    int cell = board[r][c];
                    if (cell == 0) {
                        found_empty = true;
                    } else if (found_empty) {
                        reason = "Floating piece detected (gravity rule violated)";
                        return false;
                    }
                }
            }
            return true;
        };
        auto before_counts = count_pieces(board_before);
        auto after_counts = count_pieces(board_after);
        int diff_chip = after_counts[2] - before_counts[2]; // human chips
        int diff_blocker = after_counts[3] - before_counts[3]; // blockers  
        // 1. Check valid move combinations
        bool valid_move = 
            (diff_chip == 1 && diff_blocker == 0) ||
            (diff_chip == 0 && diff_blocker == 1) ||
            (diff_chip == 1 && diff_blocker == 1);
        if (!valid_move) {
            reason = "Invalid move pattern";
            return true;
        }
        // 2. Blocker limit for human
        int total_blockers = after_counts[3];
        int human_blockers_used = total_blockers - robot_blockers_used;
        if (human_blockers_used > blockers_per_player_) {
            reason = "Human used more than allowed blockers (" + std::to_string(blockers_per_player_) + ")";
            return true;
        }
        // 3. No modification of existing non-empty cells
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                int before = board_before[r][c];
                int after = board_after[r][c];
                if (before != 0 && before != after) {
                    reason = "Modification of existing non-empty cell detected";
                    return true;
                }
            }
        }
        // 4. Check gravity rule
        if (!gravity_valid(board_after)) {
            // reason set in gravity_valid
            return true;
        }
        return false; // no cheating detected
    }

    void processOpponentMove(const std::vector<int32_t>& prev_board) {
        ROS_INFO("starting processOpponentMove");
        ros::Rate wait_rate(1); // 1 Hz
        int wait_seconds = 0;

        // 1. Move robot to camera position
        connect4::SendRobotCommand srv_move;
        srv_move.request.command = "move_to_board";
        if (robot_cmd_client_.call(srv_move) && srv_move.response.success) {
            ROS_INFO("Robot moved to board position: %s", srv_move.response.message.c_str());
        } else {
            ROS_WARN("Failed to move robot to board: %s", srv_move.response.message.c_str());
            return;
        }

        // 2. Command robot to capture image
        connect4::SendRobotCommand srv_capture;
        srv_capture.request.command = "capture_image";
        ROS_INFO("Sending capture image command to robot...");
        if (robot_cmd_client_.call(srv_capture) && srv_capture.response.success) {
            ROS_INFO("Robot captured image: %s", srv_capture.response.message.c_str());
        } else {
            ROS_WARN("Failed to capture image: %s", srv_capture.response.message.c_str());
            return;
        }

        // 3. Read the saved image file
        std::string save_path = ros::package::getPath("connect4") + "/src/pics/robot_board_image.png";
        cv::Mat board_img = cv::imread(save_path);
        if (board_img.empty()) {
            ROS_ERROR("Failed to read captured image from /tmp/robot_board_image.png");

            return;
        }
        
        ROS_INFO("Successfully loaded the captured board image");
        
        // Reset the detection received flag
        board_detection_received_ = false;
        
        // Publish the image for the detector node to process
        sensor_msgs::ImagePtr img_msg = cv_bridge::CvImage(std_msgs::Header(), "bgr8", board_img).toImageMsg();
        board_img_pub_.publish(img_msg);
        ROS_INFO("Board image published to detector node");
        
        // Wait for the detector node to process the image and publish the board state
        ros::Time start_time = ros::Time::now();
        while (!board_detection_received_ && ros::ok()) {
            ROS_INFO("Waiting for board detection result...");
            ros::spinOnce();
            if ((ros::Time::now() - start_time).toSec() > 5.0) {
                ROS_WARN("Timed out waiting for board detection");
                return;
            }
            ros::Duration(0.1).sleep();
        }
        
        if (!board_detection_received_) {
            ROS_ERROR("Failed to receive board detection result, retrying...");
            return;
        }
        
        // At this point new_board has been updated by the boardDetectionCallback
        ROS_INFO("Board state successfully detected from image");

        ROS_INFO("Previous board state matrix:");
        for (int r = 0; r < 6; ++r) {
            std::string row_str;
            for (int c = 0; c < 7; ++c) {
                row_str += std::to_string(prev_board[r * 7 + c]) + " ";
            }
            ROS_INFO("%s", row_str.c_str());
        }

        ROS_INFO("New board state matrix:");
        for (int r = 0; r < 6; ++r) {
            std::string row_str;
            for (int c = 0; c < 7; ++c) {
                row_str += std::to_string(new_board[r * 7 + c]) + " ";
            }
            ROS_INFO("%s", row_str.c_str());
        }

        // 4. Compare new board with previous
        if (new_board != prev_board) {
            std::string cheating_reason;
            if (detect_cheating(prev_board, new_board, robot_blockers_used_, cheating_reason)) {
                std_msgs::String msg;
                msg.data = cheating_reason;
                cheating_pub_.publish(msg);
                ROS_WARN_STREAM("Cheating detected: " << cheating_reason);
            } else {
                std_msgs::Int32MultiArray board_msg;
                board_msg.data = new_board;
                board_matrix_pub_.publish(board_msg);
                ROS_INFO("Board matrix published.");
            }
            return;
        } else {
            ROS_WARN("Board state unchanged. Waiting 5 seconds before retrying...");
            received_new_board = false;
            for (int i = 0; i < 5; ++i) {
                ros::spinOnce();
                wait_rate.sleep();
            }
            ROS_INFO("Retrying board state check...");
            // Optionally, you can call processOpponentMove again or just return
            return;
        }
    }
};

int main(int argc, char** argv) {
    ROS_INFO("process_opp started...");
    ros::init(argc, argv, "process_opponent_move");
    ros::NodeHandle nh;
    ProcessOpponentMove pom(nh);
    ros::spin();
    return 0;
}
