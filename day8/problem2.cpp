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
    ll start = stoi(v[4]) + 100000000000000;
    ll length = stoi(v[7]);

    debug(pw, start, length);

    auto rec = [&](auto&& rec, ll pos) -> int {
        if (pos <= pw.size()) {
            return pos;
        }

        ll cur = pw.size();

        for (ll i = 1; i <= 1e8; i++) {
            ll nxt = cur + i;
            if (nxt >= pos) {
                // it means that pos is between cur and nxt
                return rec(rec, i + i - (pos - cur));
            }
            cur = nxt;
        }

        return 0;
    };

    string ans;
    for (ll i = 0; i < length; i++) {
        ll idx = rec(rec, start + i);
        ans += pw[idx - 1];
    }

    cout << "Solution: " << ans << '\n';

    return 0;
}