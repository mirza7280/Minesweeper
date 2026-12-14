#include <iostream>
#include <cstdlib>
#include <stack>
#include <queue>
#include <utility>

#include "Board.h"

using namespace std;

// Constructor: Initializes the game board and places mines
Board::Board(int mines)
{
    mineCount = mines;

    initializeBoards();       // Initialize both boards
    placeMines();              // Randomly place mines
    calculateAdjacentMines(); // Calculate nearby mines
}

// Function: Initializes internal and display boards
void Board::initializeBoards()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            internalBoard[i][j] = 0;  // Set all cells to 0
            displayBoardArray[i][j] = '#'; // Hide all cells
        }
    }
}

// Function: Places mines randomly on the board
void Board::placeMines()
{
    int minesPlaced = 0;

    while (minesPlaced < mineCount)
    {
        int row = rand() % SIZE; // Generate random row
        int col = rand() % SIZE; // Generate random column

        if (internalBoard[row][col] == 0)
        {
            internalBoard[row][col] = -1; // -1 represents a mine
            minesPlaced++;
        }
    }
}

// STACK: Uses stack to process safe cells and calculate nearby mines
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
                cells.push({i, j}); // Store row and column
            }
        }
    }

    // Pop cells one by one and calculate neighbouring mines
    while (!cells.empty())
    {
        pair<int, int> current = cells.top();
        cells.pop();

        int i = current.first;  // Get row
        int j = current.second; // Get column

        int count = 0;

        // Check all 8 neighbouring positions
        for (int r = -1; r <= 1; r++)
        {
            for (int c = -1; c <= 1; c++)
            {
                if (r == 0 && c == 0)
                    continue; // Skip current cell

                int newRow = i + r;
                int newCol = j + c;

                // Check board boundaries
                if (newRow >= 0 && newRow < SIZE &&
                    newCol >= 0 && newCol < SIZE)
                {
                    if (internalBoard[newRow][newCol] == -1)
                    {
                        count++; // Increase mine count
                    }
                }
            }
        }

        internalBoard[i][j] = count; // Store adjacent mine count
    }
}

// Function: Displays the game board
void Board::showDisplayBoard(bool revealAll) const
{
    cout << "\n       ";

    // Print column numbers
    for (int j = 0; j < SIZE; j++)
        cout << j + 1 << "  ";

    cout << endl;

    // Print rows and their values
    for (int i = 0; i < SIZE; i++)
    {
        cout << "   " << i + 1 << "   ";

        for (int j = 0; j < SIZE; j++)
        {
            if (revealAll)
            {
                // Show all mines and numbers
                if (internalBoard[i][j] == -1)
                    cout << "*  ";
                else
                    cout << internalBoard[i][j] << "  ";
            }
            else
            {
                // Show only visible cells
                cout << displayBoardArray[i][j] << "  ";
            }
        }

        cout << endl;
    }
}

// QUEUE: Uses queue and BFS to reveal neighbouring safe cells
bool Board::revealCell(int row, int col)
{
    // Check whether selected position is inside the board
    if (row < 0 || row >= SIZE ||
        col < 0 || col >= SIZE)
    {
        return false;
    }

    // Check whether cell is already revealed or flagged
    if (displayBoardArray[row][col] != '#')
        return false;

    // Check if selected cell contains a mine
    if (internalBoard[row][col] == -1)
    {
        displayBoardArray[row][col] = '*';
        return true; // Mine found
    }

    queue<pair<int, int>> cells;

    // Reveal the selected safe cell
    displayBoardArray[row][col] =
        '0' + internalBoard[row][col];

    // Add selected cell to the queue
    cells.push({row, col});

    // Process cells until queue becomes empty
    while (!cells.empty())
    {
        pair<int, int> current = cells.front();
        cells.pop(); // Remove first element

        int currentRow = current.first;
        int currentCol = current.second;

        // Only zero cells expand to their neighbours
        if (internalBoard[currentRow][currentCol] == 0)
        {
            // Check all 8 neighbouring cells
            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    int newRow = currentRow + r;
                    int newCol = currentCol + c;

                    // Check board boundaries
                    if (newRow >= 0 && newRow < SIZE &&
                        newCol >= 0 && newCol < SIZE)
                    {
                        // Reveal only hidden and safe cells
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

    return false; // No mine found
}

// Function: Adds or removes a flag from a cell
bool Board::toggleFlag(int row, int col)
{
    // Check board boundaries
    if (row < 0 || row >= SIZE ||
        col < 0 || col >= SIZE)
    {
        return false;
    }

    // Place flag on hidden cell
    if (displayBoardArray[row][col] == '#')
    {
        displayBoardArray[row][col] = 'F';
        return true;
    }

    // Remove flag from flagged cell
    if (displayBoardArray[row][col] == 'F')
    {
        displayBoardArray[row][col] = '#';
        return true;
    }

    return false;
}

// Function: Checks whether a cell contains a mine
bool Board::isMine(int row, int col) const
{
    return internalBoard[row][col] == -1;
}

// Function: Checks whether a cell is hidden
bool Board::isHiddenCell(int row, int col) const
{
    return displayBoardArray[row][col] == '#';
}

// Function: Checks whether a cell has a flag
bool Board::isFlagged(int row, int col) const
{
    return displayBoardArray[row][col] == 'F';
}

// Function: Counts total flags placed on the board
int Board::getFlagsCount() const
{
    int flags = 0;

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (displayBoardArray[i][j] == 'F')
                flags++; // Increase flag count
        }
    }

    return flags;
}

// Function: Calculates how many mines are remaining
int Board::getRemainingMines() const
{
    return mineCount - getFlagsCount();
}

// Function: Checks whether the player has won the game
bool Board::isWon() const
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            // Check all cells that are not mines
            if (internalBoard[i][j] != -1)
            {
                // Hidden or flagged safe cells mean game is not won
                if (displayBoardArray[i][j] == '#' ||
                    displayBoardArray[i][j] == 'F')
                {
                    return false;
                }
            }
        }
    }

    return true; // All safe cells are revealed
}