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

struct State {
    vector<pair<int, int>> pos;
    int f, g;

    State(int f_, int g_, vector<pair<int, int>> pos_) : f(f_), g(g_), pos(pos_) {}

    bool operator>(const State& other) const {
        return f > other.f;
    }
};

void show(vector<string>& grid) {
    for (auto line : grid) {
        cout << line << '\n';
    }
    cout << '\n';
}

vector<vector<int>> computeDist(vector<string>& grid) {
    int n = grid.size();
    int m = grid[0].size();

    vector<pair<int, int>> start;
    for (int i = 0; i < n ;i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'S') {
                start.push_back({i, j});
            }
        }
    }

    // run bfs from each start
    queue<pair<int, pair<int, int>>> q;
    vector<vector<int>> dist(n, vector<int> (m, 1e9));

    for (auto [i, j] : start) {
        q.push({0, {i, j}});
        dist[i][j] = 0;
    }

    while (!q.empty()) {
        int d = q.front().first;
        auto [i, j] = q.front().second;

        q.pop();

        for (int i2 : {i - 1, i + 1}) {
            if (grid[i2][j] != '#' && d + 1 < dist[i2][j]) {
                dist[i2][j] = d + 1;
                q.push({d + 1, {i2, j}});
            }
        }

        for (int j2 : {j - 1, j + 1}) {
            if (grid[i][j2] != '#' && d + 1 < dist[i][j2]) {
                dist[i][j2] = d + 1;
                q.push({d + 1, {i, j2}});
            }
        }
    }

    return dist;
}

int heuristic(int curDist, vector<pair<int, int>>& pos, vector<vector<int>>& dist) {
    int res = 0;
    for (auto [i, j] : pos) {
        res += dist[i][j];
    }
    return res / pos.size() + curDist;
}

void solve() {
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

    for (auto grid : grids) {

        //cout << "PROCESS" << endl;
        //show(grid);

        vector<pair<int, int>> start;
        vector<pair<int, int>> end;

        int n = grid.size();
        int m = grid[0].size();

        debug(n, m);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '@') {
                    start.push_back({i, j});
                }
                if (grid[i][j] == 'S') {
                    end.push_back({i, j});
                }
            }
        }

        auto distHeuristic = computeDist(grid);

        priority_queue<State, vector<State>, greater<State>> pq;
        pq.push(State(heuristic(0, start, distHeuristic), 0, start));

        map<vector<pair<int, int>>, int> dist;
        dist[start] = 0;

        while (!pq.empty()) {
            vector<pair<int, int>> pos = pq.top().pos;
            int f = pq.top().f;
            int g = pq.top().g;
            int d = dist[pos];

            pq.pop();

            if (g > d) continue;

            if (pos == end) {
                cout << "Arrived in " << d << " steps" << endl;
                ans *= d;
                break;
            }

            vector<pair<int, int>> nxtpos;

            // GO LEFT
            nxtpos.clear();
            for (auto [i, j] : pos) {
                if (grid[i][j - 1] == '#') {
                    nxtpos.push_back({i, j});
                }
                else {
                    nxtpos.push_back({i, j - 1});
                }
            }
            if (dist.find(nxtpos) == dist.end() || d + 1 < dist[nxtpos]) {
                dist[nxtpos] = d + 1;
                pq.push(State(heuristic(d + 1, nxtpos, distHeuristic), d + 1, nxtpos));
            }

            // GO UP
            nxtpos.clear();
            for (auto [i, j] : pos) {
                if (grid[i - 1][j] == '#') {
                    nxtpos.push_back({i, j});
                }
                else {
                    nxtpos.push_back({i - 1, j});
                }
            }
            if (dist.find(nxtpos) == dist.end() || d + 1 < dist[nxtpos]) {
                dist[nxtpos] = d + 1;
                pq.push(State(heuristic(d + 1, nxtpos, distHeuristic), d + 1, nxtpos));
            }

            // GO RIGHT
            nxtpos.clear();
            for (auto [i, j] : pos) {
                if (grid[i][j + 1] == '#') {
                    nxtpos.push_back({i, j});
                }
                else {
                    nxtpos.push_back({i, j + 1});
                }
            }
            if (dist.find(nxtpos) == dist.end() || d + 1 < dist[nxtpos]) {
                dist[nxtpos] = d + 1;
                pq.push(State(heuristic(d + 1, nxtpos, distHeuristic), d + 1, nxtpos));
            }


            // GO DOWN
            nxtpos.clear();
            for (auto [i, j] : pos) {
                if (grid[i + 1][j] == '#') {
                    nxtpos.push_back({i, j});
                }
                else {
                    nxtpos.push_back({i + 1, j});
                }
            }
            if (dist.find(nxtpos) == dist.end() || d + 1 < dist[nxtpos]) {
                dist[nxtpos] = d + 1;
                pq.push(State(heuristic(d + 1, nxtpos, distHeuristic), d + 1, nxtpos));
            }
        }
    }

    cout << "Solution: " << ans << '\n';
}

int main() {
    auto startTime = std::chrono::system_clock::now();
    solve();
    auto endTime = std::chrono::system_clock::now();
    double totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count() / 1000.0;
    cout << setprecision(2) << fixed << "Solved in " << totalTime << " seconds" << endl;
    return 0;
}