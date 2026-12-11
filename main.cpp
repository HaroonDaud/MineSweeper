
/*#include <iostream>
#include "Board.h"

using namespace std;

int main() {

    cout << "==========================" << endl;
    cout << "      MINE SWEEPER        " << endl;
    cout << "==========================" << endl;

    Board gameBoard;

    gameBoard.placeMines();
    gameBoard.calculateNumbers();
    gameBoard.display();

    return 0;
}*/

#include "Game.h"

int main() {
    Game game;
    game.display();

    return 0;
}
