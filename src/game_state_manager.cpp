#include <ros/ros.h>
#include <std_msgs/Int32MultiArray.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Empty.h>
#include <std_msgs/String.h>
#include <connect4/GameState.h>
#include <vector>
#include <string>
#include <connect4/RobotCommand.h>
#include <connect4/SendRobotCommand.h>

// Enum for player turn
enum class Turn { Player1, Player2 };
// Enum for winner
enum class Winner { None, Player1, Player2 };

// Internal board state
// Board encoding: 0 = empty, 1 = player1 (Red), 2 = player2 (Yellow), 3 = blue chip
std::vector<std::vector<int>> board(6, std::vector<int>(7, 0));
Turn current_turn = Turn::Player1;  // Player1 starts
int blockers_per_player = 2;        // Default, can be set via param
int robot_blockers_used = 0;
std::string game_status = "playing";
Winner winner = Winner::None;
bool robot_is_player1 = false;      // Set via param
std::string robot_player = "player2"; // Will be set in main

// ====== Helper Functions =====

// Check if there is a winning condition on the board
bool checkWinning(const std::vector<int32_t>& board, int rows, int cols, int player) {
    // Check rows
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            if (board[r * cols + c] == player &&
                board[r * cols + c + 1] == player &&
                board[r * cols + c + 2] == player &&
                board[r * cols + c + 3] == player) {
                return true;
            }
        }
    }

    // Check columns
    for (int c = 0; c < cols; ++c) {
        for (int r = 0; r <= rows - 4; ++r) {
            if (board[r * cols + c] == player &&
                board[(r + 1) * cols + c] == player &&
                board[(r + 2) * cols + c] == player &&
                board[(r + 3) * cols + c] == player) {
                return true;
            }
        }
    }

    // Check diagonals (top-left to bottom-right)
    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            if (board[r * cols + c] == player &&
                board[(r + 1) * cols + c + 1] == player &&
                board[(r + 2) * cols + c + 2] == player &&
                board[(r + 3) * cols + c + 3] == player) {
                return true;
            }
        }
    }

    // Check diagonals (bottom-left to top-right)
    for (int r = 3; r < rows; ++r) {
        for (int c = 0; c <= cols - 4; ++c) {
            if (board[r * cols + c] == player &&
                board[(r - 1) * cols + c + 1] == player &&
                board[(r - 2) * cols + c + 2] == player &&
                board[(r - 3) * cols + c + 3] == player) {
                return true;
            }
        }
    }

    return false;
}

// Helper functions to convert enums to strings
std::string turnToString(Turn t) {
    return (t == Turn::Player1) ? "Player1" : "Player2";
}
std::string winnerToString(Winner w) {
    switch (w) {
        case Winner::Player1: return "player1";
        case Winner::Player2: return "player2";
        default: return "none";
    }
}

// Helper: Update board from a flattened 42-element array
void setBoardFromArray(const std::vector<int32_t>& arr) {
    if (arr.size() != 42) {
        ROS_WARN("Board matrix size mismatch.");
        return;
    }
    for (int i = 0; i < 6; ++i)
        for (int j = 0; j < 7; ++j)
            board[i][j] = arr[i * 7 + j];
    ROS_INFO("Board updated from array. New board:");
    for (const auto& row : board) {
        std::string line;
        for (int cell : row) line += std::to_string(cell) + " ";
        ROS_INFO("%s", line.c_str());
    }
}

// Helper: Flatten 2D board into 1D for GameState message
std::vector<int32_t> flattenBoard(const std::vector<std::vector<int>>& board) {
    std::vector<int32_t> flat;
    for (const auto& row : board)
        flat.insert(flat.end(), row.begin(), row.end());
    return flat;
}


// ===== Callbacks =====

void cheatCallback(const std_msgs::String::ConstPtr& msg) {
    if (msg->data != "No cheating detected") {
        game_status = "cheating";
        winner = robot_is_player1 ? Winner::Player1 : Winner::Player2;
        ROS_WARN_STREAM("Cheating detected! Reason: " << msg->data << ". Robot wins.");
        ros::shutdown();
    } else {
        ROS_INFO("Cheat callback received: no cheating detected.");
    }
}

// Callback for board state from robot
void boardStateRobotCallback(const std_msgs::Int32MultiArray::ConstPtr& msg) {
    ROS_INFO("Received board state from robot.");
    if (checkWinning(msg->data, 6, 7, robot_is_player1 ? 1 : 2)) {
        game_status = "finished";
        winner = robot_is_player1 ? Winner::Player1 : Winner::Player2;
        ROS_INFO("Robot has won the game!");
        ros::shutdown();
    } else {
        game_status = "playing";
        winner = Winner::None;
    }
    setBoardFromArray(msg->data);
    ROS_INFO("Switching turn to opponent (component's turn)");
    // After robot moves, it's the component's turn
    current_turn = robot_is_player1 ? Turn::Player2 : Turn::Player1;
}

void boardStateOpponentCallback(const std_msgs::Int32MultiArray::ConstPtr& msg) {
    ROS_INFO("Received board state from opponent.");
    if (checkWinning(msg->data, 6, 7, robot_is_player1 ? 2 : 1)) {
        game_status = "finished";
        winner = robot_is_player1 ? Winner::Player2 : Winner::Player1;
        ROS_INFO("Opponent has won the game!");
        ros::shutdown();
        return;
    } else {
        game_status = "playing";
        winner = Winner::None;
    }
    setBoardFromArray(msg->data);
    ROS_INFO("Switching turn to robot");
    // After opponent moves, it's the robot's turn
    current_turn = robot_is_player1 ? Turn::Player1 : Turn::Player2;
}

// Callback for when the robot uses a blocker
void robotUsedBlockerCallback(const std_msgs::Empty::ConstPtr& msg) {
    robot_blockers_used++;
    ROS_INFO("Robot used a blocker. Total used: %d", robot_blockers_used);
}

// ===== Publishers =====

// Publish the current game state
void publishGameState(ros::Publisher& pub) {
    connect4::GameState state;
    state.board = flattenBoard(board);
    state.current_turn = turnToString(current_turn);
    state.blockers_per_player = blockers_per_player;
    state.robot_blockers_used = robot_blockers_used;
    state.status = game_status;
    state.winner = winnerToString(winner);
    state.robot_player = robot_player;
    pub.publish(state);
    ROS_INFO("Published game state: turn=%s, status=%s, winner=%s", state.current_turn.c_str(), state.status.c_str(), state.winner.c_str());
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "game_state_manager");
    ros::Time::init();
    ros::Duration(2.0).sleep();
    ROS_INFO("Game State Manager Node Started");
    ros::NodeHandle nh;

    // Get parameters for initial setup
    nh.param("blockers_per_player", blockers_per_player, 2);
    nh.param("robot_is_player1", robot_is_player1, true);
    robot_player = robot_is_player1 ? "player1" : "player2";
    //ffffffffffffffffffffffffffffffffffffffffffffff
    current_turn = Turn::Player1; // Player1 always starts
    robot_blockers_used = 0;
    game_status = "playing";
    winner = Winner::None;
    ROS_INFO("Parameters loaded: blockers_per_player=%d, robot_is_player1=%d, robot_player=%s", blockers_per_player, robot_is_player1, robot_player.c_str());

    ros::Subscriber cheat_sub = nh.subscribe("cheating_detected", 1, cheatCallback);
    ros::Subscriber board_state_robot_sub = nh.subscribe("board_state/robot", 1, boardStateRobotCallback);
    ros::Subscriber board_state_opponent_sub = nh.subscribe("board_state/opponent", 1, boardStateOpponentCallback);
    ros::Subscriber blocker_used_sub = nh.subscribe("/robot_used_blocker", 1, robotUsedBlockerCallback);


    ros::Publisher state_pub = nh.advertise<connect4::GameState>("/game_state", 1);
    ros::Publisher robot_turn_pub = nh.advertise<std_msgs::Empty>("/robot_turn", 1);
    ros::Publisher opponent_turn_pub = nh.advertise<std_msgs::Empty>("/opponent_turn", 1);
    ros::ServiceClient robot_cmd_client = nh.serviceClient<connect4::SendRobotCommand>("send_robot_command");
    //fffffffffffffffffffffffffffffffffffffffff
    Turn last_turn = Turn::Player2; // Start with Player2 to ensure first turn is published correctly
    ros::Rate rate(10);

    while (ros::ok()) {
        // Publish to the correct turn topic if the turn has changed
        if (current_turn != last_turn) {
            ROS_INFO("Turn changed: %s -> %s", turnToString(last_turn).c_str(), turnToString(current_turn).c_str());
            // Send move_home command via service and wait for completion
            connect4::SendRobotCommand srv;
            srv.request.command = "move_home";
            if (robot_cmd_client.call(srv) && srv.response.success) {
                ROS_INFO("move_home command executed successfully: %s", srv.response.message.c_str());
            } else {
                ROS_WARN("move_home command failed: %s", srv.response.message.c_str());
            }

            std_msgs::Empty msg;
            if ((robot_is_player1 && current_turn == Turn::Player1) || (!robot_is_player1 && current_turn == Turn::Player2)) {
                ROS_INFO("Publishing robot_turn signal");
                robot_turn_pub.publish(msg);
            } else {
                std::string input;
                std::getline(std::cin, input); 
                ROS_INFO("Publishing opponent_turn signal");
                opponent_turn_pub.publish(msg);
            }

            publishGameState(state_pub);
            last_turn = current_turn;
        }
        ros::spinOnce();
        rate.sleep();
    }

    return 0;
}
