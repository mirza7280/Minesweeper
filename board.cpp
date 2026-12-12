#include <iostream>
#include <cstdlib>
#include <stack>
#include <queue>
#include <utility>

#include "Board.h"

using namespace std;

Board::Board(int mines)
{
    mineCount = mines;

    initializeBoards();
    placeMines();
    calculateAdjacentMines();
}

void Board::initializeBoards()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            internalBoard[i][j] = 0;
            displayBoardArray[i][j] = '#';
        }
    }
}

void Board::placeMines()
{
    int minesPlaced = 0;

    while (minesPlaced < mineCount)
    {
        int row = rand() % SIZE;
        int col = rand() % SIZE;

        if (internalBoard[row][col] == 0)
        {
            internalBoard[row][col] = -1;
            minesPlaced++;
        }
    }
}

// STACK: Process safe cells to calculate adjacent mines
void Board::calculateAdjacentMines()
{
    stack<pair<int, int>> cells;

    // Push all non-mine cells into the stack
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (internalBoard[i][j] != -1)
            {
                cells.push({i, j});
            }
        }
    }

    // Pop cells and calculate their neighbouring mines
    while (!cells.empty())
    {
        pair<int, int> current = cells.top();
        cells.pop();

        int i = current.first;
        int j = current.second;

        int count = 0;

        for (int r = -1; r <= 1; r++)
        {
            for (int c = -1; c <= 1; c++)
            {
                if (r == 0 && c == 0)
                    continue;

                int newRow = i + r;
                int newCol = j + c;

                if (newRow >= 0 && newRow < SIZE &&
                    newCol >= 0 && newCol < SIZE)
                {
                    if (internalBoard[newRow][newCol] == -1)
                    {
                        count++;
                    }
                }
            }
        }

        internalBoard[i][j] = count;
    }
}

void Board::showDisplayBoard(bool revealAll) const
{
    cout << "\n       ";

    for (int j = 0; j < SIZE; j++)
        cout << j + 1 << "  ";

    cout << endl;

    for (int i = 0; i < SIZE; i++)
    {
        cout << "   " << i + 1 << "   ";

        for (int j = 0; j < SIZE; j++)
        {
            if (revealAll)
            {
                if (internalBoard[i][j] == -1)
                    cout << "*  ";
                else
                    cout << internalBoard[i][j] << "  ";
            }
            else
            {
                cout << displayBoardArray[i][j] << "  ";
            }
        }

        cout << endl;
    }
}

// QUEUE: Reveal neighbouring safe cells using BFS
bool Board::revealCell(int row, int col)
{
    if (row < 0 || row >= SIZE ||
        col < 0 || col >= SIZE)
    {
        return false;
    }

    if (displayBoardArray[row][col] != '#')
        return false;

    // Check if selected cell is a mine
    if (internalBoard[row][col] == -1)
    {
        displayBoardArray[row][col] = '*';
        return true;
    }

    queue<pair<int, int>> cells;

    // Reveal the selected cell
    displayBoardArray[row][col] =
        '0' + internalBoard[row][col];

    // Add the selected cell to the queue
    cells.push({row, col});

    // Process cells until the queue becomes empty
    while (!cells.empty())
    {
        pair<int, int> current = cells.front();
        cells.pop();

        int currentRow = current.first;
        int currentCol = current.second;

        // Only zero cells expand to their neighbours
        if (internalBoard[currentRow][currentCol] == 0)
        {
            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    int newRow = currentRow + r;
                    int newCol = currentCol + c;

                    if (newRow >= 0 && newRow < SIZE &&
                        newCol >= 0 && newCol < SIZE)
                    {
                        // Reveal only hidden, safe cells
                        if (displayBoardArray[newRow][newCol] == '#' &&
                            internalBoard[newRow][newCol] != -1)
                        {
                            displayBoardArray[newRow][newCol] =
                                '0' + internalBoard[newRow][newCol];

                            cells.push({newRow, newCol});
                        }
                    }
                }
            }
        }
    }

    return false;
}

bool Board::toggleFlag(int row, int col)
{
    if (row < 0 || row >= SIZE ||
        col < 0 || col >= SIZE)
    {
        return false;
    }

    if (displayBoardArray[row][col] == '#')
    {
        displayBoardArray[row][col] = 'F';
        return true;
    }

    if (displayBoardArray[row][col] == 'F')
    {
        displayBoardArray[row][col] = '#';
        return true;
    }

    return false;
}

bool Board::isMine(int row, int col) const
{
    return internalBoard[row][col] == -1;
}

bool Board::isHiddenCell(int row, int col) const
{
    return displayBoardArray[row][col] == '#';
}

bool Board::isFlagged(int row, int col) const
{
    return displayBoardArray[row][col] == 'F';
}

int Board::getFlagsCount() const
{
    int flags = 0;

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (displayBoardArray[i][j] == 'F')
                flags++;
        }
    }

    return flags;
}

int Board::getRemainingMines() const
{
    return mineCount - getFlagsCount();
}

bool Board::isWon() const
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (internalBoard[i][j] != -1)
            {
                if (displayBoardArray[i][j] == '#' ||
                    displayBoardArray[i][j] == 'F')
                {
                    return false;
                }
            }
        }
    }

    return true;
}