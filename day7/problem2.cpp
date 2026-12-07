#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>

#include "../debug.h"

using namespace std;

pair<int, int> readCoords(string s) {
    int ite = 0;
    int n = s.size();
    string x; string y;
    while (s[ite] != ',') {
        x += s[ite++];
    }
    ite++;
    while (ite < n) {
        y += s[ite++];
    }
    return {stoi(x), stoi(y)};
}

int main() {
    ifstream file("inputs.txt");

    string line;
    vector<string> inputs;

    while (getline(file, line)) {
        inputs.push_back(line);
    }

    map<string, pair<int, int>> pos;

    for (auto s : inputs) {
        vector<string> v;
        stringstream ss(s);
        string tmp;
        while (getline(ss, tmp, ' ')) {
            v.push_back(tmp);
        }
        if (s.find("is at") != string::npos) { // A is at 10606,13707
            //debug(v[0], v[3]);
            pos[v[0]] = readCoords(v[3]);
        }
    }

    for (int i = 0; i < 1000; i++) {

        for (auto s : inputs) {
            if (s.find("is at") != string::npos) continue;

            vector<string> v;
            stringstream ss(s);
            string tmp;
            while (getline(ss, tmp, ' ')) {
                v.push_back(tmp);
            }

            if (s.find("from") != string::npos) {
                string start = v[4];
                string end = v[0];
                pair<int, int> diff = readCoords(v[2]);

                if (pos.find(start) != pos.end() && pos.find(end) == pos.end()) {
                    // we know start we can deduce end
                    pos[end] = {pos[start].first + diff.first, pos[start].second + diff.second};
                }


                if (pos.find(start) == pos.end() && pos.find(end) != pos.end()) {
                    // we know end we can deduce start
                    pos[start] = {pos[end].first + diff.first, pos[end].second + diff.second};
                }
            }

            // is between
            if (s.find("between") != string::npos) {
                string start = v[0];
                vector<string> others;
                int n = v.size();
                int ite = 3;
                while (ite < n) {
                    others.push_back(v[ite]);
                    ite += 2;
                }

                // if all is known except v[0];
                int cnt = 0;
                for (auto point : others) {
                    if (pos.find(point) != pos.end()) cnt++;
                }

                if (cnt == others.size() && pos.find(v[0]) == pos.end()) {
                    // I can deduce v[0]
                    int x = 0;
                    int y = 0;

                    for (auto point : others) {
                        x += pos[point].first;
                        y += pos[point].second;
                    }

                    x /= others.size();
                    y /= others.size();

                    pos[v[0]] = {x, y};
                }

                if (pos.find(v[0]) != pos.end() && cnt == static_cast<int>(others.size()) - 1) {
                    string missing;
                    for (auto point : others) {
                        if (pos.find(point) == pos.end()) {
                            missing = point;
                        }
                    }

                    debug("I can deduce", missing);

                    pos[missing].first = others.size() * pos[v[0]].first;
                    pos[missing].second = others.size() * pos[v[0]].second;

                    for (auto point : others) {
                        if (point == missing) continue;
                        pos[missing].first -= pos[point].first;
                        pos[missing].second -= pos[point].second;
                    }
                }

            }
        }
    }

    cout << "Solution: " << pos["SHOVEL"].first << "," << pos["SHOVEL"].second << '\n';

    cout << "Solution 2: " << pos["X"].first << "," << pos["X"].second << '\n';

    debug(pos["WR"]);
    debug(pos["KC"]);
    debug(pos["GWV"]);
    debug(pos["TPQQ"]);
    debug(pos["HC]"]);
    debug(pos["PTFFP"]);
    debug(pos["DJ"]);
    debug(pos["FTRJ"]);
    debug(pos["CHBP"]);

    return 0;
}