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

ll INF64 = 1e15;

struct Interval {
    ll lo, hi, cnt;
    Interval() : lo(0), hi(0), cnt(1) {}
    Interval(ll lo_, ll hi_, ll cnt_) : lo(lo_), hi(hi_), cnt(cnt_) {
    }

    bool operator<(const Interval& other) const {
        if (lo == other.lo) return hi < other.hi;
        return lo < other.lo;
    }
};

void show(vector<Interval>& intervals) {
    for (auto inter : intervals) {
        cout << "[" << static_cast<long long>(inter.lo) << ", " << static_cast<long long>(inter.hi) << ", " << static_cast<long long>(inter.cnt) << "]\n";
    }
}

void solve() {
    ifstream file("inputs.txt");

    string line;
    vector<string> inputs;
    vector<vector<string>> instructions;

    while (getline(file, line)) {
        inputs.push_back(line);
        stringstream ss(line);
        string tmp;
        vector<string> v;
        while (getline(ss, tmp, ' ')) {
            v.push_back(tmp);
        }
        instructions.push_back(v);
    }

    vector<Interval> intervals;
    intervals.push_back(Interval(-INF64, INF64, 1));


    for (auto instr : instructions) {
        // process interval
        vector<Interval> nxtIntervals;

        string ope = instr[3];

        for (auto interval : intervals) {

            if (instr.size() == 5) {
                Interval nxt;
                nxt.cnt = interval.cnt;
                
                if (ope == "+") {
                    ll val = stoll(instr[4]);

                    nxt.lo = interval.lo + val;
                    nxt.hi = interval.hi + val;
                }
                else {
                    ll val = stol(instr[2]);
                    nxt.lo = val - interval.hi;
                    nxt.hi = val - interval.lo;
                }

                nxtIntervals.push_back(nxt);
            }

            else if (instr.size() == 9) {

                string comp = instr[7];
                ll ref = stoll(instr[8]);

                if (comp == "<" && (interval.lo >= ref)) {
                    nxtIntervals.push_back(interval);
                }
                if (comp == ">" && (interval.hi <= ref)) {
                    nxtIntervals.push_back(interval);
                }

                if (comp == ">" && interval.lo > ref) {
                    if (ope == "+") {
                        ll val = stoll(instr[4]);
                        nxtIntervals.push_back(Interval(interval.lo + val, interval.hi + val, interval.cnt));
                    }
                    if (ope == "-") {
                        ll val = stol(instr[2]);
                        nxtIntervals.push_back(Interval(val - interval.hi, val - interval.lo, interval.cnt));
                    }   
                }

                if (comp == "<" && interval.hi < ref) {
                    if (ope == "+") {
                        ll val = stoll(instr[4]);
                        nxtIntervals.push_back(Interval(interval.lo + val, interval.hi + val, interval.cnt));
                    }
                    if (ope == "-") {
                        ll val = stoll(instr[2]);
                        nxtIntervals.push_back(Interval(val - interval.hi, val - interval.lo, interval.cnt));
                    }     
                }

                if (comp == "<" && interval.lo < ref && interval.hi >= ref) {
                    // split in 2 [lo, hi] -> [lo, ref - 1] and [ref, hi]
                    // the lowert part get adjusted by val

                    Interval nxt2(ref, interval.hi, interval.cnt);
                    nxtIntervals.push_back(nxt2);

                    if (ope == "+") {
                        ll val = stoll(instr[4]);
                        Interval nxt1(interval.lo + val, ref - 1 + val, interval.cnt);
                        nxtIntervals.push_back(nxt1);
                        
                    }
                    else if (ope == "-") {
                        ll val = stoll(instr[2]);
                        Interval nxt1(val - (ref - 1), val - interval.lo, interval.cnt);
                        nxtIntervals.push_back(nxt1);    
                    }
                }

                if (comp == ">" && interval.lo <= ref && interval.hi > ref) {
                    // split in 2 [lo, hi] -> [lo, ref] and [ref + 1, hi]
                    // the higher part get adjusted by val

                    Interval nxt1(interval.lo, ref, interval.cnt);
                    nxtIntervals.push_back(nxt1);


                    if (ope == "+") {
                        ll val = stoll(instr[4]);                 
                        Interval nxt2(ref + 1 + val, interval.hi + val, interval.cnt);
                        nxtIntervals.push_back(nxt2);
                    }
                    else if (ope == "-") {
                        ll val = stoll(instr[2]);
                        Interval nxt2(val - interval.hi, val - (ref + 1), interval.cnt);
                        nxtIntervals.push_back(nxt2);    
                    }
                }
            }
        }
        swap(intervals, nxtIntervals);

        // merge intervals

        sort(intervals.begin(), intervals.end());

        nxtIntervals.clear();

        map<ll, ll> event;

        for (int i = 0; i < intervals.size(); i++) {
            event[intervals[i].lo] += intervals[i].cnt;
            event[intervals[i].hi + 1] -= intervals[i].cnt;
        }

        ll last = -INF64;
        ll cur = 0;
        for (auto [key, val] : event) {
            if (cur != 0) {
                nxtIntervals.push_back(Interval(last, key - 1, cur));
            }
            cur += val;
            last = key;
        }

        swap(intervals, nxtIntervals);
        //debug(intervals.size());
    }

    // compute solution, the interval containing 2026

    long long ans = 0;
    for (auto inter : intervals) {
        if (inter.lo <= 2026 && 2026 <= inter.hi) {
            ans += inter.cnt;
        }
    }

    //show(intervals);
    
    cout << "Solution (part 2): " << ans << '\n';
}

int main() {
    auto startTime = std::chrono::system_clock::now();
    solve();
    auto endTime = std::chrono::system_clock::now();
    double totalTime = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count() / 1000.0;
    cout << setprecision(2) << fixed << "Solved in " << totalTime << " seconds" << endl;
    return 0;
}