#include <iostream>
#include "Game.h"

using namespace std;

int main() {

    Game game;

    int row, col;

    game.display();

    cout << "\nEnter row and column to reveal: ";
    cin >> row >> col;

    game.reveal(row, col);

    game.display();

    return 0;
}