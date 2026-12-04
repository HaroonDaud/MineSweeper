
#include <iostream>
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
            cout << board[i][j] << " ";
        }

        cout << endl;
    }
}
