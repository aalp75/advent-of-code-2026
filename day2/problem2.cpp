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

    string s;

    inputFile >> s;

    cout << s << endl;

    map<char, int> cnt;
    for (auto c : s) {
        cnt[c]++;
    }

    string s2;
    string order = "rvbgyo";
    for (auto c : order) {
        for (int i = 0; i < cnt[c]; i++) {
            s2 += c;
        }
    }

    s = s2;

    int pos = 0;    
    char cur = 'r';

    string patterns = "roygbvroygbv";

    for (auto nxt : s) {
        int start = 0;
        while (patterns[start] != cur) start++;

        //cout << "start : " << start << endl;
        int end = start + 1;
        pos++;
        
        while (patterns[end] != nxt) {
            end++;
            pos++;
        }

        cur = nxt;
        //cout << "position : " << pos << '\n';
    }
    cout << "Solution: " << pos << '\n';
}