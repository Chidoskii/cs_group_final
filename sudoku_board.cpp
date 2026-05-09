#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <string>

using namespace std;

const int N = 9;


random_device rd;
mt19937 gen(rd());


bool isValid(vector<vector<int>>& board, int row, int col, int num) {
    for (int i = 0; i < N; i++) {
        if (board[row][i] == num || board[i][col] == num)
            return false;
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[startRow + i][startCol + j] == num)
                return false;

    return true;
}


bool fillBoard(vector<vector<int>>& board, int row, int col) {
    if (row == N) return true;

    int nextRow = (col == N - 1) ? row + 1 : row;
    int nextCol = (col + 1) % N;

    if (board[row][col] != 0)
        return fillBoard(board, nextRow, nextCol);

    vector<int> nums = {1,2,3,4,5,6,7,8,9};
    shuffle(nums.begin(), nums.end(), gen);

    for (int num : nums) {
        if (isValid(board, row, col, num)) {
            board[row][col] = num;

            if (fillBoard(board, nextRow, nextCol))
                return true;

            board[row][col] = 0;
        }
    }

    return false;
}


void removeCells(vector<vector<int>>& board, int K) {
    uniform_int_distribution<> dist(0, 8);

    while (K > 0) {
        int row = dist(gen);
        int col = dist(gen);

        if (board[row][col] != 0) {
            board[row][col] = 0;
            K--;
        }
    }
}


void printBoard(const vector<vector<int>>& board) {
    cout << "+-------+-------+-------+\n";

    for (int i = 0; i < N; i++) {
        cout << "| ";
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 0) cout << ". ";
            else cout << board[i][j] << " ";

            if ((j + 1) % 3 == 0) cout << "| ";
        }
        cout << "\n";

        if ((i + 1) % 3 == 0)
            cout << "+-------+-------+-------+\n";
    }
}

#include <fstream>

void saveBoardToFile(const vector<vector<int>>& board, const string& filename) {
    ofstream out(filename);

    if (!out) {
        cerr << "Error: could not open file " << filename << endl;
        return;
    }

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            out << board[i][j];
            if (j < 8) out << " ";
        }
        out << "\n";
    }

    out.close();
}

int main(int argc, char* argv[]) {
    vector<vector<int>> board(N, vector<int>(N, 0));

    int cellsToRemove = 40; // default

    if (argc >= 2) {
        cellsToRemove = stoi(argv[1]);
    }

    fillBoard(board, 0, 0);

    cout << "Full Solution:\n";
    printBoard(board);

    removeCells(board, cellsToRemove);

    cout << "\nPuzzle:\n";
    printBoard(board);

    cout << "\nCells removed: " << cellsToRemove << endl;

    saveBoardToFile(board, "puzzle.txt");
    cout << "Puzzle saved to puzzle.txt\n";

    return 0;
}