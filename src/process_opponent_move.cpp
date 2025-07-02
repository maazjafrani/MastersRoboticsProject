#include <ros/ros.h>
#include <connect4_game/GameState.h>
#include <std_msgs/Int32MultiArray.h>
#include <sensor_msgs/Image.h>
#include <std_msgs/Empty.h>
#include <std_msgs/String.h>
#include <string>
#include <vector>

// Board encoding: 'E' = empty, 'B' = blue chip, 'R' = player1 (Red), 'Y' = player2 (Yellow)
// NOTE: 'R' is for player1, 'Y' is for player2

class ProcessOpponentMove {
public:
    ProcessOpponentMove(ros::NodeHandle& nh)
        : nh_(nh), received_new_board(false), blockers_per_player_(2) {
        opponent_turn_sub_ = nh_.subscribe("opponent_turn", 1, &ProcessOpponentMove::opponentTurnCallback, this);
        game_state_sub_ = nh_.subscribe("game_state", 1, &ProcessOpponentMove::gameStateCallback, this);
        current_board_sub_ = nh_.subscribe("current_board", 1, &ProcessOpponentMove::currentBoardCallback, this);
        
        board_img_pub_ = nh_.advertise<sensor_msgs::Image>("board_img", 1);
        move_robot_pub_ = nh_.advertise<std_msgs::Empty>("move_robot_to_camera", 1); // Dummy topic for robot movement
        cheating_pub_ = nh_.advertise<std_msgs::String>("cheating_detected", 1);
        board_matrix_pub_ = nh_.advertise<std_msgs::Int32MultiArray>("board_matrix", 1);
    }

private:
    ros::NodeHandle nh_;
    ros::Subscriber opponent_turn_sub_;
    ros::Subscriber game_state_sub_;
    ros::Subscriber current_board_sub_;
    ros::Publisher board_img_pub_;
    ros::Publisher move_robot_pub_;
    ros::Publisher cheating_pub_;
    ros::Publisher board_matrix_pub_;

    // Board encoding: 0 = empty, 1 = player1 (Red), 2 = player2 (Yellow), 3 = blue chip
    std::vector<int32_t> new_board;
    bool received_new_board;
    std::string robot_player_;
    std::string current_turn_;
    int robot_blockers_used_ = 0;
    int blockers_per_player_ = 2;
    connect4_game::GameState last_game_state_;

    void gameStateCallback(const connect4_game::GameState::ConstPtr& msg) {
        last_game_state_ = *msg;
        robot_player_ = msg->robot_player;
        current_turn_ = msg->current_turn;
        robot_blockers_used_ = msg->robot_blockers_used;
        blockers_per_player_ = msg->blockers_per_player;
    }

    void opponentTurnCallback(const std_msgs::Empty::ConstPtr& msg) {
        // Use last_game_state_ to get previous board
        processOpponentMove(last_game_state_.board);
    }

    void currentBoardCallback(const std_msgs::Int32MultiArray::ConstPtr& msg) {
        new_board = msg->data;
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
            int counts[4] = {0, 0, 0, 0};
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
        ros::Rate wait_rate(1); // 1 Hz
        int wait_seconds = 0;

        // 1. Move robot to camera position
            std_msgs::Empty move_msg;
            move_robot_pub_.publish(move_msg);
            ROS_INFO("Robot moved to camera position.");

        while (ros::ok()) {
            // Wait for 10 seconds
            // for (int i = 0; i < 5; ++i) {
            //         ros::spinOnce();
            //         wait_rate.sleep();
            //     }

            // 2. Take image and publish to board_img (simulate with empty image)
            sensor_msgs::Image img;
            board_img_pub_.publish(img);
            ROS_INFO("Board image published for processing.");

            // 3. Wait for current_board update
            ROS_INFO("waiting for new board state...");
            while (!received_new_board) {
                ros::spinOnce();
                wait_rate.sleep();
            }
            ROS_INFO("New board state received.");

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
                break;
            } else {
                ROS_WARN("Board state unchanged. Waiting 10 seconds before retrying...");
                received_new_board = false;
                for (int i = 0; i < 5; ++i) {
                    ros::spinOnce();
                    wait_rate.sleep();
                }
                ROS_INFO("Retrying board state check...");
            }
        }
    }
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "process_opponent_move");
    ros::NodeHandle nh;
    ProcessOpponentMove pom(nh);
    ros::spin();
    return 0;
}
