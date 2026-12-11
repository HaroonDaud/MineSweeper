
#include <iostream>
#include "Game.h"

using namespace std;

// Constructor
Game::Game() {
    initializeDisplayBoard();
}

// Initialize all cells as covered
void Game::initializeDisplayBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            displayBoard[i][j] = '#';
        }
    }
}

// Display the player's board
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
