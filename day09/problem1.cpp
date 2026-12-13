#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>
#include <sstream>

#include "../debug.h"

using namespace std;

using ll = long long;

void show(vector<string>& grid) {
    for (auto line : grid) {
        cout << line << '\n';
    }
    cout << '\n';
}

bool upBlock(vector<string>& grid, int i, int j) {
    i--;
    char c = grid[i][j];
    if (c == '#' || c == 'J' || c == 'L' || c == '-') return true;
    return false;
}

bool leftBlock(vector<string>& grid, int i, int j) {
    j--;
    char c = grid[i][j];
    if (c == '#' || c == 'J' || c == '7' || c == '|') return true;
    return false;
}

bool rightBlock(vector<string>& grid, int i, int j) {
    j++;
    char c = grid[i][j];
    if (c == '#' || c == 'F' || c == 'L' || c == '|') return true;
    return false;
}

bool downBlock(vector<string>& grid, int i, int j) {
    i++;
    char c = grid[i][j];
    if (c == '#' || c == 'F' || c == '7' || c == '-') return true;
    return false;
}

bool upTrace(vector<string>& grid, int i, int j) {
    i--;
    char c = grid[i][j];
    if (c == '|' || c == 'F' || c == '7') return true;
    return false;
}

bool leftTrace(vector<string>& grid, int i, int j) {
    j--;
    char c = grid[i][j];
    if (c == '-' || c == 'F' || c == 'L') return true;
    return false;
}

bool rightTrace(vector<string>& grid, int i, int j) {
    j++;
    char c = grid[i][j];
    if (c == '-' || c == '7' || c == 'J') return true;
    return false;
}


bool downTrace(vector<string>& grid, int i, int j) {
    i++;
    char c = grid[i][j];
    if (c == '|' || c == 'L' || c == 'J') return true;
    return false;
}

bool verticalLine(vector<string>& grid, int i, int j) {
    if (upTrace(grid, i, j) && downTrace(grid, i, j)) return true;
    if (leftBlock(grid, i, j) && rightBlock(grid, i, j)) return true;
    return false;
}

bool horizontalLine(vector<string>& grid, int i, int j) {
    if (leftTrace(grid, i, j) && rightTrace(grid, i, j)) return true;
    if (upBlock(grid, i, j) && downBlock(grid, i, j)) return true;
    return false;    
}

bool F(vector<string>& grid, int i, int j) {
    if (leftBlock(grid, i, j) && upBlock(grid, i, j)) return true;
    if (rightTrace(grid, i, j) && downTrace(grid, i, j)) return true;
    return false;
}

bool seven(vector<string> grid, int i, int j) {
    if (upBlock(grid, i, j) && rightBlock(grid, i, j)) return true;
    if (leftTrace(grid, i, j) && downTrace(grid, i, j)) return true;
    return false;
}

bool L(vector<string> grid, int i, int j) {
    if (leftBlock(grid, i, j) && downBlock(grid, i, j)) return true;
    if (upTrace(grid, i, j) && rightTrace(grid, i, j)) return true;
    return false;

}

bool J(vector<string> grid, int i, int j) {
    if (rightBlock(grid, i, j) && downBlock(grid, i, j)) return true;
    if (leftTrace(grid, i, j) && upTrace(grid, i, j)) return true;
    return false;
}

int main() {
    ifstream file("inputs.txt");

    string line;
    vector<string> inputs;

    vector<string> grid;
    grid.push_back("#");

    while (getline(file, line)) {
        string row = "#" + line + "#";
        grid.push_back(row);
    }

    int n = grid.size();
    int m = grid[1].size();

    string full;
    for (int i = 0; i < m; i++) {
        full += "#";
    }
    grid[0] = full;
    grid.push_back(full);
    n++;

    //show(grid);

    debug(n, m);

    vector<pair<char, pair<int, int>>> adds;

    for (int turn = 0; turn < 100; turn++) {

        for (int i = 1; i < n; i++) {
            for (int j = 1; j < m; j++) {
                if (grid[i][j] != '.') continue;

                // can it be a F?
                if (F(grid, i, j)) {
                    grid[i][j] = 'F';
                }
                
                // can it be a 7?
                if (seven(grid, i, j)) {
                    grid[i][j] = '7';
                }

                // can it be a L?
                if (L(grid, i, j)) {
                    grid[i][j] = 'L';
                }

                // can it be a J?
                if (J(grid, i, j)) {
                    grid[i][j] = 'J';
                }

                if (grid[i][j] != '.') continue;
                
                if (horizontalLine(grid, i, j)) {
                    grid[i][j] = '-';
                }
                if (verticalLine(grid, i, j)) {
                    grid[i][j] = '|';
                }
            }
        }
    }

    //show(grid);

    ll ans = 0;

    map<char, int> cost;
    cost['|'] = 2;
    cost['-'] = 3;
    cost['F'] = 5;
    cost['7'] = 7;
    cost['L'] = 11;
    cost['J'] = 13;
    cost['.'] = 0;
    cost['#'] = 0;

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {

            ans += cost[grid[i][j]] * (1 + (i - 1) + 1000 * (j - 1));
        }
    }

    show(grid);

    cout << "Solution: " << ans << '\n';


    return 0;
}