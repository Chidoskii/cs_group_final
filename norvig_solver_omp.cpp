#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>
#include <omp.h>

using namespace std;

const string DIGITS = "123456789";

vector<vector<int>> units;
vector<vector<int>> peers;

bool globalSolved = false;
vector<string> globalSolution;

int cellIndex(int row, int col) {
    return row * 9 + col;
}

void buildUnitsAndPeers() {
    units.clear();
    peers.assign(81, vector<int>());

    for (int r = 0; r < 9; r++) {
        vector<int> unit;
        for (int c = 0; c < 9; c++) unit.push_back(cellIndex(r, c));
        units.push_back(unit);
    }

    for (int c = 0; c < 9; c++) {
        vector<int> unit;
        for (int r = 0; r < 9; r++) unit.push_back(cellIndex(r, c));
        units.push_back(unit);
    }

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

    for (int s = 0; s < 81; s++) {
        vector<int> p;

        for (const auto& unit : units) {
            if (find(unit.begin(), unit.end(), s) != unit.end()) {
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

    if (pos == string::npos) {
        return true;
    }

    values[s].erase(pos, 1);

    if (values[s].empty()) {
        return false;
    }

    if (values[s].size() == 1) {
        char onlyValue = values[s][0];

        for (int peer : peers[s]) {
            if (!eliminate(values, peer, onlyValue)) {
                return false;
            }
        }
    }

    for (const auto& unit : units) {
        if (find(unit.begin(), unit.end(), s) == unit.end()) {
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
    for (const string& cell : values) {
        if (cell.size() != 1) {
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

bool searchSerial(vector<string>& values) {
    if (globalSolved) {
        return false;
    }

    if (isSolved(values)) {
        return true;
    }

    int s = findMRVCell(values);

    if (s == -1) {
        return false;
    }

    string candidates = values[s];

    for (char d : candidates) {
        if (globalSolved) {
            return false;
        }

        vector<string> copy = values;

        if (assignValue(copy, s, d)) {
            if (searchSerial(copy)) {
                values = copy;
                return true;
            }
        }
    }

    return false;
}

bool searchParallel(vector<string>& values) {
    if (isSolved(values)) {
        globalSolved = true;
        globalSolution = values;
        return true;
    }

    int s = findMRVCell(values);

    if (s == -1) {
        return false;
    }

    string candidates = values[s];

    #pragma omp parallel
    {
        #pragma omp single
        {
            for (char d : candidates) {
                vector<string> copy = values;

                if (assignValue(copy, s, d)) {
                    #pragma omp task firstprivate(copy)
                    {
                        if (!globalSolved) {
                            vector<string> localValues = copy;

                            if (searchSerial(localValues)) {
                                #pragma omp critical
                                {
                                    if (!globalSolved) {
                                        globalSolved = true;
                                        globalSolution = localValues;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (globalSolved) {
        values = globalSolution;
        return true;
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

    bool solved = searchParallel(values);

    double end = omp_get_wtime();

    if (solved) {
        cout << "\nSolved puzzle:\n";
        printValues(values);

        cout << "\nTime: " << end - start << " seconds\n";
        cout << "Threads: " << omp_get_max_threads() << endl;
    } else {
        cout << "\nNo solution found.\n";
    }

    return 0;
}