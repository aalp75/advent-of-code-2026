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


int main() {
    ifstream file("inputs.txt");

    string line;
    vector<string> inputs;

    vector<vector<string>> grids;
    vector<string> grid;

    while (getline(file, line)) {
        if (line.empty()) {
            grids.push_back(grid);
            grid.clear();
        }
        else {
            grid.push_back(line);
        }
    }

    grids.push_back(grid);

    ll ans = 1;
    int ite = 0;
    for (auto grid : grids) {
        cout << "Process grid #" << ite << '\n';
        ite++;
        ll sum = 0;

        vector<pair<int, int>> start;

        int n = grid.size();
        int m = grid[0].size();

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '@') {
                    start.push_back({i, j});
                }
            }
        }

        vector<vector<bool>> visited(n, vector<bool> (m, false));

        auto dfs = [&](auto&& dfs, int i, int j, int d) -> void {
            if (grid[i][j] == '#') return;
            if (visited[i][j]) return;
            visited[i][j] = true;
            if (grid[i][j] == 'S') {
                sum += d;
                cout << "Arrived in " << d << " steps" << '\n';
                return;
            }
            
            for (int i2 : {i - 1, i + 1}) {
                dfs(dfs, i2, j, d + 1);
            }

            for (int j2 : {j - 1, j + 1}) {
                dfs(dfs, i, j2, d + 1);
            }
        };

        for (auto [i, j] : start) {
            dfs(dfs, i, j, 0);
        }

        ans = ans * sum;
    }


    cout << "Solution: " << ans << '\n';

    return 0;
}