// FILE 4: Minesweeper - internal board = ARRAY, render board = VECTOR,
// empty cells opened with a QUEUE, and 3 DIFFICULTY LEVELS (Easy / Medium / Hard)
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <queue>
#include <vector>
using namespace std;

// biggest board possible (Hard level) - the internal array uses this size
const int MAX_ROWS = 16;
const int MAX_COLS = 30;

// a tiny structure to store the position of a cell
struct Cell {
    int row;
    int col;
};

class Minesweeper {
private:
    int board[MAX_ROWS][MAX_COLS];   // internal board (ARRAY): -1 = mine, 0-8 = neighbouring mines
    vector<vector<char>> display;    // render board (VECTOR): '#' hidden, 'F' flag, '.' empty, numbers
    int ROWS, COLS, MINES;           // these change with the difficulty level
    int revealedCount;          // how many safe cells are opened
    bool gameOver;

public:
    Minesweeper(int level) {
        // set the board size and number of mines for the chosen level
        if (level == 1) { ROWS = 9;  COLS = 9;  MINES = 10; }   // Easy
        else if (level == 2) { ROWS = 16; COLS = 16; MINES = 40; }   // Medium
        else { ROWS = 16; COLS = 30; MINES = 99; }                   // Hard

        revealedCount = 0;
        gameOver = false;
        display = vector<vector<char>>(ROWS, vector<char>(COLS, '#'));
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                board[r][c] = 0;
        placeMines();
        countNumbers();
    }

    bool isInside(int r, int c) {
        return r >= 0 && r < ROWS && c >= 0 && c < COLS;
    }

    void placeMines() {
        int placed = 0;
        while (placed < MINES) {
            int r = rand() % ROWS;
            int c = rand() % COLS;
            if (board[r][c] != -1) {
                board[r][c] = -1;
                placed++;
            }
        }
    }

    void countNumbers() {
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (board[r][c] == -1) continue;
                int count = 0;
                for (int dr = -1; dr <= 1; dr++) {
                    for (int dc = -1; dc <= 1; dc++) {
                        int nr = r + dr, nc = c + dc;
                        if (isInside(nr, nc) && board[nr][nc] == -1) count++;
                    }
                }
                board[r][c] = count;
            }
        }
    }

    // shows the real value of one cell on the render board
    void revealCell(int r, int c) {
        if (board[r][c] == 0) display[r][c] = '.';
        else display[r][c] = '0' + board[r][c];
        revealedCount++;
    }

    // opens empty cells using a QUEUE:
    // 1. open the clicked cell and put it in the queue
    // 2. take one cell out of the queue
    // 3. if it is empty (0), open all its hidden neighbours and put them in the queue
    // 4. repeat until the queue is empty
    void openEmpty(int startR, int startC) {
        queue<Cell> q;
        revealCell(startR, startC);
        q.push({startR, startC});

        while (!q.empty()) {
            Cell cur = q.front();   // look at the first cell
            q.pop();                // remove it from the queue

            if (board[cur.row][cur.col] != 0) continue;   // numbers don't spread

            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = cur.row + dr;
                    int nc = cur.col + dc;
                    if (isInside(nr, nc) && display[nr][nc] == '#') {
                        revealCell(nr, nc);
                        q.push({nr, nc});
                    }
                }
            }
        }
    }

    void showAllMines() {
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                if (board[r][c] == -1) display[r][c] = '*';
    }

    int flagsPlaced() {
        int n = 0;
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                if (display[r][c] == 'F') n++;
        return n;
    }

    void printBoard() {
        cout << "\nMines left (approx): " << MINES - flagsPlaced() << "\n\n    ";
        for (int c = 0; c < COLS; c++) cout << setw(3) << c + 1;
        cout << "\n";
        for (int r = 0; r < ROWS; r++) {
            cout << setw(3) << r + 1 << " ";
            for (int c = 0; c < COLS; c++) cout << setw(3) << display[r][c];
            cout << "\n";
        }
        cout << "\n";
    }

    void openCell(int r, int c) {
        if (display[r][c] == 'F') {
            cout << "That cell is flagged. Remove the flag first.\n";
        } else if (display[r][c] != '#') {
            cout << "That cell is already open.\n";
        } else if (board[r][c] == -1) {
            showAllMines();
            printBoard();
            cout << "BOOM! You hit a mine. Game over!\n";
            gameOver = true;
        } else {
            openEmpty(r, c);
            if (revealedCount == ROWS * COLS - MINES) {
                printBoard();
                cout << "Congratulations! You won!\n";
                gameOver = true;
            }
        }
    }

    void flagCell(int r, int c) {
        if (display[r][c] == '#') display[r][c] = 'F';
        else if (display[r][c] == 'F') display[r][c] = '#';
        else cout << "You can't flag an open cell.\n";
    }

    int readNumber() {
        int x;
        while (!(cin >> x)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number: ";
        }
        return x;
    }

    void play() {
        while (!gameOver) {
            printBoard();
            cout << "1. Open a cell\n2. Flag / Unflag a cell\nYour choice: ";
            int choice = readNumber();
            if (choice != 1 && choice != 2) {
                cout << "Invalid choice. Enter 1 or 2.\n";
                continue;
            }
            cout << "Enter row (1-" << ROWS << "): ";
            int r = readNumber();
            cout << "Enter column (1-" << COLS << "): ";
            int c = readNumber();
            if (!isInside(r - 1, c - 1)) {
                cout << "That cell is outside the board!\n";
                continue;
            }
            if (choice == 1) openCell(r - 1, c - 1);
            else flagCell(r - 1, c - 1);
        }
    }
};

int chooseLevel() {
    int level = 0;
    while (level < 1 || level > 3) {
        cout << "Choose difficulty:\n";
        cout << "1. Easy   (9 x 9,   10 mines)\n";
        cout << "2. Medium (16 x 16, 40 mines)\n";
        cout << "3. Hard   (16 x 30, 99 mines)\n";
        cout << "Your choice: ";
        if (!(cin >> level)) {
            if (cin.eof()) exit(0);
            cin.clear();
            cin.ignore(1000, '\n');
            level = 0;
        }
    }
    return level;
}

int main() {
    srand(time(0));
    cout << "===== MINESWEEPER =====\n";
    int level = chooseLevel();
    Minesweeper game(level);
    game.play();
    return 0;
}