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

bool seven(vector<string>& grid, int i, int j) {
    if (upBlock(grid, i, j) && rightBlock(grid, i, j)) return true;
    if (leftTrace(grid, i, j) && downTrace(grid, i, j)) return true;
    return false;
}

bool L(vector<string>& grid, int i, int j) {
    if (leftBlock(grid, i, j) && downBlock(grid, i, j)) return true;
    if (upTrace(grid, i, j) && rightTrace(grid, i, j)) return true;
    return false;

}

bool J(vector<string>& grid, int i, int j) {
    if (rightBlock(grid, i, j) && downBlock(grid, i, j)) return true;
    if (leftTrace(grid, i, j) && upTrace(grid, i, j)) return true;
    return false;
}

pair<int, int> computeNext(char c, int i, int j, int predi, int predj) {
    
    if (c == '-') { // (i, j - 1) <-> (i, j + 1)
        if (predi == i && predj == j - 1) {
            return {i, j + 1};
        }
        if (predi == i && predj == j + 1) {
            return {i, j - 1};
        }
    }

    if (c == '|') { // (i - 1, j) <-> (i + 1, j)
        if (predi == i - 1 && predj == j) {
            return {i + 1, j};
        }
        if (predi == i + 1 && predj == j) {
            return {i - 1, j};
        }
    }

    if (c == 'F') { // (i + 1, j) <-> (i, j + 1)
        if (predi == i && predj == j + 1) {
            return {i + 1, j};
        }
        if (predi == i + 1 && predj == j) {
            return {i, j + 1};
        }
    }

    if (c == 'J') { // (i - 1, j) <-> (i, j - 1)
        if (predi == i - 1 && predj == j) {
            return {i, j - 1};
        }
        if (predi == i && predj == j - 1) {
            return {i - 1, j};
        }
    }

    if (c == '7') { // (i, j - 1) <-> (i + 1, j)
        if (predi == i && predj == j - 1) {
            return {i + 1, j};
        }
        if (predi == i + 1 && predj == j) {
            return {i, j - 1};
        }
    }

    if (c == 'L') { // (i - 1, j) <-> (i, j + 1)
        if (predi == i - 1 && predj == j) {
            return {i, j + 1};
        }
        if (predi == i && predj == j + 1) {
            return {i - 1, j};
        }
    }
    return {0, 0};
}

long long computeCost(vector<string>& grid) {
    ll res = 0;

    map<char, int> cost;
    cost['|'] = 2;
    cost['-'] = 3;
    cost['F'] = 5;
    cost['7'] = 7;
    cost['L'] = 11;
    cost['J'] = 13;

    int n = grid.size();
    int m = grid[0].size();

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            res += cost[grid[i][j]] * (1 + (i - 1) + 1000 * (j - 1));
        }
    }
    return res;
}

vector<string> fillGrid(vector<string> grid) {
    int n = grid.size();
    int m = grid[0].size();
    while (true) {
        bool change = false;

        for (int i = 1; i < n; i++) {
            for (int j = 1; j < m; j++) {
                if (grid[i][j] != '.') continue;

                // can it be a F?
                if (F(grid, i, j)) {
                    grid[i][j] = 'F';
                    change = true;
                }
                
                // can it be a 7?
                else if (seven(grid, i, j)) {
                    grid[i][j] = '7';
                    change = true;
                }

                // can it be a L?
                else if (L(grid, i, j)) {
                    grid[i][j] = 'L';
                    change = true;
                }

                // can it be a J?
                else if (J(grid, i, j)) {
                    grid[i][j] = 'J';
                    change = true;
                }

                if (grid[i][j] != '.') continue;
                
                if (horizontalLine(grid, i, j)) {
                    grid[i][j] = '-';
                    change = true;
                }
                else if (verticalLine(grid, i, j)) {
                    grid[i][j] = '|';
                    change = true;
                }
            }
        }
        if (!change) break;
    }
    return grid;
}

bool checkCells(vector<string>& grid, int i, int j) {

    if (grid[i][j] == '-') {
        if (rightBlock(grid, i, j) || leftBlock(grid, i, j)) return false;
        if (upTrace(grid, i, j) || downTrace(grid, i, j)) return false;
    }

    if (grid[i][j] == '|') {
        if (rightTrace(grid, i, j) || leftTrace(grid, i, j)) return false;
        if (upBlock(grid, i, j) || downBlock(grid, i, j)) return false;
    }

    if (grid[i][j] == 'F') {
        if (rightBlock(grid, i, j) || downBlock(grid, i, j)) return false;
        if (upTrace(grid, i, j) || leftTrace(grid, i, j)) return false;
    }

    if (grid[i][j] == 'L') {
        if (upBlock(grid, i, j) || rightBlock(grid, i, j)) return false;
        if (leftTrace(grid, i, j) || downTrace(grid, i, j)) return false;
    }

    if (grid[i][j] == 'J') {
        if (upBlock(grid, i, j) || leftBlock(grid, i, j)) return false;
        if (rightTrace(grid, i, j) || downTrace(grid, i, j)) return false;
    }

    if (grid[i][j] == '7') {
        if (downBlock(grid, i, j) || leftBlock(grid, i, j)) return false;
        if (upTrace(grid, i, j) || rightTrace(grid, i, j)) return false;
    }

    return true;
}

inline pair<int, int> goLeft(int i, int j) {
    return {i, j - 1};
}

inline pair<int, int> goRight(int i, int j) {
    return {i, j + 1};
}

inline pair<int, int> goUp(int i, int j) {
    return {i - 1, j};
}

inline pair<int, int> goDown(int i, int j) {
    return {i + 1, j};
}

vector<pair<int, int>> computeNextMove(char c, int i, int j) {
    vector<pair<int, int>> res;
    if (c == '-') {
        res.push_back(goRight(i, j));
        res.push_back(goLeft(i, j));
    }
    if (c == '|') {
        res.push_back(goUp(i, j));
        res.push_back(goDown(i, j));
    }
    if (c == 'F') {
        res.push_back(goRight(i, j));
        res.push_back(goDown(i, j));
    }
    if (c == 'L') {
        res.push_back(goRight(i, j));
        res.push_back(goUp(i, j));
    }
    if (c == 'J') {
        res.push_back(goUp(i, j));
        res.push_back(goLeft(i, j));
    }
    if (c == '7') {
        res.push_back(goLeft(i, j));
        res.push_back(goDown(i, j));
    }
    return res;
}


bool isValid(vector<string>& grid) {
    int n = grid.size();
    int m = grid[0].size();

    // a grid is valid if 
    //  1 - if a state is a letter it needs to be connected correctly
    //  2 - there is at most 1 loop

    // part 1

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            if (grid[i][j] == '.' || grid[i][j] == '#') continue;
            if (!checkCells(grid, i, j)) return false;
        }
    }

    // part 2

    int cntLoop = 0;
    bool loop;

    vector<vector<int>> vis(n, vector<int> (m ,1e9));

    int cur = 0;

    auto dfs = [&](auto&& dfs, int i, int j, int pari, int parj) -> void {
        if (vis[i][j] == cur) {
            loop = true;
            return;
        }
        if (vis[i][j] < cur) {
            return;
        }
        vis[i][j] = cur;
        vector<pair<int, int>> nxts = computeNextMove(grid[i][j], i, j);
        for (auto [nxti, nxtj] : nxts) {
            if (nxti == pari && nxtj == parj) continue;
            if (grid[nxti][nxtj] == '.' || grid[nxti][nxtj] == '#') continue;
            dfs(dfs, nxti, nxtj, i, j);
        }
    };

    
    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            if (grid[i][j] == '.' || grid[i][j] == '#') continue;
            if (vis[i][j] < 1e9) continue;
            cur++;
            dfs(dfs, i, j, -1, -1);
            if (loop) cntLoop += 1;
        }
    }

    return cntLoop <= 1;
}

void solve() {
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

    grid = fillGrid(grid);

    ll ans = computeCost(grid);

    cout << "Solution part 1: " << ans << '\n';

    vector<vector<bool>> visited(n, vector<bool> (m, false));

    int ite = 0;
    while (true) {
        // check whether I can decide any case?

        bool change = false;

        for (int i = 1; i < n - 1; i++) {
            for (int j = 1; j < m - 1; j++) {
                if (grid[i][j] != '.') continue;

                string pos;
                for (auto choice : {'F', 'J', '7', 'L', '-', '|'}) {
                    auto oldGrid(grid);
                    grid[i][j] = choice;
                    grid = fillGrid(grid);

                    if (isValid(grid)) {
                        pos += choice;
                    }
                    grid[i][j] = '.';
                    swap(grid, oldGrid);
                }

                if (pos.size() == 1) {
                    grid[i][j] = pos[0];
                    change = true;
                    grid = fillGrid(grid);
                }
            }
        }
        
        ite += 1;
        if (!change) break;
    }

    show(grid);

    ll ans2 = computeCost(grid);

    cout << "Solution part 2: " << ans2 << " (" << ite << " iterations in total)\n";
}

int main() {
    auto startTime = std::chrono::system_clock::now();
    solve();
    auto endTime = std::chrono::system_clock::now();
    double totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count() / 1000.0;
    cout << setprecision(2) << fixed << "Solved in " << totalTime << " seconds" << endl;
    return 0;
}