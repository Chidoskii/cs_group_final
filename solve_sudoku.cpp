#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

const int N = 9;

void printBoard(const vector<vector<int>>& board) {
    cout << "+-------+-------+-------+\n";

    for (int row = 0; row < N; row++) {
        cout << "| ";

        for (int col = 0; col < N; col++) {
            if (board[row][col] == 0)
                cout << ". ";
            else
                cout << board[row][col] << " ";

            if ((col + 1) % 3 == 0)
                cout << "| ";
        }

        cout << "\n";

        if ((row + 1) % 3 == 0)
            cout << "+-------+-------+-------+\n";
    }
}

bool readBoardFromFile(vector<vector<int>>& board, const string& filename) {
    ifstream in(filename);

    if (!in) {
        cerr << "Error: could not open file " << filename << endl;
        return false;
    }

    board.assign(N, vector<int>(N, 0));

    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (!(in >> board[row][col])) {
                cerr << "Error: invalid board format in " << filename << endl;
                return false;
            }
        }
    }

    return true;
}

bool isValid(const vector<vector<int>>& board, int row, int col, int num) {
    // Check row
    for (int c = 0; c < N; c++) {
        if (board[row][c] == num)
            return false;
    }

    // Check column
    for (int r = 0; r < N; r++) {
        if (board[r][col] == num)
            return false;
    }

    // Check 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board[startRow + r][startCol + c] == num)
                return false;
        }
    }

    return true;
}

bool findEmptyCell(const vector<vector<int>>& board, int& row, int& col) {
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (board[row][col] == 0)
                return true;
        }
    }

    return false;
}

bool solveSudoku(vector<vector<int>>& board) {
    int row, col;

    if (!findEmptyCell(board, row, col)) {
        return true;
    }

    for (int num = 1; num <= 9; num++) {
        if (isValid(board, row, col, num)) {
            board[row][col] = num;

            if (solveSudoku(board)) {
                return true;
            }

            board[row][col] = 0;
        }
    }

    return false;
}

int main() {
    vector<vector<int>> board;

    if (!readBoardFromFile(board, "puzzle.txt")) {
        return 1;
    }

    cout << "Input puzzle:\n";
    printBoard(board);

    if (solveSudoku(board)) {
        cout << "\nSolved puzzle:\n";
        printBoard(board);
    } else {
        cout << "\nNo solution found.\n";
    }

    return 0;
}