#ifndef CONNECT_FOUR_GAME_H
#define CONNECT_FOUR_GAME_H

#include <vector>

enum class Piece : int {
    EMPTY = 0,
    RED = 1,
    YELLOW = 2,
    BLOCKER = 3
};

class ConnectFourGame {
public:
    ConnectFourGame(int rows = 6, int cols = 7);

    bool checkWin(Piece piece);
    int insertPiece(int col, Piece piece);
    void undoMove(int row, int col);
    std::vector<int> getValidColumns() const;
    int minimax(int depth, int alpha, int beta, bool maximizingPlayer, Piece piece, int& bestCol);
    void printBoard() const;
    void reset();
    void setSearchDepth(int depth);
    void setBoard(const std::vector<std::vector<Piece>>& new_board);


private:
    int rows_;
    int cols_;
    int max_search_depth_;
    std::vector<std::vector<Piece>> board_;

    Piece getOpponentPiece(Piece piece) const;
    bool isValidPosition(int row, int col) const;
    bool isWinningSequence(int r_start, int c_start, int dr, int dc, Piece piece) const;
    int evaluateBoard(Piece piece) const;
};
#endif#include <ros/ros.h>
#include <std_msgs/Int32MultiArray.h>
#include <std_msgs/Empty.h>
#include <connect4/GameState.h>
#include "connect_four_game.h"
#include <vector>
#include <string>
#include <fstream>

const int ROWS = 6;
const int COLS = 7;

std::vector<std::vector<int>> board(ROWS, std::vector<int>(COLS, 0));
std::string current_turn;
std::string robot_player = "player2"; // default, will update on game_state msg
int robot_blockers_used = 0;
int blockers_per_player = 2;
bool received_turn_signal = false;

ConnectFourGame game(ROWS, COLS);
ConnectFourGame::Piece robot_piece = ConnectFourGame::Piece::EMPTY;

// Helper: flatten board for publishing
std::vector<int32_t> flattenBoard(const std::vector<std::vector<int>>& board) {
    std::vector<int32_t> flat;
    for (const auto& row : board)
        flat.insert(flat.end(), row.begin(), row.end());
    return flat;
}

// Convert flat array to 2D board matrix (int)
void setBoardFromArray(const std::vector<int32_t>& arr) {
    if (arr.size() != ROWS * COLS) return;
    for (int i = 0; i < ROWS; ++i)
        for (int j = 0; j < COLS; ++j)
            board[i][j] = arr[i * COLS + j];
    ROS_INFO("Board updated from game_state");
}

// Callback for receiving full game state from game_state_manager
void gameStateCallback(const connect4::GameState::ConstPtr& msg) {
    current_turn = msg->current_turn;
    robot_player = msg->robot_player;
    robot_blockers_used = msg->robot_blockers_used;
    blockers_per_player = msg->blockers_per_player;
    setBoardFromArray(msg->board);

    // Set robot_piece according to robot_player string
    if (robot_player == "player1")
        robot_piece = ConnectFourGame::Piece::RED;
    else
        robot_piece = ConnectFourGame::Piece::YELLOW;

    // Update ConnectFourGame board
    std::vector<std::vector<ConnectFourGame::Piece>> new_board(ROWS, std::vector<ConnectFourGame::Piece>(COLS, ConnectFourGame::Piece::EMPTY));
    for (int r = 0; r < ROWS; ++r) {
        for (int c = 0; c < COLS; ++c) {
            switch (board[r][c]) {
                case 1: new_board[r][c] = ConnectFourGame::Piece::RED; break;
                case 2: new_board[r][c] = ConnectFourGame::Piece::YELLOW; break;
                case 3: new_board[r][c] = ConnectFourGame::Piece::BLOCKER; break;
                default: new_board[r][c] = ConnectFourGame::Piece::EMPTY; break;
            }
        }
    }
    game.setBoard(new_board);
}

void robotTurnCallback(const std_msgs::Empty::ConstPtr&) {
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
    ros::init(argc, argv, "logic_node");
    ros::NodeHandle nh;

    ros::Subscriber game_state_sub = nh.subscribe("game_state", 1, gameStateCallback);
    ros::Subscriber robot_turn_sub = nh.subscribe("robot_turn", 1, robotTurnCallback);

    ros::Publisher board_pub = nh.advertise<std_msgs::Int32MultiArray>("board_state/robot", 1);

    game.setSearchDepth(5);

    ros::Rate rate(10);

    while (ros::ok()) {
        ros::spinOnce();

        if (received_turn_signal && ((robot_player == "player1" && current_turn == "Player1") || (robot_player == "player2" && current_turn == "Player2"))) {
            int bestMove = -1;
            int eval = game.minimax(5, -1000000, 1000000, true, robot_piece, bestMove);

            if (bestMove != -1) {
                int row = game.insertPiece(bestMove, robot_piece);

                if (row != -1) {
                    // Update local board matrix accordingly
                    int piece_val = (robot_piece == ConnectFourGame::Piece::RED) ? 1 : 2;
                    board[row][bestMove] = piece_val;

                    printBoardConsole();

                    // Publish the new board state
                    std_msgs::Int32MultiArray board_msg;
                    board_msg.data = flattenBoard(board);
                    board_pub.publish(board_msg);

                    ROS_INFO("Robot played column %d, published new board.", bestMove);
                } else {
                    ROS_WARN("Could not insert piece in selected column.");
                }
            } else {
                ROS_WARN("No valid moves found by minimax.");
            }
            received_turn_signal = false;
        }

        rate.sleep();
    }

    return 0;
}