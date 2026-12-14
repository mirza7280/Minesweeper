
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <limits>
#include <cctype>

#include "Board.h"

using namespace std;

using Clock = chrono::steady_clock;

int main()
{
    // Initialize random number generator
    srand(static_cast<unsigned int>(time(0)));

    char playAgain = 'Y';

    // Repeat game if player chooses Y
    while (toupper(playAgain) == 'Y')
    {
        int difficulty;
        int mines;
        int timeLimit;

        // Difficulty selection
        cout << "\n===== MINESWEEPER =====\n";
        cout << "1. Easy\n";
        cout << "2. Medium\n";
        cout << "3. Hard\n";

        cout << "Select difficulty: ";

        // Validate difficulty input
        while (!(cin >> difficulty) ||
               difficulty < 1 || difficulty > 3)
        {
            cout << "Invalid choice! Enter 1, 2 or 3: ";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // Set mines and time according to difficulty
        if (difficulty == 1)
        {
            mines = 10;
            timeLimit = 180;

            cout << "\nEasy Mode Selected!\n";
        }
        else if (difficulty == 2)
        {
            mines = 15;
            timeLimit = 120;

            cout << "\nMedium Mode Selected!\n";
        }
        else
        {
            mines = 20;
            timeLimit = 90;

            cout << "\nHard Mode Selected!\n";
        }

        // Create game board
        Board game(mines);

        // Start game timer
        auto startTime = Clock::now();

        bool gameOver = false;

        // Main game loop
        while (!gameOver)
        {
            auto currentTime = Clock::now();

            int elapsedSeconds =
                chrono::duration_cast<chrono::seconds>(
                    currentTime - startTime
                ).count();

            int remainingTime = timeLimit - elapsedSeconds;

            // Check whether time has expired
            if (remainingTime <= 0)
            {
                cout << "\n\nTIME'S UP! GAME OVER!\n";
                game.showDisplayBoard(true);
                break;
            }

            // Display board and game information
            cout << "\n):----- MINESWEEPER -----:(\n";

            game.showDisplayBoard();

            cout << "\nTime Remaining: "
                 << remainingTime / 60 << ":"
                 << setw(2) << setfill('0')
                 << remainingTime % 60
                 << setfill(' ') << endl;

            cout << "Mines Remaining: "
                 << game.getRemainingMines() << endl;

            // Get player input
            int row, col;
            char action;

            cout << "\nEnter row, column and action:\n";

            if (!(cin >> row >> col >> action))
            {
                cout << "Invalid input! Try again.\n";

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );

                continue;
            }

            // Convert action to uppercase
            action = toupper(static_cast<unsigned char>(action));

            // Check timer again after player input
            currentTime = Clock::now();

            elapsedSeconds =
                chrono::duration_cast<chrono::seconds>(
                    currentTime - startTime
                ).count();

            remainingTime = timeLimit - elapsedSeconds;

            if (remainingTime <= 0)
            {
                cout << "\nTIME'S UP! GAME OVER!\n";
                game.showDisplayBoard(true);
                break;
            }

            // Convert user positions into array indexes (0-8)
            row--;
            col--;

            // Validate row and column
            if (row < 0 || row >= 9 ||
                col < 0 || col >= 9)
            {
                cout << "Invalid row or column!\n";
                continue;
            }

            // Flag or unflag a cell
            if (action == 'F')
            {
                if (game.toggleFlag(row, col))
                {
                    cout << "Flag updated!\n";
                }
                else
                {
                    cout << "Cannot flag this cell!\n";
                }
            }

            // Reveal a selected cell
            else if (action == 'R')
            {
                if (game.isFlagged(row, col))
                {
                    cout << "Remove the flag first!\n";
                    continue;
                }

                if (!game.isHiddenCell(row, col))
                {
                    cout << "Cell is already revealed!\n";
                    continue;
                }

                bool hitMine = game.revealCell(row, col);

                // Check whether player hit a mine
                if (hitMine)
                {
                    cout << "\nBOOM! You hit a mine!\n";
                    cout << "GAME OVER!\n";

                    game.showDisplayBoard(true);
                    gameOver = true;
                }

                // Check whether player won
                else if (game.isWon())
                {
                    cout << "\nCONGRATULATIONS!\n";
                    cout << "YOU WIN!\n";

                    game.showDisplayBoard(true);
                    gameOver = true;
                }
            }

            else
            {
                cout << "Invalid action! Use R or F.\n";
            }
        }

        // Ask player whether to restart
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> playAgain;
    }

    cout << "\nThanks for playing Minesweeper!\n";

    return 0;
}
