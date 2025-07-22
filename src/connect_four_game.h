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

    bool checkWin(Piece piece) const;
    int insertPiece(int col, Piece piece);
    void undoMove(int row, int col);
    std::vector<int> getValidColumns() const;
    int minimax(int depth, int alpha, int beta, bool maximizingPlayer, Piece piece, int& bestCol);
    void printBoard() const;
    void reset();
    void setSearchDepth(int depth);
    void setBoard(const std::vector<std::vector<Piece>>& new_board);
    std::tuple<int, int, bool> evaluateBestMoveWithBlocker(bool canUseBlocker, Piece robot_piece);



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
#endif