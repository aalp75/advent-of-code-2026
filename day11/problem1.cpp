#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>
#include <sstream>
#include <queue>

#include "../debug.h"

using namespace std;

using ll = long long;

void solve() {
    ifstream file("inputs.txt");

    string line;
    vector<string> inputs;
    vector<vector<string>> instructions;

    while (getline(file, line)) {
        inputs.push_back(line);
        stringstream ss(line);
        string tmp;
        vector<string> v;
        while (getline(ss, tmp, ' ')) {
            v.push_back(tmp);
        }
        instructions.push_back(v);
    }

    ll acc = 2026;
    for (auto instr : instructions) {
        if (instr.size() == 9) {
            string comp = instr[7];
            ll val = stol(instr[8]);
            if (comp == "<" && !(acc < val)) continue;
            if (comp == ">" && !(acc > val)) continue;
        }

        string ope = instr[3];
        if (ope == "+") {
            ll val = stol(instr[4]);
            acc = acc + val;
        }
        else {
            ll val = stol(instr[2]);
            acc = val - acc;
        }

    }
    cout << "Solution: " << acc << '\n';
}

int main() {
    auto startTime = std::chrono::system_clock::now();
    solve();
    auto endTime = std::chrono::system_clock::now();
    double totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count() / 1000.0;
    cout << setprecision(2) << fixed << "Solved in " << totalTime << " seconds" << endl;
    return 0;
}