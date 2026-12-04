
#include <iostream>
#include "Board.h"

using namespace std;

// Constructor
Board::Board() {
    rows = 9;
    cols = 9;
}


void Board::initialize() {

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            board[i][j] = 0;

        }
    }
}

// Display board
void Board::display() {

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            cout << board[i][j] << " ";

        }

        cout << endl;
    }
}
