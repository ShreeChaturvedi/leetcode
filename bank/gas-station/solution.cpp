// gas-station | LC 134 | Medium | https://leetcode.com/problems/gas-station/
// Approaches: 1) try every start O(n^2)  2) one-pass greedy O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: one pass. Time O(n), Space O(1). PRIMARY.
// Two facts do all the work:
//   sum(gas) < sum(cost)  =>  no start works at all.
//   If the tank goes negative somewhere between start s and station i, then no station in
//   [s, i] can be a start either: each of them begins with a tank <= what you had arriving
//   there from s. So skip the whole prefix and restart at i + 1.
// With sum(gas) >= sum(cost) the last surviving candidate is the (unique) answer.
class Solution {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int total = 0, tank = 0, start = 0;
        for (int i = 0; i < (int)gas.size(); ++i) {
            int d = gas[i] - cost[i];
            total += d;
            tank += d;
            if (tank < 0) { start = i + 1; tank = 0; }   // everything in [start, i] is dead
        }
        return total >= 0 ? start : -1;
    }
};

// ===== Approach 1: brute force, simulate the full loop from each start. Time O(n^2), Space O(1).
// The greedy above is exactly this with the dead prefixes skipped.
class SolutionBrute {
public:
    int canCompleteCircuit(vector<int>& gas, vector<int>& cost) {
        int n = (int)gas.size();
        for (int s = 0; s < n; ++s) {
            int tank = 0, k = 0;
            for (; k < n; ++k) {
                int i = (s + k) % n;
                tank += gas[i] - cost[i];
                if (tank < 0) break;
            }
            if (k == n) return s;
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> gas, vector<int> cost, int want) {
    assert(Solution().canCompleteCircuit(gas, cost) == want);
    assert(SolutionBrute().canCompleteCircuit(gas, cost) == want);
}
int main() {
    check({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}, 3);   // sample
    check({2, 3, 4}, {3, 4, 3}, -1);              // sample: total is short
    check({5}, {4}, 0);                           // n = 1, feasible
    check({3}, {4}, -1);                          // n = 1, infeasible
    check({0, 0, 0}, {0, 0, 0}, 0);               // all zeros: any start works, index 0 is it
    check({2, 0, 0}, {0, 1, 1}, 0);               // exact fit, tank hits 0 en route
    check({0, 0, 0, 3}, {1, 1, 1, 0}, 3);         // answer is the last index, every earlier start dies

    mt19937 rng(11);                              // greedy must agree with brute on the unique answer
    for (int t = 0; t < 3000; ++t) {
        int n = 1 + (int)(rng() % 8);
        vector<int> g(n), c(n);
        for (int i = 0; i < n; ++i) { g[i] = rng() % 6; c[i] = rng() % 6; }
        int want = SolutionBrute().canCompleteCircuit(g, c);
        int got = Solution().canCompleteCircuit(g, c);
        // Random inputs can have several valid starts; LeetCode guarantees uniqueness, so only
        // compare feasibility here, and compare the index when brute finds exactly one start.
        assert((want == -1) == (got == -1));
        if (want != -1) {
            int cnt = 0;
            for (int s = 0; s < n; ++s) {
                int tank = 0, k = 0;
                for (; k < n; ++k) { int i = (s + k) % n; tank += g[i] - c[i]; if (tank < 0) break; }
                if (k == n) ++cnt;
            }
            if (cnt == 1) assert(got == want);
        }
    }

    {                                             // n = 10^5: O(n^2) here would time out on the judge
        int n = 100000;
        vector<int> g(n, 1), c(n, 1);
        c[0] = 2; g[1] = 2;                       // total is 0; only start 1 refuels before station 0
        assert(Solution().canCompleteCircuit(g, c) == 1);
        vector<int> gg(n, 1), cc(n, 1);
        cc[0] = 2;                                // total is -1: infeasible
        assert(Solution().canCompleteCircuit(gg, cc) == -1);
    }
    puts("gas-station: ok");
}
#endif
