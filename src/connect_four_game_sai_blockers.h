#ifndef CONNECT_FOUR_GAME_SAI_H
#define CONNECT_FOUR_GAME_SAI_H

#include <vector>
#include <tuple>

enum class Piece : int {
    EMPTY = 0,
    RED = 1,
    YELLOW = 2,
    BLOCKER = 3
};

class ConnectFourGame {
public:
    ConnectFourGame(int rows = 6, int cols = 7);

    // Check if the given piece has a winning line
    bool checkWin(Piece piece) const;

    // Insert a piece in the given column; returns row index or -1 if failed
    int insertPiece(int col, Piece piece);

    // Undo a move at the given position
    void undoMove(int row, int col);

    // Get all valid columns where a move can be played
    std::vector<int> getValidColumns() const;

    // Minimax algorithm for move decision
    int minimax(int depth, int alpha, int beta, bool maximizingPlayer, Piece piece, int& bestCol);

    // Print the current board to console
    void printBoard() const;

    // Reset the board
    void reset();

    // Set search depth for minimax
    void setSearchDepth(int depth);

    // Set a new board state
    void setBoard(const std::vector<std::vector<Piece>>& new_board);

    // Evaluate best move and whether to play a blocker
    std::tuple<int, int, bool> evaluateBestMoveWithBlocker(bool canUseBlocker, Piece robot_piece);

    // Get current board (for external inspection)
    std::vector<std::vector<Piece>> getBoard() const { return board_; }

private:
    int rows_;
    int cols_;
    int max_search_depth_;
    std::vector<std::vector<Piece>> board_;

    // Get the opponent’s piece (used for AI)
    Piece getOpponentPiece(Piece piece) const;

    // Validate a position is in bounds
    bool isValidPosition(int row, int col) const;

    // Check 4-in-a-line from start using given direction
    bool isWinningSequence(int r_start, int c_start, int dr, int dc, Piece piece) const;

    // Heuristic board evaluation
    int evaluateBoard(Piece piece) const;
};

#endif
