
#ifndef GAME_H
#define GAME_H

#include "Board.h"

class Game {
private:
    static const int ROWS = 9;
    static const int COLS = 9;

    Board internalBoard;
    char displayBoard[ROWS][COLS];

    // Undo history
    char undoHistory[3][ROWS][COLS];
    bool undoGameOver[3];
    bool undoGameWon[3];

    int historyCount;
    int undosUsed;

    // Game status
    bool gameOver;
    bool gameWon;

    void saveState();
    void revealAllMines();
    void checkWin();

public:
    Game();

    void initializeDisplayBoard();
    void display();

    void reveal(int row, int col);
    void revealBFS(int row, int col);
    void toggleFlag(int row, int col);
    void undo();
};

#endif
