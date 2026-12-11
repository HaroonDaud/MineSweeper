
#include <iostream>
#include "Game.h"
#include <stack>
#include <queue>
#include <utility>

using namespace std;

// Constructor
Game::Game() {
    historyCount = 0;
    undosUsed = 0;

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

// Save the current board before an action
void Game::saveState() {

    // If history is full, remove the oldest snapshot
    if (historyCount == 3) {

        for (int k = 0; k < 2; k++) {
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    undoHistory[k][i][j] = undoHistory[k + 1][i][j];
                }
            }
        }

        historyCount = 2;
    }

    // Save the current display board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            undoHistory[historyCount][i][j] = displayBoard[i][j];
        }
    }

    historyCount++;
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

// Reveal a selected cell using DFS
void Game::reveal(int row, int col) {

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        cout << "Invalid position!" << endl;
        return;
    }

    if (displayBoard[row][col] != '#') {
        cout << "This cell is already revealed or flagged!" << endl;
        return;
    }

    // Save one snapshot for the entire reveal action
    saveState();

    stack<pair<int, int>> cells;
    cells.push({row, col});

    while (!cells.empty()) {

        pair<int, int> current = cells.top();
        cells.pop();

        int currentRow = current.first;
        int currentCol = current.second;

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

// Reveal cells using BFS
void Game::revealBFS(int row, int col) {

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        cout << "Invalid position!" << endl;
        return;
    }

    if (displayBoard[row][col] != '#') {
        cout << "This cell is already revealed or flagged!" << endl;
        return;
    }

    // Save one snapshot for the entire reveal action
    saveState();

    queue<pair<int, int>> cells;
    cells.push({row, col});

    while (!cells.empty()) {

        pair<int, int> current = cells.front();
        cells.pop();

        int currentRow = current.first;
        int currentCol = current.second;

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

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        cout << "Invalid position!" << endl;
        return;
    }

    if (displayBoard[row][col] == '#') {

        saveState();

        displayBoard[row][col] = 'F';
        cout << "Flag placed!" << endl;
    }
    else if (displayBoard[row][col] == 'F') {

        saveState();

        displayBoard[row][col] = '#';
        cout << "Flag removed!" << endl;
    }
    else {
        cout << "This cell is already revealed!" << endl;
    }
}

// Undo the last action
void Game::undo() {

    // Check the maximum undo limit
    if (undosUsed >= 3) {
        cout << "You have used all 3 undos!" << endl;
        return;
    }

    // Check whether an action is available to undo
    if (historyCount == 0) {
        cout << "There is no action to undo!" << endl;
        return;
    }

    // Get the previous board state
    historyCount--;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            displayBoard[i][j] = undoHistory[historyCount][i][j];
        }
    }

    undosUsed++;

    cout << "Last action undone!" << endl;
}
