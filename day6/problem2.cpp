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

    vector<string> inputs;
    string s;

    while (inputFile >> s) {
        inputs.push_back(s);
    }

    int N = 2500;
    vector<vector<int>> adj(N + 1);

    for (auto s : inputs) {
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

    vector<bool> vis(N + 1, false);
    vector<int> dist(N + 1, 1e9);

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
    
    pair<int, int> target1 = {47, 30};
    pair<int, int> target2 = {29, 59};
    pair<int, int> target3 = {56, 35};

    for (auto corner : corners) {

        vector<int> distanceFrom(N + 1, 1e9);

        priority_queue<pair<int, int>> pq;
        distanceFrom[corner] = 0;
        pq.push({0, corner});
        while (!pq.empty()) {
            int u = pq.top().second;
            int d = -pq.top().first;

            pq.pop();

            for (auto v : adj[u]) {
                if (d + 1 < distanceFrom[v]) {
                    distanceFrom[v] = d + 1;
                    pq.push({-d - 1, v});
                }
            }
        }

        // recreate the diagonal of the grid and then the grid

        vector<vector<int>> classDist(N);
        for (int i = 1; i <= N; i++) {
            if (distanceFrom[i] == 1e9) continue;
            classDist[distanceFrom[i]].push_back(i);
        }

        //debug(classDist);

        // test the 2 configurations:

        vector<pair<int, int>> starts = {{0, 1}, {1, 0}};

        for (auto start : starts) {

            vector<pair<int, int>> coords(N + 1);

            coords[corner] = {0, 0};

            coords[classDist[1][start.first]] = {0, 1};
            coords[classDist[1][start.second]] = {1, 0};

            set<int> pred = {classDist[1][0], classDist[1][1]};

            for (int i = 2; i < 10 * N; i++) {
                set<int> cur;
                if (classDist[i].size() == 0) break;
                for (auto e : classDist[i]) {
                    int x = 0;
                    int y = 0;
                    int cnt = 0;
                    cur.insert(e);
                    for (auto v : adj[e]) {
                        if (pred.find(v) != pred.end()) {
                            cnt++;
                            x = max(x, coords[v].first);
                            y = max(y, coords[v].second);
                        }
                    }
                    if (cnt == 2) {
                        coords[e] = {x, y};
                    }
                    else if (cnt == 1) {
                        if (x == 0) {
                            coords[e] = {x, y + 1};
                        }
                        else {
                            coords[e] = {x + 1, y};
                        }
                    }
                }
                swap(cur, pred);
            }

            //debug(coords);

            // compute shift
            int shiftx = target1.first - coords[1].first;
            int shifty = target1.second - coords[1].second;

            for (int i = 1; i <= N; i++) {
                coords[i].first += shiftx;
                coords[i].second += shifty;
            }

            if (coords[2] == target2 && coords[3] == target3) {
                cout << "Solution: " << coords[2026].first << "," << coords[2026].second << "\n";
            }
        }
    }

    return 0;
}