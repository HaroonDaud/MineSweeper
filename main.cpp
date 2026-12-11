
#include <iostream>
#include "Game.h"

using namespace std;

int main() {

    Game game;

    char command;
    int row, col;

    cout << "===== MINE SWEEPER =====" << endl;

    while (true) {

        game.display();

        cout <<"\nEnter command (r = DFS, b = BFS, f = flag, q = quit): ";
        cin >> command;

        if (command == 'q') {
            cout << "Thanks for playing!" << endl;
            break;
        }

        if (command == 'r' || command == 'b' || command == 'f') {

            cout << "Enter row and column: ";
            cin >> row >> col;

            if (command == 'r') {
                game.reveal(row, col);
            }
            else if (command == 'b') {
               game.revealBFS(row, col);
            }
            else {
                game.toggleFlag(row, col);
            }
        }
        else {
            cout << "Invalid command!" << endl;
        }
    }

    return 0;
}
