#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>

#include "../debug.h"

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
        //cout << s << endl;
    }

    int n = grid.size();

    int ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k1 = 1; k1 < n; k1++) {
                for (int k2 = 0; k2 < n; k2++) {

                    if (
                        i + k1 < n && j + k2 < n &&
                        i + k1 - k2 >= 0 && j + k1 + k2 < n &&
                        i - k2 >= 0 && j + k1 < n &&

                        grid[i][j] == '#' &&
                        grid[i + k1][j + k2] == '#' &&
                        grid[i + k1 - k2][j + k1 + k2] == '#' &&
                        grid[i - k2][j + k1] == '#'
                    ) {
                        ans++;
                    }
                }
            }
        }
    }
    
    cout << "Solution: " << ans << '\n';

    return 0;
}