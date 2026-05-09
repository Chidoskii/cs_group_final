#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

const int N = 9;
const int BOX = 3;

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

bool validValue(const vector<vector<int>>& board, int row, int col, int value) {
    for (int i = 0; i < N; i++) {
        if (board[row][i] == value) return false;
        if (board[i][col] == value) return false;
    }

    int boxStartRow = (row / BOX) * BOX;
    int boxStartCol = (col / BOX) * BOX;

    for (int r = boxStartRow; r < boxStartRow + BOX; r++) {
        for (int c = boxStartCol; c < boxStartCol + BOX; c++) {
            if (board[r][c] == value) return false;
        }
    }

    return true;
}

vector<int> getPossibleValues(const vector<vector<int>>& board, int row, int col) {
    vector<int> possibleValues;

    for (int num = 1; num <= N; num++) {
        if (validValue(board, row, col, num)) {
            possibleValues.push_back(num);
        }
    }

    return possibleValues;
}

bool constraintPropagation(vector<vector<int>>& board) {
    bool changed = true;

    while (changed) {
        changed = false;

        for (int row = 0; row < N; row++) {
            for (int col = 0; col < N; col++) {
                if (board[row][col] == 0) {
                    vector<int> possibleValues = getPossibleValues(board, row, col);

                    if (possibleValues.empty()) {
                        return false;
                    }

                    if (possibleValues.size() == 1) {
                        board[row][col] = possibleValues[0];
                        changed = true;
                    }
                }
            }
        }
    }

    return true;
}

bool isSolved(const vector<vector<int>>& board) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (board[row][col] == 0)
                return false;
        }
    }

    return true;
}

// Minimum Remaining Values:
// choose the empty cell with the fewest possible values
bool findBestEmptyCell(
    const vector<vector<int>>& board,
    int& bestRow,
    int& bestCol,
    vector<int>& bestPossibleValues
) {
    int minChoices = 10;
    bool found = false;

    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (board[row][col] == 0) {
                vector<int> possibleValues = getPossibleValues(board, row, col);

                if (possibleValues.empty()) {
                    bestPossibleValues.clear();
                    bestRow = row;
                    bestCol = col;
                    return true;
                }

                if ((int)possibleValues.size() < minChoices) {
                    minChoices = possibleValues.size();
                    bestRow = row;
                    bestCol = col;
                    bestPossibleValues = possibleValues;
                    found = true;

                    if (minChoices == 1) {
                        return true;
                    }
                }
            }
        }
    }

    return found;
}

bool solveWithPropagationAndBacktracking(vector<vector<int>>& board) {
    if (!constraintPropagation(board)) {
        return false;
    }

    if (isSolved(board)) {
        return true;
    }

    int row, col;
    vector<int> possibleValues;

    if (!findBestEmptyCell(board, row, col, possibleValues)) {
        return true;
    }

    if (possibleValues.empty()) {
        return false;
    }

    for (int value : possibleValues) {
        vector<vector<int>> copy = board;

        copy[row][col] = value;

        if (solveWithPropagationAndBacktracking(copy)) {
            board = copy;
            return true;
        }
    }

    return false;
}

int main() {
    vector<vector<int>> board;

    if (!readBoardFromFile(board, "puzzle.txt")) {
        return 1;
    }

    cout << "Original puzzle:\n";
    printBoard(board);

    if (solveWithPropagationAndBacktracking(board)) {
        cout << "\nSolved puzzle:\n";
        printBoard(board);
    } else {
        cout << "\nNo solution found.\n";
    }

    return 0;
}