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

ll INF32 = 1e9;
ll INF64 = 1e18;

enum direction{
    LEFT,
    UP,
    RIGHT,
    DOWN
};

void show(vector<string>& grid) {
    for (auto line : grid) {
        cout << line << '\n';
    }
    cout << '\n';
}

int directionEntering(int direction) {
    if (direction == RIGHT) return LEFT;
    if (direction == LEFT) return RIGHT;
    if (direction == UP) return DOWN;
    if (direction == DOWN) return UP;
    return 0;
}

pair<int, int> getNxtCell(int x, int y, int direction) {
    if (direction == LEFT) return {x, y - 1};
    if (direction == RIGHT) return {x, y + 1};
    if (direction == UP) return {x - 1, y};
    if (direction == DOWN) return {x + 1, y};
    return {0, 0};
}

vector<pair<int, int>> initStartPos(int N) {
    vector<pair<int, int>> STARTPOS = {
        {N / 2, 0}, // LEFT
        {0, N / 2}, // UP
        {N / 2, N - 1}, // RIGHT
        {N - 1, N / 2}  // DOWN
    };
    return STARTPOS;
}

int D = 8; // total number of type 1 expansion

void solve() {
    ifstream file("inputs.txt");

    string line;
    vector<string> inputs;

    vector<string> grid;
    vector<vector<string>> roomsScheme;
    vector<vector<string>> roomsMap;

    map<char, int> mapping;
    vector<char> names;

    int n = 0;

    // read inputs
    while (getline(file, line)) {
        if (line.find("Room") != string::npos) {
            names.push_back(line[6]);
            mapping[line[6]] = n++;
        }
        else if (line.empty()) {
            if (!grid.empty()) {
                if (grid[0][0] == '#' || grid[0][0] == '.') {
                    roomsMap.push_back(grid);
                }
                else {
                    roomsScheme.push_back(grid);
                }
                grid.clear();
            }
        }
        else {
            grid.push_back(line);
        }
    }
    roomsMap.push_back(grid);

    int N = roomsMap[0].size();
    vector<pair<int, int>> STARTPOS = initStartPos(N);

    vector cost(D + 2, vector (n, vector(4, vector<ll> (4, INF64))));

    auto isValid = [&](int x, int y) -> bool {
        if (x < 0 || x >= N || y < 0 || y >= N) return false;
        return true;
    };

    // compute cost[0]
    for (int room = 0; room < n; room++) { // loop on room
        for (int start = 0; start < 4; start++) {
            // run bfs from STARTPOS[start]
            queue<pair<int, int>> q;
            auto cur = STARTPOS[start];
            q.push({cur});

            vector<vector<ll>> dist(N, vector<ll>(N, INF64));
            dist[cur.first][cur.second] = 0;

            while (!q.empty()) {
                auto[x, y] = q.front();
                q.pop();
                ll d = dist[x][y];
                for (int x2 : {x - 1, x + 1}) {
                    if (isValid(x2, y) && roomsMap[room][x2][y] != '#' && 1 + d < dist[x2][y]) {
                        dist[x2][y] = 1 + d;
                        q.push({x2, y});
                    }
                }
                for (int y2 : {y - 1, y + 1}) {
                    if (isValid(x, y2) && roomsMap[room][x][y2] != '#' && 1 + d < dist[x][y2]) {
                        dist[x][y2] = 1 + d;
                        q.push({x, y2});
                    }
                }
            }

            for (auto end = 0; end < 4; end++) {
                cost[0][room][start][end] = dist[STARTPOS[end].first][STARTPOS[end].second];
            }
        }
    }

    for (int depth = 1; depth <= D + 1; depth++) {
        for (int room = 0; room < n; room++) { // loop on room
            for (int start = 0; start < 4; start++) {
                // run Dijkstra
                priority_queue<vector<ll>> q;
                // q.front() = {dist, x, y, position enter}
                auto cur = STARTPOS[start];
                q.push({0, cur.first, cur.second, start});

                vector<vector<vector<ll>>> dist(N, vector<vector<ll>> (N, vector<ll> (4, INF64)));
                // dist[x][y][PRED]
                dist[cur.first][cur.second][start] = 0;

                while (!q.empty()) {
                    ll d = -q.top()[0];
                    ll x = q.top()[1]; 
                    ll y = q.top()[2];
                    ll pred = q.top()[3];

                    q.pop();

                    char c = roomsScheme[room][x][y];
                    int recRoom = mapping[c];

                    ll direction, xNxt, yNxt, nxtDirection, cellCost;

                    for (auto direction : {DOWN, UP, LEFT, RIGHT}) {
                        cellCost = cost[depth - 1][recRoom][pred][direction];
                        auto [xNxt, yNxt] = getNxtCell(x, y, direction);
                        nxtDirection = directionEntering(direction);
                         if (isValid(xNxt, yNxt) && cellCost < INF64 && 1 + d + cellCost < dist[xNxt][yNxt][nxtDirection]) {
                            dist[xNxt][yNxt][nxtDirection] = 1 + d + cost[depth - 1][recRoom][pred][direction];
                            q.push({-dist[xNxt][yNxt][nxtDirection], xNxt, yNxt, nxtDirection});
                        }
                    }
                }

                for (auto end = 0; end < 4; end++) {
                    for (int pos = 0; pos < 4; pos++) {
                        // add the final room
                        char c = roomsScheme[room][STARTPOS[end].first][STARTPOS[end].second];
                        int recRoom = mapping[c];
                        if (pos == end) continue;
                        ll cand = dist[STARTPOS[end].first][STARTPOS[end].second][pos] + cost[depth - 1][recRoom][pos][end];
                        cost[depth][room][start][end] = min(cost[depth][room][start][end], cand);
                    }
                }
            }
        }
    }

    cout << "Solution: " << cost[D + 1][mapping['T']][LEFT][RIGHT] << '\n';
}

int main() {
    auto startTime = std::chrono::system_clock::now();
    solve();
    auto endTime = std::chrono::system_clock::now();
    double totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count() / 1000.0;
    cout << setprecision(2) << fixed << "Solved in " << totalTime << " seconds" << endl;
    return 0;
}