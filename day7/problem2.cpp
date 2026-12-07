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
const double EPS = 1e-9;
const double INF = 1e9;

int gauss(vector<vector<double>> a, vector<double>& ans) {
    int n = (int) a.size();
    int m = (int) a[0].size() - 1;

    vector<int> where (m, -1);
    for (int col=0, row=0; col<m && row<n; ++col) {
        int sel = row;
        for (int i=row; i<n; ++i)
            if (abs (a[i][col]) > abs (a[sel][col]))
                sel = i;
        if (abs (a[sel][col]) < EPS)
            continue;
        for (int i=col; i<=m; ++i)
            swap (a[sel][i], a[row][i]);
        where[col] = row;

        for (int i=0; i<n; ++i)
            if (i != row) {
                double c = a[i][col] / a[row][col];
                for (int j=col; j<=m; ++j)
                    a[i][j] -= a[row][j] * c;
            }
        row++;
    }

    ans.assign (m, 0);
    for (int i=0; i<m; ++i)
        if (where[i] != -1)
            ans[i] = a[where[i]][m] / a[where[i]][i];
    for (int i=0; i<n; ++i) {
        double sum = 0;
        for (int j=0; j<m; ++j)
            sum += ans[j] * a[i][j];
        if (abs (sum - a[i][m]) > EPS)
            return 0;
    }

    for (int i=0; i<m; ++i)
        if (where[i] == -1)
            return INF;
    return 1;
}

bool is_all_upper(const std::string& word)
{
    for(auto& c: word) 
        if(!std::isupper(static_cast<unsigned char>(c))) 
            return false;
    return true;
}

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

    set<string> points;

    for (auto s : inputs) {
        vector<string> v;
        stringstream ss(s);
        string tmp;
        while (getline(ss, tmp, ' ')) {
            v.push_back(tmp);
        }
        for (auto e : v) {
            if (is_all_upper(e)) {
                points.insert(e);
            }
        }
    }

    map<string, int> mapping;

    int ite = 0;
    int n = points.size();
    for (auto e : points) {
        mapping[e] = ite++;
    }

    // create the matrix for the system A 

    // compute the points

    debug(inputs.size(), n, ite);

    vector<vector<double>> Ax(inputs.size(), vector<double> (n + 1));
    vector<vector<double>> Ay(inputs.size(), vector<double> (n + 1));

    int iteLine = 0;

    for (auto s : inputs) {
        vector<string> v;
        stringstream ss(s);
        string tmp;
        while (getline(ss, tmp, ' ')) {
            v.push_back(tmp);
        }
        if (s.find("is at") != string::npos) { // A is at 10606,13707
            double x = readCoords(v[3]).first;
            double y = readCoords(v[3]).second;

            Ax[iteLine][mapping[v[0]]] = 1;
            Ax[iteLine][n] = x;

            Ay[iteLine][mapping[v[0]]] = 1;
            Ay[iteLine][n] = y;

        }

        else if (s.find("from") != string::npos) { // C is -91,+60 from D
            double x = readCoords(v[2]).first;
            double y = readCoords(v[2]).second;

            Ax[iteLine][mapping[v[0]]] = 1;
            Ax[iteLine][mapping[v[4]]] = -1;
            Ax[iteLine][n] = x;

            Ay[iteLine][mapping[v[0]]] = 1;
            Ay[iteLine][mapping[v[4]]] = -1;
            Ay[iteLine][n] = y;

        }
        else if (s.find("between") != string::npos) { // D is between E and B
            Ax[iteLine][mapping[v[0]]] = 2;
            Ax[iteLine][mapping[v[3]]] = -1;
            Ax[iteLine][mapping[v[5]]] = -1;

            Ay[iteLine][mapping[v[0]]] = 2;
            Ay[iteLine][mapping[v[3]]] = -1;
            Ay[iteLine][mapping[v[5]]] = -1;
        }

        iteLine++;
    }

    vector<double> xs(inputs.size());
    vector<double> ys(inputs.size());

    gauss(Ax, xs);
    gauss(Ay, ys);

    cout << "Solution 1: " << xs[mapping["SHOVEL"]] << "," << ys[mapping["SHOVEL"]] << '\n';

    cout << "Solution 2: " << xs[mapping["X"]] << "," << ys[mapping["X"]] << '\n';

    return 0;
}