
#ifndef BOARD_H
#define BOARD_H

class Board {
private:
    static const int ROWS = 9;
    static const int COLS = 9;
    static const int MINES = 10;

    int board[ROWS][COLS];

public:
    Board();

    void initialize();
    void placeMines();
    void calculateNumbers();
    void display();
};

#endif
