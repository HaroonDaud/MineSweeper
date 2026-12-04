
#ifndef BOARD_H
#define BOARD_H

class Board {
private:
    static const int ROWS = 9;
    static const int COLS = 9;

    int board[ROWS][COLS];

public:
    Board();

    void initialize();
    void display();
};

#endif
