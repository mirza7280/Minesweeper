#ifndef BOARD_H
#define BOARD_H

class Board
{
private:
    static const int SIZE = 9;

    int internalBoard[SIZE][SIZE];
    char displayBoardArray[SIZE][SIZE];

    int mineCount;

public:
    Board(int mines);

    void initializeBoards();
    void placeMines();
    void calculateAdjacentMines();

    void showDisplayBoard(bool revealAll = false) const;

    bool revealCell(int row, int col);
    bool toggleFlag(int row, int col);

    bool isMine(int row, int col) const;
    bool isHiddenCell(int row, int col) const;
    bool isFlagged(int row, int col) const;

    bool isWon() const;
    int getFlagsCount() const;
    int getRemainingMines() const;
};

#endif