#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
#include <omp.h>

using namespace std;

const int N = 9;
const string DIGITS = "123456789";

vector<vector<int>> units;
vector<vector<int>> peers;

int cellIndex(int row, int col) {
    return row * 9 + col;
}

void buildUnitsAndPeers() {
    units.clear();
    peers.assign(81, vector<int>());

    // Rows
    for (int r = 0; r < 9; r++) {
        vector<int> unit;
        for (int c = 0; c < 9; c++) {
            unit.push_back(cellIndex(r, c));
        }
        units.push_back(unit);
    }

    // Columns
    for (int c = 0; c < 9; c++) {
        vector<int> unit;
        for (int r = 0; r < 9; r++) {
            unit.push_back(cellIndex(r, c));
        }
        units.push_back(unit);
    }

    // Boxes
    for (int br = 0; br < 3; br++) {
        for (int bc = 0; bc < 3; bc++) {
            vector<int> unit;
            for (int r = br * 3; r < br * 3 + 3; r++) {
                for (int c = bc * 3; c < bc * 3 + 3; c++) {
                    unit.push_back(cellIndex(r, c));
                }
            }
            units.push_back(unit);
        }
    }

    // Build peers for each cell
    for (int s = 0; s < 81; s++) {
        vector<int> p;

        for (const auto& unit : units) {
            bool contains = false;

            for (int cell : unit) {
                if (cell == s) {
                    contains = true;
                    break;
                }
            }

            if (contains) {
                for (int cell : unit) {
                    if (cell != s && find(p.begin(), p.end(), cell) == p.end()) {
                        p.push_back(cell);
                    }
                }
            }
        }

        peers[s] = p;
    }
}

void printValues(const vector<string>& values) {
    cout << "+-------+-------+-------+\n";

    for (int r = 0; r < 9; r++) {
        cout << "| ";

        for (int c = 0; c < 9; c++) {
            int idx = cellIndex(r, c);

            if (values[idx].size() == 1)
                cout << values[idx] << " ";
            else
                cout << ". ";

            if ((c + 1) % 3 == 0)
                cout << "| ";
        }

        cout << "\n";

        if ((r + 1) % 3 == 0)
            cout << "+-------+-------+-------+\n";
    }
}

bool readPuzzle(vector<int>& grid, const string& filename) {
    ifstream in(filename);

    if (!in) {
        cerr << "Error: could not open " << filename << endl;
        return false;
    }

    grid.assign(81, 0);

    for (int i = 0; i < 81; i++) {
        if (!(in >> grid[i])) {
            cerr << "Error: invalid puzzle format\n";
            return false;
        }

        if (grid[i] < 0 || grid[i] > 9) {
            cerr << "Error: puzzle values must be between 0 and 9\n";
            return false;
        }
    }

    return true;
}

bool eliminate(vector<string>& values, int s, char d);

bool assignValue(vector<string>& values, int s, char d) {
    string otherValues = values[s];

    for (char other : otherValues) {
        if (other != d) {
            if (!eliminate(values, s, other)) {
                return false;
            }
        }
    }

    return true;
}

bool eliminate(vector<string>& values, int s, char d) {
    size_t pos = values[s].find(d);

    // Already eliminated
    if (pos == string::npos) {
        return true;
    }

    values[s].erase(pos, 1);

    // Contradiction: removed last value
    if (values[s].empty()) {
        return false;
    }

    // If cell is reduced to one value, eliminate that value from peers
    if (values[s].size() == 1) {
        char onlyValue = values[s][0];

        for (int peer : peers[s]) {
            if (!eliminate(values, peer, onlyValue)) {
                return false;
            }
        }
    }

    // Only choice:
    // For every unit containing s, if digit d can only go in one place, assign it there.
    for (const auto& unit : units) {
        bool contains = false;

        for (int cell : unit) {
            if (cell == s) {
                contains = true;
                break;
            }
        }

        if (!contains) {
            continue;
        }

        vector<int> places;

        for (int cell : unit) {
            if (values[cell].find(d) != string::npos) {
                places.push_back(cell);
            }
        }

        if (places.empty()) {
            return false;
        }

        if (places.size() == 1) {
            if (!assignValue(values, places[0], d)) {
                return false;
            }
        }
    }

    return true;
}

bool parseGrid(const vector<int>& grid, vector<string>& values) {
    values.assign(81, DIGITS);

    for (int s = 0; s < 81; s++) {
        if (grid[s] != 0) {
            char d = char('0' + grid[s]);

            if (!assignValue(values, s, d)) {
                return false;
            }
        }
    }

    return true;
}

bool isSolved(const vector<string>& values) {
    for (const string& s : values) {
        if (s.size() != 1) {
            return false;
        }
    }

    return true;
}

int findMRVCell(const vector<string>& values) {
    int bestCell = -1;
    int bestSize = INT_MAX;

    for (int i = 0; i < 81; i++) {
        int size = values[i].size();

        if (size > 1 && size < bestSize) {
            bestSize = size;
            bestCell = i;
        }
    }

    return bestCell;
}

bool search(vector<string>& values) {
    if (isSolved(values)) {
        return true;
    }

    int s = findMRVCell(values);

    if (s == -1) {
        return false;
    }

    string candidates = values[s];

    for (char d : candidates) {
        vector<string> copy = values;

        if (assignValue(copy, s, d)) {
            if (search(copy)) {
                values = copy;
                return true;
            }
        }
    }

    return false;
}

int main() {
    buildUnitsAndPeers();

    vector<int> grid;

    if (!readPuzzle(grid, "puzzle.txt")) {
        return 1;
    }

    vector<string> values;

    if (!parseGrid(grid, values)) {
        cout << "Invalid puzzle.\n";
        return 1;
    }

    cout << "Input puzzle:\n";
    printValues(values);

    double start = omp_get_wtime();

    bool solved = search(values);

    double end = omp_get_wtime();

    if (solved) {
        cout << "\nSolved puzzle:\n";
        printValues(values);
        cout << "\nTime: " << end - start << " seconds\n";
    } else {
        cout << "\nNo solution found.\n";
    }

    return 0;
}