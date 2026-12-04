
#ifndef BOARD_H
#define BOARD_H

class Board {
private:
    int rows;
    int cols;
    int board[9][9];

public:
    Board();

    void initialize();

    void display();
};

#endif
