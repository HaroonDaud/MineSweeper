
#include <iostream>
#include "Board.h"

using namespace std;

int main() {

    cout << "==========================" << endl;
    cout << "      MINE SWEEPER        " << endl;
    cout << "==========================" << endl;

    Board gameBoard;

    gameBoard.placeMines();

    gameBoard.display();

    return 0;
}
