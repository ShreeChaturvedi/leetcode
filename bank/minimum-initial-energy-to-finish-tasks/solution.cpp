// minimum-initial-energy-to-finish-tasks | LC 1665 | Hard | https://leetcode.com/problems/minimum-initial-energy-to-finish-tasks/
// Approaches: 1) sort by (minimum - actual), fold from the cheapest gap. O(n log n)  <- primary
//             2) same order, binary search the answer (the official hint). O(n log n + n log C)
//             3) brute force over every permutation, the oracle the tests check the greedy against.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: greedy by the gap minimum - actual. Time O(n log n), Space O(1) extra. PRIMARY.
// Fix an order t1..tn. The start energy E must satisfy E >= m1, E - a1 >= m2, E - a1 - a2 >= m3, so
// E = max_i (a1+...+a(i-1) + m_i). An exchange argument on two adjacent tasks says the cost of
// putting i before j is minimized when m_i - a_i >= m_j - a_j, i.e. do the tasks that reserve the
// most headroom (largest gap) FIRST. Sorting by actual, or by minimum, both lose: [[1,3],[2,4]] and
// friends flip under either.
//
// Implementation runs the sorted-ascending list, which is reverse execution order, so `need` is the
// energy required at the start of the suffix already folded in. Prepending a task t needs
// max(t.minimum, t.actual + need): enough to start t, and enough left over afterwards.
// Sum of actual is at most 10^5 * 10^4 = 10^9, which still fits in int, but the accumulator is
// long long so an intermediate max never rides the edge.
class Solution {
public:
    int minimumEffort(vector<vector<int>>& tasks) {
        sort(tasks.begin(), tasks.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] - a[0] < b[1] - b[0];
        });
        long long need = 0;
        for (const auto& t : tasks) need = max((long long)t[1], t[0] + need);
        return (int)need;
    }
};

// ===== Approach 2: binary search the answer. Time O(n log n + n log C), Space O(1) extra.
// feasible(E) is monotone: if E works, E+1 works. Checking it still needs the right order, which is
// the same sort, so this only earns its place as the way the hint frames the problem.
class SolutionBinarySearch {
public:
    int minimumEffort(vector<vector<int>>& tasks) {
        sort(tasks.begin(), tasks.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] - a[0] > b[1] - b[0];               // execution order: biggest gap first
        });
        auto feasible = [&](long long E) {
            for (const auto& t : tasks) {
                if (E < t[1]) return false;
                E -= t[0];
            }
            return true;
        };
        long long lo = 0, hi = 0;
        for (const auto& t : tasks) hi += t[0];
        hi += 10000;                                        // + the largest possible minimum
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (feasible(mid)) hi = mid; else lo = mid + 1;
        }
        return (int)lo;
    }
};

// ===== Approach 3: try every order. Time O(n! * n), Space O(n). Test oracle only.
class SolutionBrute {
public:
    int minimumEffort(vector<vector<int>>& tasks) {
        int n = tasks.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end());
        long long best = LLONG_MAX;
        do {
            long long spent = 0, need = 0;
            for (int i : idx) {
                need = max(need, spent + tasks[i][1]);
                spent += tasks[i][0];
            }
            best = min(best, need);
        } while (next_permutation(idx.begin(), idx.end()));
        return (int)best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> t, int want) {
    vector<vector<int>> a = t, b = t, c = t;
    assert(Solution().minimumEffort(a) == want);
    assert(SolutionBinarySearch().minimumEffort(b) == want);
    if (t.size() <= 7) assert(SolutionBrute().minimumEffort(c) == want);
}
int main() {
    check({{1, 2}, {2, 4}, {4, 8}}, 8);                                     // sample 1
    check({{1, 3}, {2, 4}, {10, 11}, {10, 12}, {8, 9}}, 32);                // sample 2
    check({{1, 7}, {2, 8}, {3, 9}, {4, 10}, {5, 11}, {6, 12}}, 27);         // sample 3, equal gaps
    check({{1, 1}}, 1);                                                     // single task, no gap
    check({{5, 10}}, 10);                                                   // single task, all gap
    check({{3, 3}, {2, 2}, {7, 7}}, 12);                                    // actual == minimum: pure sum
    check({{1, 100}, {99, 99}}, 190);                                       // one huge reservation first
    check({{10000, 10000}, {1, 10000}}, 20000);                             // value bounds
    check({{2, 5}, {2, 5}, {2, 5}}, 9);                                     // identical tasks

    {   // random tasks against the permutation oracle, respecting actual <= minimum
        mt19937 rng(1665);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + (int)(rng() % 6);
            vector<vector<int>> tasks(n, vector<int>(2));
            for (auto& x : tasks) {
                x[0] = 1 + (int)(rng() % 12);
                x[1] = x[0] + (int)(rng() % 12);
            }
            vector<vector<int>> a = tasks, b = tasks, c = tasks;
            int want = SolutionBrute().minimumEffort(c);
            assert(Solution().minimumEffort(a) == want);
            assert(SolutionBinarySearch().minimumEffort(b) == want);
        }
    }
    {   // n at the stated limit, 10^5 tasks at the value ceiling: the answer is near 10^9 and must
        // not overflow, and an O(n^2) attempt would not finish.
        int n = 100000;
        vector<vector<int>> tasks(n, vector<int>{10000, 10000});
        vector<vector<int>> a = tasks;
        assert(Solution().minimumEffort(a) == 1000000000);
        tasks[0] = {1, 10000};                                  // one task with a big reservation
        vector<vector<int>> b = tasks, d = tasks;
        assert(Solution().minimumEffort(b) == SolutionBinarySearch().minimumEffort(d));
    }
    puts("minimum-initial-energy-to-finish-tasks: ok");
}
#endif
