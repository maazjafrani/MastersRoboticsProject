#include "connect_four_game.h"
#include <iostream>
#include <limits>
#include <tuple>
#include <ros/ros.h>

ConnectFourGame::ConnectFourGame(int rows, int cols)
    : rows_(rows), cols_(cols), max_search_depth_(5), board_(rows, std::vector<Piece>(cols, Piece::EMPTY)) {}

void ConnectFourGame::reset() {
    for (auto& row : board_) {
        std::fill(row.begin(), row.end(), Piece::EMPTY);
    }
}

void ConnectFourGame::setSearchDepth(int depth) {
    max_search_depth_ = depth;
}

bool ConnectFourGame::isValidPosition(int row, int col) const {
    return (row >= 0 && row < rows_ && col >= 0 && col < cols_);
}

int ConnectFourGame::insertPiece(int col, Piece piece) {
    if (col < 0 || col >= cols_) return -1;
    for (int row = rows_ - 1; row >= 0; --row) {
        if (board_[row][col] == Piece::EMPTY) {
            board_[row][col] = piece;
            //ROS_INFO("[ConnectFourGame] Inserted piece %d at row %d, column %d", static_cast<int>(piece), row, col);
            return row;
        }
    }
    
    return -1; // column full
}

void ConnectFourGame::undoMove(int row, int col) {
    if (isValidPosition(row, col)) {
        board_[row][col] = Piece::EMPTY;
    }
}

std::vector<int> ConnectFourGame::getValidColumns() const {
    std::vector<int> valid_cols;
    for (int c = 0; c < cols_; ++c) {
        if (board_[0][c] == Piece::EMPTY) {
            valid_cols.push_back(c);
        }
    }
    return valid_cols;
}

void ConnectFourGame::setBoard(const std::vector<std::vector<Piece>>& new_board) {
    board_ = new_board;
    ROS_INFO("[ConnectFourGame] Board updated from external source.");
    for (const auto& row : board_) {
        std::string line;
        for (const auto& cell : row) {
            line += std::to_string(static_cast<int>(cell)) + " ";
        }
        ROS_INFO("[ConnectFourGame] %s", line.c_str());
    } 
}

Piece ConnectFourGame::getOpponentPiece(Piece piece) const {
    if (piece == Piece::RED) return Piece::YELLOW;
    if (piece == Piece::YELLOW) return Piece::RED;
    return Piece::EMPTY;
}

bool ConnectFourGame::isWinningSequence(int r_start, int c_start, int dr, int dc, Piece piece) const {
    const int win_length = 4;
    for (int i = 0; i < win_length; ++i) {
        Piece p = board_[r_start + i * dr][c_start + i * dc];
        if (p == Piece::BLOCKER) return false;  // blockers break sequences
        if (p != piece) return false;
    }
    return true;
}

bool ConnectFourGame::checkWin(Piece piece) const {
    const int win_length = 4;
    // Horizontal
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c <= cols_ - win_length; ++c) {
            if (isWinningSequence(r, c, 0, 1, piece)) return true;
        }
    }
    // Vertical
    for (int c = 0; c < cols_; ++c) {
        for (int r = 0; r <= rows_ - win_length; ++r) {
            if (isWinningSequence(r, c, 1, 0, piece)) return true;
        }
    }
    // Diagonal TL-BR
    for (int r = 0; r <= rows_ - win_length; ++r) {
        for (int c = 0; c <= cols_ - win_length; ++c) {
            if (isWinningSequence(r, c, 1, 1, piece)) return true;
        }
    }
    // Diagonal BL-TR
    for (int r = win_length - 1; r < rows_; ++r) {
        for (int c = 0; c <= cols_ - win_length; ++c) {
            if (isWinningSequence(r, c, -1, 1, piece)) return true;
        }
    }
    return false;
}

int ConnectFourGame::evaluateBoard(Piece piece) const {
    int score = 0;

    auto countSequences = [&](int length, Piece p) {
        int count = 0;
        auto checkSeq = [&](int r, int c, int dr, int dc) {
            int piecesCount = 0;
            int emptyCount = 0;
            for (int i = 0; i < length; ++i) {
                Piece curr = board_[r + i*dr][c + i*dc];
                if (curr == Piece::BLOCKER) return false;  // sequence blocked
                if (curr == p) piecesCount++;
                else if (curr == Piece::EMPTY) emptyCount++;
                else return false; // other player's piece blocks sequence
            }
            // Count sequences that are exactly length (all pieces)
            return piecesCount == length;
        };

        for (int r = 0; r < rows_; ++r) {
            for (int c = 0; c < cols_; ++c) {
                if (r + length <= rows_) // vertical
                    if (checkSeq(r,c,1,0)) count++;
                if (c + length <= cols_) { // horizontal
                    if (checkSeq(r,c,0,1)) count++;
                    if (r + length <= rows_) { // diagonal TL-BR
                        if (checkSeq(r,c,1,1)) count++;
                    }
                    if (r - length + 1 >= 0) { // diagonal BL-TR
                        if (checkSeq(r,c,-1,1)) count++;
                    }
                }
            }
        }
        return count;
    };

    score += 10 * countSequences(2, piece);
    score += 50 * countSequences(3, piece);
    score += 1000 * (checkWin(piece) ? 1 : 0);

    Piece opp = getOpponentPiece(piece);
    score -= 20 * countSequences(2, opp);
    score -= 100 * countSequences(3, opp);
    score -= 1000 * (checkWin(opp) ? 1 : 0);

    return score;
}

int ConnectFourGame::minimax(int depth, int alpha, int beta, bool maximizingPlayer, Piece piece, int& bestCol) {
    if (depth == 0 || checkWin(piece) || checkWin(getOpponentPiece(piece))) {
        return evaluateBoard(piece);
    }

    std::vector<int> validCols = getValidColumns();

    if (validCols.empty()) {
        return 0; // draw
    }

    if (maximizingPlayer) {
        int maxEval = std::numeric_limits<int>::min();
        for (int col : validCols) {
            int row = insertPiece(col, piece);
            if (row == -1) continue;
            int eval = minimax(depth - 1, alpha, beta, false, piece, bestCol);
            undoMove(row, col);
            if (eval > maxEval) {
                maxEval = eval;
                if (depth == max_search_depth_) {
                    bestCol = col;
                }
            }
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int minEval = std::numeric_limits<int>::max();
        Piece opp = getOpponentPiece(piece);
        for (int col : validCols) {
            int row = insertPiece(col, opp);
            if (row == -1) continue;
            int eval = minimax(depth - 1, alpha, beta, true, piece, bestCol);
            undoMove(row, col);
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

std::tuple<int, int, bool> ConnectFourGame::evaluateBestMoveWithBlocker(bool canUseBlocker, Piece robot_piece) {
    int bestCol = -1;
    int baseScore = minimax(max_search_depth_, -1000000, 1000000, true, robot_piece, bestCol);
    bool useBlocker = false;
    int bestBlockerCol = -1;

    if (!canUseBlocker)
        return {bestCol, -1, false};

    for (int col = 0; col < cols_; ++col) {
        int row = insertPiece(col, Piece::BLOCKER);
        if (row == -1) continue;

        int trialCol = -1;
        int score = minimax(max_search_depth_, -1000000, 1000000, true, robot_piece, trialCol);
        undoMove(row, col);

        if (score > baseScore) {
            baseScore = score;
            bestCol = trialCol;
            bestBlockerCol = col;
            useBlocker = true;
        }
    }

    return {bestCol, bestBlockerCol, useBlocker};
}

void ConnectFourGame::printBoard() const {
    for (const auto& row : board_) {
        for (auto cell : row) {
            int val = static_cast<int>(cell);
            std::cout << val << " ";
        }
        std::cout << "\n";
    }
}