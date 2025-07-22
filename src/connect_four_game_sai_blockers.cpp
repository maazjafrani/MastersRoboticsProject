#include "connect_four_game_sai.h"
#include <iostream>
#include <limits>

ConnectFourGame::ConnectFourGame(int rows, int cols)
    : rows_(rows), cols_(cols), max_search_depth_(4), board_(rows, std::vector<Piece>(cols, Piece::EMPTY)) {}

void ConnectFourGame::reset() {
    board_ = std::vector<std::vector<Piece>>(rows_, std::vector<Piece>(cols_, Piece::EMPTY));
}

void ConnectFourGame::setSearchDepth(int depth) {
    max_search_depth_ = depth;
}

void ConnectFourGame::setBoard(const std::vector<std::vector<Piece>>& new_board) {
    board_ = new_board;
}

int ConnectFourGame::insertPiece(int col, Piece piece) {
    for (int row = rows_ - 1; row >= 0; --row) {
        if (board_[row][col] == Piece::EMPTY) {
            board_[row][col] = piece;
            return row;
        }
    }
    return -1;  // Invalid move
}

void ConnectFourGame::undoMove(int row, int col) {
    board_[row][col] = Piece::EMPTY;
}

std::vector<int> ConnectFourGame::getValidColumns() const {
    std::vector<int> valid;
    for (int col = 0; col < cols_; ++col) {
        if (board_[0][col] == Piece::EMPTY) {
            valid.push_back(col);
        }
    }
    return valid;
}

Piece ConnectFourGame::getOpponentPiece(Piece piece) const {
    return (piece == Piece::RED) ? Piece::YELLOW : Piece::RED;
}

bool ConnectFourGame::isValidPosition(int row, int col) const {
    return row >= 0 && row < rows_ && col >= 0 && col < cols_;
}

bool ConnectFourGame::isWinningSequence(int r, int c, int dr, int dc, Piece piece) const {
    for (int i = 0; i < 4; ++i) {
        int nr = r + i * dr;
        int nc = c + i * dc;
        if (!isValidPosition(nr, nc) || board_[nr][nc] != piece) {
            return false;
        }
    }
    return true;
}

bool ConnectFourGame::checkWin(Piece piece) const {
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            if (isWinningSequence(r, c, 0, 1, piece) ||  // Horizontal
                isWinningSequence(r, c, 1, 0, piece) ||  // Vertical
                isWinningSequence(r, c, 1, 1, piece) ||  // Diagonal 
                isWinningSequence(r, c, 1, -1, piece)) { // Diagonal 
                return true;
            }
        }
    }
    return false;
}

int ConnectFourGame::evaluateBoard(Piece piece) const {
    // Placeholder for actual heuristic evaluation function
    // For now, just 0 means neutral
    return 0;
}

int ConnectFourGame::minimax(int depth, int alpha, int beta, bool maximizingPlayer, Piece piece, int& bestCol) {
    std::vector<int> validCols = getValidColumns();
    bool is_terminal = validCols.empty() || checkWin(piece) || checkWin(getOpponentPiece(piece));

    if (depth == 0 || is_terminal) {
        return evaluateBoard(piece);
    }

    int bestScore = maximizingPlayer ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

    for (int col : validCols) {
        int row = insertPiece(col, maximizingPlayer ? piece : getOpponentPiece(piece));
        int dummy;
        int score = minimax(depth - 1, alpha, beta, !maximizingPlayer, piece, dummy);
        undoMove(row, col);

        if (maximizingPlayer) {
            if (score > bestScore) {
                bestScore = score;
                bestCol = col;
            }
            alpha = std::max(alpha, score);
        } else {
            bestScore = std::min(bestScore, score);
            beta = std::min(beta, score);
        }

        if (beta <= alpha) break;
    }
    return bestScore;
}

std::tuple<int, int, bool> ConnectFourGame::evaluateBestMoveWithBlocker(bool canUseBlocker, Piece robot_piece) {
    int bestCol = -1;
    int bestScore = std::numeric_limits<int>::min();
    bool useBlocker = false;

    std::vector<int> validCols = getValidColumns();

    for (int col : validCols) {
        int row = insertPiece(col, robot_piece);
        int dummy;
        int score = minimax(max_search_depth_, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false, robot_piece, dummy);
        undoMove(row, col);

        if (score > bestScore) {
            bestScore = score;
            bestCol = col;
            useBlocker = false;
        }
    }

    if (canUseBlocker) {
        for (int col : validCols) {
            int row = insertPiece(col, Piece::BLOCKER);
            int dummy;
            int score = minimax(max_search_depth_, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false, robot_piece, dummy);
            undoMove(row, col);

            if (score > bestScore) {
                bestScore = score;
                bestCol = col;
                useBlocker = true;
            }
        }
    }

    return {bestCol, bestScore, useBlocker};
}

void ConnectFourGame::printBoard() const {
    for (const auto& row : board_) {
        for (const auto& cell : row) {
            std::cout << static_cast<int>(cell) << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "-----------------------------" << std::endl;
}
