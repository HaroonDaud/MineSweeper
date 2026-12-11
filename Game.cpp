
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

    gameOver = false;
    gameWon = false;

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

// Save board and game status before an action
void Game::saveState() {

    if (historyCount == 3) {

        // Remove the oldest snapshot
        for (int k = 0; k < 2; k++) {
            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    undoHistory[k][i][j] = undoHistory[k + 1][i][j];
                }
            }

            undoGameOver[k] = undoGameOver[k + 1];
            undoGameWon[k] = undoGameWon[k + 1];
        }

        historyCount = 2;
    }

    // Save current display board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            undoHistory[historyCount][i][j] = displayBoard[i][j];
        }
    }

    // Save game status
    undoGameOver[historyCount] = gameOver;
    undoGameWon[historyCount] = gameWon;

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

    if (gameWon) {
        cout << "\nYOU WIN! Congratulations!" << endl;
    }
    else if (gameOver) {
        cout << "\nGAME OVER! You hit a mine!" << endl;
    }
}

// Reveal all mines after losing
void Game::revealAllMines() {

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {

            if (internalBoard.getCell(i, j) == -1) {
                displayBoard[i][j] = 'M';
            }
        }
    }
}

// Check whether all safe cells have been revealed
void Game::checkWin() {

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {

            // A safe cell must not remain covered or flagged
            if (internalBoard.getCell(i, j) != -1 &&
                (displayBoard[i][j] == '#' ||
                 displayBoard[i][j] == 'F')) {

                return;
            }
        }
    }

    gameWon = true;
    gameOver = true;

    cout << "\nCongratulations! You revealed all safe cells!" << endl;
}

// Reveal a selected cell using DFS
void Game::reveal(int row, int col) {

    if (gameOver) {
        cout << "The game has ended. No more moves allowed!" << endl;
        return;
    }

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        cout << "Invalid position!" << endl;
        return;
    }

    if (displayBoard[row][col] != '#') {
        cout << "This cell is already revealed or flagged!" << endl;
        return;
    }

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

            gameOver = true;
            revealAllMines();

            cout << "\nBOOM! You hit a mine!" << endl;
            return;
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

    checkWin();
}

// Reveal cells using BFS
void Game::revealBFS(int row, int col) {

    if (gameOver) {
        cout << "The game has ended. No more moves allowed!" << endl;
        return;
    }

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        cout << "Invalid position!" << endl;
        return;
    }

    if (displayBoard[row][col] != '#') {
        cout << "This cell is already revealed or flagged!" << endl;
        return;
    }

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

            gameOver = true;
            revealAllMines();

            cout << "\nBOOM! You hit a mine!" << endl;
            return;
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

    checkWin();
}

// Place or remove a flag
void Game::toggleFlag(int row, int col) {

    if (gameOver) {
        cout << "The game has ended. No more moves allowed!" << endl;
        return;
    }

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

    if (undosUsed >= 3) {
        cout << "You have used all 3 undos!" << endl;
        return;
    }

    if (historyCount == 0) {
        cout << "There is no action to undo!" << endl;
        return;
    }

    historyCount--;

    // Restore display board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            displayBoard[i][j] = undoHistory[historyCount][i][j];
        }
    }

    // Restore game status
    gameOver = undoGameOver[historyCount];
    gameWon = undoGameWon[historyCount];

    undosUsed++;

    cout << "Last action undone!" << endl;
}
