
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Board.h"

using namespace std;

// Constructor
Board::Board() {
    initialize();
}

// Initialize every cell with zero
void Board::initialize() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

// Place 10 random mines
void Board::placeMines() {

    srand(time(0));

    int minesPlaced = 0;

    while (minesPlaced < MINES) {

        int row = rand() % ROWS;
        int col = rand() % COLS;

        // Check whether the cell is empty
        if (board[row][col] == 0) {

            board[row][col] = -1;
            minesPlaced++;
        }
    }
}


// Calculate neighboring mines for every safe cell
void Board::calculateNumbers() {

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {

            // Skip cells containing mines
            if (board[i][j] == -1) {
                continue;
            }

            int mineCount = 0;

            // Check all 8 neighboring cells
            for (int rowOffset = -1; rowOffset <= 1; rowOffset++) {
                for (int colOffset = -1; colOffset <= 1; colOffset++) {

                    int newRow = i + rowOffset;
                    int newCol = j + colOffset;

                    // Check board boundaries
                    if (newRow >= 0 && newRow < ROWS &&
                        newCol >= 0 && newCol < COLS) {

                        if (board[newRow][newCol] == -1) {
                            mineCount++;
                        }
                    }
                }
            }

            board[i][j] = mineCount;
        }
    }
}


// Display the board
void Board::display() {
    cout << "\n    ";

    for (int j = 0; j < COLS; j++) {
        cout << j << " ";
    }

    cout << endl;

    for (int i = 0; i < ROWS; i++) {
        cout << i << " | ";

        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == -1)
                cout << "M ";
            else
                cout << board[i][j] << " ";
        }

        cout << endl;
    }
}

