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

// Main function
int main()
{
    srand(static_cast<unsigned int>(time(0)));

    char playAgain = 'Y';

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

        while (!(cin >> difficulty) ||
               difficulty < 1 || difficulty > 3)
        {
            cout << "Invalid choice! Enter 1, 2 or 3: ";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        // Set difficulty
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

        // Create game object
        Board game(mines);

        // Start timer
        auto startTime = Clock::now();

        bool gameOver = false;

        // Game loop
        while (!gameOver)
        {
            // Calculate elapsed time
            auto currentTime = Clock::now();

            int elapsedSeconds =
                chrono::duration_cast<chrono::seconds>(
                    currentTime - startTime
                ).count();

            int remainingTime = timeLimit - elapsedSeconds;

            // Check timeout
            if (remainingTime <= 0)
            {
                cout << "\n\nTIME'S UP! GAME OVER!\n";

                game.showDisplayBoard(true);

                break;
            }

            // Display game
            cout << "\n===== MINESWEEPER =====\n";

            game.showDisplayBoard();

            cout << "\nTime Remaining: "
                 << remainingTime / 60 << ":"
                 << setw(2) << setfill('0')
                 << remainingTime % 60
                 << setfill(' ') << endl;

            cout << "Mines Remaining: "
                 << game.getRemainingMines() << endl;

            // Player input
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

            action = toupper(action);

            // Check time again after input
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

            // Convert user input to array indexes
            row--;
            col--;

            // Check valid position
            if (row < 0 || row >= 9 ||
                col < 0 || col >= 9)
            {
                cout << "Invalid row or column!\n";
                continue;
            }

            // Flag action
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

            // Reveal action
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

                if (hitMine)
                {
                    cout << "\nBOOM! You hit a mine!\n";
                    cout << "GAME OVER!\n";

                    game.showDisplayBoard(true);

                    gameOver = true;
                }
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

        // Restart option
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> playAgain;
    }

    cout << "\nThanks for playing Minesweeper!\n";

    return 0;
}