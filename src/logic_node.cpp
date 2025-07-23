#include <ros/ros.h>
#include <std_msgs/Int32MultiArray.h>
#include <std_msgs/Empty.h>
#include <connect4/GameState.h>
#include "connect_four_game.h"
#include <vector>
#include <string>
#include <fstream>
#include <connect4/RobotCommand.h>
#include <connect4/SendRobotCommand.h>

const int ROWS = 6;
const int COLS = 7;

std::vector<std::vector<int>> board(ROWS, std::vector<int>(COLS, 0));
std::string current_turn;
std::string robot_player = "player2"; // default, will update on game_state msg
int robot_blockers_used = 0;
int blockers_per_player = 2;
bool received_turn_signal = false;

ConnectFourGame game(ROWS, COLS);
Piece robot_piece = Piece::EMPTY;

// Helper: flatten board for publishing
std::vector<int32_t> flattenBoard(const std::vector<std::vector<int>>& board) {
    std::vector<int32_t> flat;
    for (const auto& row : board)
        flat.insert(flat.end(), row.begin(), row.end());
    return flat;
}

// Convert flat array to 2D board matrix (int)
void setBoardFromArray(const std::vector<int32_t>& arr) {
    if (arr.size() != ROWS * COLS) {
        ROS_WARN("Received board array of incorrect size: %zu", arr.size());
        return;
    }
    for (int i = 0; i < ROWS; ++i)
        for (int j = 0; j < COLS; ++j)
            //board[i][j] = arr[i * COLS + j];
            board[i][j] = arr[i * COLS + (COLS - 1 - j)];
    ROS_INFO("Board updated from game_state");
}

// Callback for receiving full game state from game_state_manager
void gameStateCallback(const connect4::GameState::ConstPtr& msg) {
    ROS_INFO("Received new game state. Current turn: %s, Robot player: %s", msg->current_turn.c_str(), msg->robot_player.c_str());
    current_turn = msg->current_turn;
    robot_player = msg->robot_player;
    robot_blockers_used = msg->robot_blockers_used;
    blockers_per_player = msg->blockers_per_player;
    setBoardFromArray(msg->board);

    // Set robot_piece according to robot_player string
    if (robot_player == "player1")
        robot_piece = Piece::RED;
    else
        robot_piece = Piece::YELLOW;

    // Update ConnectFourGame board
    std::vector<std::vector<Piece>> new_board(ROWS, std::vector<Piece>(COLS, Piece::EMPTY));
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
            new_board[r][c] = static_cast<Piece>(board[r][c]);
    game.setBoard(new_board);
    ROS_INFO("Game board and robot piece updated.");
}

void robotTurnCallback(const std_msgs::Empty::ConstPtr&) {
    ROS_INFO("Received robot_turn signal. It is now the robot's turn.");
    received_turn_signal = true;
}

void printBoardConsole() {
    ROS_INFO("Current board:");
    for (int r = 0; r < ROWS; ++r) {
        std::string line;
        for (int c = 0; c < COLS; ++c) {
            line += std::to_string(board[r][c]) + " ";
        }
        ROS_INFO("%s", line.c_str());
    }
}

int main(int argc, char** argv) {
    ROS_INFO("Starting Connect4 logic node...");
    ros::init(argc, argv, "logic_node");
    ros::NodeHandle nh;

    ros::Subscriber game_state_sub = nh.subscribe("/game_state", 1, gameStateCallback);
    ros::Subscriber robot_turn_sub = nh.subscribe("/robot_turn", 1, robotTurnCallback);

    ros::Publisher board_pub = nh.advertise<std_msgs::Int32MultiArray>("/board_state/robot", 1);
    ros::Publisher blocker_used_pub = nh.advertise<std_msgs::Empty>("/robot_used_blocker", 1);

    ros::ServiceClient robot_cmd_client = nh.serviceClient<connect4::SendRobotCommand>("send_robot_command");

    game.setSearchDepth(5);
    ros::Rate rate(10);

    while (ros::ok()) {
        ros::spinOnce();

        if (received_turn_signal) {
            ROS_INFO("Robot's turn to move. Evaluating move...");
            bool hasBlocker = robot_blockers_used < blockers_per_player;
            auto [bestCol, blockerCol, useBlocker] = game.evaluateBestMoveWithBlocker(hasBlocker, robot_piece);
            ROS_INFO("Best column: %d, Blocker column: %d, Use blocker: %s", bestCol, blockerCol, useBlocker ? "yes" : "no");
            if (useBlocker && blockerCol != -1) {
                std_msgs::Empty blocker_msg;
                blocker_used_pub.publish(blocker_msg);
                ROS_INFO("Published blocker usage signal to manager.");
                
                connect4::SendRobotCommand srv;
                srv.request.command = "pick_and_place 0 " + std::to_string(blockerCol);
                if (robot_cmd_client.call(srv) && srv.response.success) {
                    int row = game.insertPiece(blockerCol, Piece::BLOCKER);
                    board[row][(6 - blockerCol)] = 3;
                    robot_blockers_used++;
                    ROS_INFO("Blocker placed in column %d", blockerCol);
                } else {
                    ROS_WARN("Failed to place blocker: %s", srv.response.message.c_str());
                }
            }

            if (bestCol != -1) {
                int row = game.insertPiece(bestCol, robot_piece);
                if (row != -1) {
                    // Send pick_and_place command via service and wait for completion
                    connect4::SendRobotCommand srv;
                    int blockers_left = blockers_per_player - robot_blockers_used;
                    srv.request.command = "pick_and_place " + std::to_string(blockers_left) + " " + std::to_string(bestCol);
                    if (robot_cmd_client.call(srv) && srv.response.success) {
                        int val = (robot_piece == Piece::RED) ? 1 : 2;
                        board[row][(6 - bestCol)] = val;
                        printBoardConsole();
                        std_msgs::Int32MultiArray board_msg;
                        board_msg.data = flattenBoard(board);
                        board_pub.publish(board_msg);
                        ROS_INFO("Robot played column %d", bestCol);
                    } else {
                        ROS_WARN("Failed to play piece: %s", srv.response.message.c_str());
                    }
                }
            }

            received_turn_signal = false;
        }

        rate.sleep();
    }

    return 0;
}
