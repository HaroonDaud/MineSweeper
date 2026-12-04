
#include <iostream>
#include "Board.h"

using namespace std;

int main() {

    Board gameBoard;

    gameBoard.initialize();

    cout << "===== MINE SWEEPER =====" << endl;

    gameBoard.display();

    return 0;
}
