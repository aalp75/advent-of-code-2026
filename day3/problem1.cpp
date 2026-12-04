#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

int main() {
    ifstream inputFile("inputs.txt");

    if (!inputFile.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    vector<string> grid;

    string s;

    while (inputFile >> s) {
        grid.push_back(s);
    }

    for (auto s : grid) {
        cout << s << endl;
    }

    int n = grid.size();

    int ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 1; k < n; k++) {
                if (i + k >= n || j + k >= n) continue;
                if (grid[i][j] == '#' && grid[i + k][j] == '#' && grid[i][j + k] == '#' && grid[i + k][j + k] == '#') {
                    ans++;
                }
            }
        }
    }
    
    cout << "Solution: " << ans << '\n';

    return 0;
}