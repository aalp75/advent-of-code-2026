#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>
#include <sstream>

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

    map<string, vector<string>> adj;
    map<string, vector<string>> parents;

    map<string, pair<string, pair<int, int>>> distanceFrom;

    set<string> points;

    for (auto s : inputs) {
        vector<string> v;
        stringstream ss(s);
        string tmp;
        while (getline(ss, tmp, ' ')) {
            v.push_back(tmp);
        }
        points.insert(v[0]);
        if (s.find("between") != string::npos) { // D is between E and B
            debug(v[0], v[3], v[5]);
            int n = v.size();
            int ite = 3;
            while (ite < n) {
                adj[v[ite]].push_back(v[0]);
                parents[v[0]].push_back(v[ite]);
                points.insert(v[ite]);
                ite += 2;
            }

        }
        else if (s.find("is at") != string::npos) { // A is at 10606,13707
            debug(v[0], v[3]);
            pos[v[0]] = readCoords(v[3]);
        }
        else { // B is +17,-161 from A
            adj[v[4]].push_back(v[0]);
            parents[v[0]].push_back(v[4]);
            distanceFrom[v[0]] = {v[4], readCoords(v[2])};
        }
    }

    vector<string> topologicalOrder;

    map<string, int> vis;

    debug(points);

    debug(adj["A"]);

    auto dfs = [&](auto&& dfs, string u) -> void {
        if (vis[u] != 0) return;
        vis[u] = 1;
        for (auto v : adj[u]) {
            dfs(dfs, v);
        }
        vis[u] = 2;
        topologicalOrder.push_back(u);
        debug("add", u);
    };


    for (auto point : points) {
        if (vis[point] == 2) continue;
        dfs(dfs, point);
    }

    reverse(topologicalOrder.begin(), topologicalOrder.end());

    debug(topologicalOrder);

    debug(pos);

    for (auto point : topologicalOrder) {
        debug("process", point);
        if (pos.find(point) != pos.end()) {
            debug("we already know:", pos[point]);
            continue;
        }

        debug("we need to compute");

        int x = 0;
        int y = 0;
        int cnt = 0;

        for (auto par : parents[point]) {
            x += pos[par].first;
            y += pos[par].second;
            cnt++;
        }

        if (distanceFrom.find(point) != distanceFrom.end()) {
            string par = distanceFrom[point].first;
            x = pos[par].first +  distanceFrom[point].second.first;
            y = pos[par].second + distanceFrom[point].second.second;
        }
        else if (cnt != 0) {
            x /= cnt;
            y /= cnt;
        }

        pos[point] = {x, y};
        debug("we got", pos[point]);
    }

    cout << "Solution: " << pos["SHOVEL"].first << "," << pos["SHOVEL"].second << '\n';

    return 0;
}