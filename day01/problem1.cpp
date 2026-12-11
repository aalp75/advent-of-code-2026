#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

int main() {
    ifstream inputFile("inputs.txt");

    if (!inputFile.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    map<int, int> cnt;
    int num;

    while (inputFile >> num) {
        cnt[num]++;
    }

    inputFile.close();

    vector<pair<long long, long long>> flat;
    for (auto [key, val] : cnt) {
        flat.push_back({val, key});
    }

    sort(flat.rbegin(), flat.rend());

    long long ans = flat[0].second * flat[1].second * flat[2].second;
    cout << ans << '\n';

    return 0;
}