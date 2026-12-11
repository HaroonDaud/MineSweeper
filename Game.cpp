#include <iostream>
#include "Game.h"
#include <stack>
#include <utility>
#include <queue>
#include <utility>

using namespace std;

// Constructor
Game::Game() {
    initializeDisplayBoard();

    internalBoard.placeMines();
    internalBoard.calculateNumbers();
}

// Initialize display board
void Game::initializeDisplayBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            displayBoard[i][j] = '#';
        }
    }
}

// Display player's board
void Game::display() {
    cout << "\n    ";

    for (int j = 0; j < COLS; j++) {
        cout << j << " ";
    }

    cout << endl;

    for (int i = 0; i < ROWS; i++) {
        cout << i << " | ";

        for (int j = 0; j < COLS; j++) {
            cout << displayBoard[i][j] << " ";
        }

        cout << endl;
    }
}

// Reveal a selected cell

void Game::reveal(int row, int col) {

    // Check valid coordinates
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        cout << "Invalid position!" << endl;
        return;
    }

    // Do not reveal an already revealed cell
    if (displayBoard[row][col] != '#') {
        cout << "This cell is already revealed!" << endl;
        return;
    }

    // Stack stores cells that need to be checked
    stack<pair<int, int>> cells;

    cells.push({row, col});

    // Continue until the stack becomes empty
    while (!cells.empty()) {

        pair<int, int> current = cells.top();
        cells.pop();

        int currentRow = current.first;
        int currentCol = current.second;

        // Skip invalid or already revealed cells
        if (currentRow < 0 || currentRow >= ROWS ||
            currentCol < 0 || currentCol >= COLS ||
            displayBoard[currentRow][currentCol] != '#') {
            continue;
        }

        int value = internalBoard.getCell(currentRow, currentCol);

        if (value == -1) {
            displayBoard[currentRow][currentCol] = 'M';
            continue;
        }

        if (value == 0) {

            displayBoard[currentRow][currentCol] = '.';

            // Add all neighboring cells to the stack
            for (int r = -1; r <= 1; r++) {
                for (int c = -1; c <= 1; c++) {

                    if (r == 0 && c == 0) {
                        continue;
                    }

                    cells.push({
                        currentRow + r,
                        currentCol + c
                    });
                }
            }
        }
        else {
            displayBoard[currentRow][currentCol] = '0' + value;
        }
    }
}


// Reveal cells using BFS and a queue
void Game::revealBFS(int row, int col) {

    // Check valid coordinates
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        cout << "Invalid position!" << endl;
        return;
    }

    if (displayBoard[row][col] != '#') {
        cout << "This cell is already revealed or flagged!" << endl;
        return;
    }

    // Queue stores cells waiting to be checked
    queue<pair<int, int>> cells;

    cells.push({row, col});

    while (!cells.empty()) {

        pair<int, int> current = cells.front();
        cells.pop();

        int currentRow = current.first;
        int currentCol = current.second;

        // Skip invalid or already processed cells
        if (currentRow < 0 || currentRow >= ROWS ||
            currentCol < 0 || currentCol >= COLS ||
            displayBoard[currentRow][currentCol] != '#') {
            continue;
        }

        int value = internalBoard.getCell(currentRow, currentCol);

        if (value == -1) {
            displayBoard[currentRow][currentCol] = 'M';
            continue;
        }

        if (value == 0) {

            displayBoard[currentRow][currentCol] = '.';

            // Add all eight neighbors to the queue
            for (int r = -1; r <= 1; r++) {
                for (int c = -1; c <= 1; c++) {

                    if (r == 0 && c == 0) {
                        continue;
                    }

                    cells.push({
                        currentRow + r,
                        currentCol + c
                    });
                }
            }
        }
        else {
            displayBoard[currentRow][currentCol] = '0' + value;
        }
    }
}


// Place or remove a flag
void Game::toggleFlag(int row, int col) {

    // Check board boundaries
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        cout << "Invalid position!" << endl;
        return;
    }

    // Place a flag on a covered cell
    if (displayBoard[row][col] == '#') {
        displayBoard[row][col] = 'F';
        cout << "Flag placed!" << endl;
    }

    // Remove an existing flag
    else if (displayBoard[row][col] == 'F') {
        displayBoard[row][col] = '#';
        cout << "Flag removed!" << endl;
    }

    // Do not flag an already revealed cell
    else {
        cout << "This cell is already revealed!" << endl;
    }
}
