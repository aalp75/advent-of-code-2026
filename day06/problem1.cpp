#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>

#include "../debug.h"

using namespace std;

int main() {
    ifstream inputFile("inputs.txt");

    if (!inputFile.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    string s;

    int N = 2500;

    vector<string> inputs;

    vector<vector<int>> adj(N);

    while (inputFile >> s) {
        inputs.push_back(s);
        string part;
        int ite = 0;
        while (s[ite] != '-') {
            part += s[ite];
            ite++;
        }
        ite++;

        int n = s.size();

        string part2;

        while (ite < n) {
            while (s[ite] != ',' && ite < n) {
                part2 += s[ite];
                ite++;
            }
            ite++;
            adj[stoi(part)].push_back(stoi(part2));
            adj[stoi(part2)].push_back(stoi(part));
            part2 = "";
        }
    }

    vector<int> corners;
    for (int i = 1; i <= N; i++) {
        if (adj[i].size() == 2) {
            corners.push_back(i);
        }
    }

    debug(corners);

    vector<bool> vis(N, false);
    vector<int> dist(N, 1e9);

    for (auto c : corners) {
        priority_queue<pair<int, int>> pq;
        dist[c] = 0;
        pq.push({0, c});
        while (!pq.empty()) {
            int u = pq.top().second;
            int d = -pq.top().first;
            pq.pop();

            for (auto v : adj[u]) {
                if (1 + d < dist[v]) {
                    dist[v] = 1 + d;
                    pq.push({-1 - d, v});
                }
            }
        }
    }

    int ans = 0;
    int best = 0;

    for (int i = 1; i < N; i++) {
        if (dist[i] == 1e9) continue;
        if (dist[i] > best) {
            best = dist[i];
            ans = i;
        }
    }

    cout << "Solution: " << ans << '\n';

    
    return 0;
}