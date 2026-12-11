
#ifndef GAME_H
#define GAME_H

#include "Board.h"

class Game {
private:
    static const int ROWS = 9;
    static const int COLS = 9;

    Board internalBoard;
    char displayBoard[ROWS][COLS];

    // Undo history: stores the last 3 board states
    char undoHistory[3][ROWS][COLS];

    int historyCount;
    int undosUsed;

    void saveState();

public:
    Game();

    void initializeDisplayBoard();
    void display();
    void reveal(int row, int col);
    void toggleFlag(int row, int col);
    void revealBFS(int row, int col);

    void undo();
};

#endif
