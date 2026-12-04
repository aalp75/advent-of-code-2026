#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>

#include "../debug.h"

using namespace std;

int cost(string& s) {
    int n = s.size();
    int res = n;

    for (int i = 1; i < n; i++) {
        // is i possible
        bool good = true;

        for (int j = 0; j < i; j++) { // start point
            char ref = s[j];
            int ite = j;
            while (ite < n) {
                if (s[ite] == '?') {
                    // OK
                }
                else if (ref == '?') {
                    ref = s[ite];
                }
                else {
                    if (s[ite] != ref) {
                        good = false;
                    }
                }
                ite += i;
            }
        }

        if (good) {
            return i;
        }
    }


    return res;
}

int main() {
    ifstream inputFile("inputs.txt");

    if (!inputFile.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    vector<string> codes;

    string s;

    while (inputFile >> s) {
        codes.push_back(s);
    }

    string big;
    for (auto s : codes) {
        big += s;
    }

    long long ans = cost(big);

    cout << "Solution: " << ans << endl;

    return 0;
}