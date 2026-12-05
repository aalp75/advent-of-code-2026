#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>

#include "../debug.h"

using namespace std;

vector<int> octalForm(int val) {
    vector<int> v;
    int base = 1;
    while (base * 8 <= val) {
        base *= 8;
    }
    while (base > 0) {
        int q = val / base;
        v.push_back(q);
        val -= q * base;
        base /= 8;
    }

    if (v.size() == 0) {
        v = {0};
    }
    return v;
}

int main() {
    ifstream inputFile("inputs.txt");

    if (!inputFile.is_open()) {
        cout << "Error opening file!" << endl;
        return 1;
    }

    vector<string> buttons;

    string s;

    while (inputFile >> s) {
        buttons.push_back(s);
    }

    set<int> numbers;

    vector<int> vis(1e4 + 1, false);

    auto rec = [&](auto&& rec, int val, int pred, int d) -> void {

        if (to_string(val).size() > 4) val = pred;

        if (vis[val]) return;

        vis[val] = true;
        numbers.insert(val);

        for (auto button : buttons) {
            if (button == "[/3]") {
                rec(rec, val / 3, val, d + 1);
            } 
            if (button == "[*9]") {
                rec(rec, val * 9, val, d + 1);
            } 
            if (button == "[1->9]") {
                string s = to_string(val);
                for (int i = 0; i < s.size(); i++) {
                    if (s[i] == '1') s[i] = '9';
                }
                rec(rec, stoi(s), val, d + 1);
            } 
            if (button == "[*6]") {
                rec(rec, val * 6, val, d + 1);
            } 
            if (button == "[bksp]") {   
                vector<int> vect = octalForm(val);
                string s;
                for (auto e : vect) {
                    s += (e + '0');
                }
                rec(rec, stoi(s), val, d + 1);
            } 
            if (button == "[oct]") {
                string s = to_string(val);
                if (s.size() == 1) {
                    rec(rec, 0, val, d + 1);
                }
                else {
                    s.pop_back();
                    rec(rec, stoi(s), val, d + 1);
                }
            } 
            if (button == "[3]") {
                if (val == 0) {
                    rec(rec, 3, val, d + 1);
                }
                else {
                    string s = to_string(val);
                    s += "3";
                    rec(rec, stoi(s), val, d + 1);    
                }
                 
            } 
            if (button == "[0->9]") {
                string s = to_string(val);
                for (int i = 0; i < s.size(); i++) {
                    if (s[i] == '0') s[i] = '9';
                }
                rec(rec, stoi(s), val, d + 1);
            } 
            if (button == "[6]") {
                if (val == 0) {
                    rec(rec, 6, val, d + 1);
                }
                else {
                    string s = to_string(val);
                    s += "6";
                    rec(rec, stoi(s), val, d + 1);    
                }
            }
        }
    };

    rec(rec, 0, 0, 0);

    long long ans = 0;
    for (auto e : numbers) {
        ans += e;
    }

    cout << "Solution: " << ans << endl;

    return 0;
}