#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>
#include <sstream>

#include "../debug.h"

using namespace std;

int main() {
    ifstream file("inputs.txt");

    string line;
    vector<string> inputs;

    vector<string> v;

    while (getline(file, line)) {
        inputs.push_back(line);
        stringstream ss(line);
        string tmp;
        while (getline(ss, tmp, ' ')) {
            v.push_back(tmp);
        }
    }

    string pw = v[1];
    int start = stoi(v[4]);
    int length = stoi(v[7]);

    debug(pw, start, length);

    int ite = 1;

    while (pw.size() < start + length) {

        string add;
        for (int i = ite - 1; i < ite - 1 + ite; i++) {
            add += pw[i];
        }

        reverse(add.begin(), add.end());
        pw += add;

        ite++;
    }

    string ans = pw.substr(start - 1, length);

    cout << "Solution: " << ans << '\n';

    return 0;
}