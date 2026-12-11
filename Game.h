
#ifndef GAME_H
#define GAME_H

class Game {
private:
    static const int ROWS = 9;
    static const int COLS = 9;

    char displayBoard[ROWS][COLS];

public:
    Game();

    void initializeDisplayBoard();
    void display();
};

#endif
