// painting-the-walls | LC 2742 | Hard | https://leetcode.com/problems/painting-the-walls/
// Approaches: 1) 0/1 knapsack over "walls covered" O(n^2)  <- primary  2) top-down memo (i, remaining)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: 0/1 knapsack on coverage. Time O(n^2), Space O(n). PRIMARY.
// The reframing is the whole problem. Pick a set S of walls for the PAID painter. While he works he is
// busy for sum(time[i] for i in S) units of time, and the free painter paints exactly one wall per
// unit, so the free painter can absorb at most that many walls. The set is feasible iff
//     sum_{i in S} time[i]  >=  n - |S|      i.e.   sum_{i in S} (time[i] + 1)  >=  n.
// So each wall is an item with weight (time[i] + 1) and value cost[i], and we want the minimum value
// subset whose weight reaches n. That is a min-cost cover, i.e. a knapsack where the capacity is a
// LOWER bound, not an upper bound.
//
// The lower bound is handled by clamping the source index at 0: reaching coverage j from j-(t+1) when
// t+1 overshoots is the same as reaching it from 0. dp[j] = min cost to cover at least j walls.
// dp[0] = 0 (covering nothing is free), everything else starts unreachable.
//
// Iterating j downward is what makes it 0/1 rather than unbounded. Iterating upward would let one wall
// be paid for twice, which is not allowed and would report too low a cost.
//
// OVERFLOW: n = 500 walls at cost 1e6 each is 5e8, which fits in an int, but INT_MAX as the "infinity"
// sentinel plus a cost of 1e6 does not. Use a long long dp array (or a sentinel below INT_MAX/2).
class Solution {
public:
    int paintWalls(vector<int>& cost, vector<int>& time) {
        int n = cost.size();
        const long long INF = LLONG_MAX / 4;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;                                   // covering zero walls costs nothing
        for (int i = 0; i < n; ++i) {
            int w = time[i] + 1;                     // paid wall itself + time[i] free walls
            for (int j = n; j >= 1; --j) {           // downward: each wall used at most once
                int from = max(0, j - w);            // clamp: overshooting the target is fine
                if (dp[from] != INF) dp[j] = min(dp[j], dp[from] + cost[i]);
            }
        }
        return (int)dp[n];
    }
};

// ===== Approach 2: top-down memo on (index, walls still to cover). Time O(n^2), Space O(n^2).
// The same recurrence read as a decision tree: at wall i, either pay for it, which knocks time[i]+1
// off the number of walls still needing coverage (itself plus the free walls it buys), or do not,
// which knocks off nothing. Base cases: rem <= 0 is free, running out of walls with rem > 0 is
// impossible. Note the skip branch is go(i+1, rem), NOT go(i+1, rem-1): a wall you decline to pay for
// is not covered by declining, it is covered out of the free budget the paid walls already bought.
// Subtracting 1 there is the easy off-by-one and it under-reports the cost.
// Kept because it is the version that makes "why time[i]+1" obvious, and because the state (i, rem)
// is the one people actually reach for first. The 1-D array above is this table rolled up.
class SolutionMemo {
    int n;
    vector<int> *cost, *time;
    vector<vector<long long>> memo;
    static constexpr long long INF = LLONG_MAX / 4;
    long long go(int i, int rem) {
        if (rem <= 0) return 0;                      // free painter has nothing left to do
        if (i == n) return INF;                      // walls remain but no painter assignments left
        long long &m = memo[i][rem];
        if (m != -1) return m;
        long long pay  = (*cost)[i] + go(i + 1, rem - ((*time)[i] + 1));
        long long skip = go(i + 1, rem);             // wall i is left to the free budget
        return m = min(pay, skip);
    }
public:
    int paintWalls(vector<int>& c, vector<int>& t) {
        n = c.size(); cost = &c; time = &t;
        memo.assign(n, vector<long long>(n + 1, -1));
        return (int)go(0, n);
    }
};

// ===== Approach 3: brute force over all subsets. Time O(2^n * n), Space O(1). Reference only.
// Directly checks the reframing: enumerate every subset S, keep it if sum(time[i]+1) >= n, take the
// min cost. Only usable up to n ~ 20, so it exists to validate the DP on small inputs.
class SolutionBrute {
public:
    int paintWalls(vector<int>& cost, vector<int>& time) {
        int n = cost.size();
        long long best = LLONG_MAX;
        for (int mask = 0; mask < (1 << n); ++mask) {
            long long cov = 0, c = 0;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) { cov += time[i] + 1; c += cost[i]; }
            if (cov >= n) best = min(best, c);
        }
        return (int)best;
    }
};

// ===== WRONG: greedy by cost-per-wall-covered. Passes both official samples.
// Sort by cost[i] / (time[i] + 1) ascending and keep buying until coverage reaches n. It is the
// fractional-knapsack answer, and knapsack here is integral, so the last pick can overshoot wildly and
// still have been the wrong item. See the separator in main().
class SolutionWrongGreedy {
public:
    int paintWalls(vector<int>& cost, vector<int>& time) {
        int n = cost.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) {
            double ra = (double)cost[a] / (time[a] + 1), rb = (double)cost[b] / (time[b] + 1);
            if (ra != rb) return ra < rb;
            return cost[a] < cost[b];
        });
        long long cov = 0, total = 0;
        for (int i : idx) {
            if (cov >= n) break;
            cov += time[i] + 1;
            total += cost[i];
        }
        return (int)total;
    }
};

#ifndef LEETCODE_SUBMIT
static int solve(vector<int> c, vector<int> t) { return Solution().paintWalls(c, t); }

int main() {
    // Sample 1: pay for walls 0 and 1 (time 1+2 = 3 >= 2 free walls), cost 1+2 = 3.
    assert(solve({1,2,3,2}, {1,2,3,2}) == 3);
    // Sample 2: pay for two of the cheapest, each covering 1+1 = 2, total coverage 4 >= 4.
    assert(solve({2,3,4,2}, {1,1,1,1}) == 4);

    // Single wall: the free painter can never be used (he needs the paid painter busy), so you pay.
    assert(solve({7}, {1}) == 7);
    assert(solve({7}, {500}) == 7);
    // All identical, time 1 each: each paid wall covers 2, so ceil(n/2) walls get paid for.
    assert(solve({5,5,5,5,5}, {1,1,1,1,1}) == 15);   // 3 walls at 5
    assert(solve({5,5,5,5}, {1,1,1,1}) == 10);       // 2 walls at 5
    // One wall with enough time to cover everything: buy just that one if it is cheapest.
    assert(solve({1000000,1000000,1,1000000}, {1,1,500,1}) == 1);

    // Separator for the greedy WRONG class, found by exhaustive search over n <= 4 with small values;
    // this is the smallest one. n = 2, so coverage 2 is needed. Wall 0 covers 1+1 = 2 by itself for
    // cost 1, which is the answer. The greedy sorts by cost/(time+1): wall 1 scores 2/5 = 0.4 and
    // wall 0 scores 1/2 = 0.5, so it buys the "more efficient" wall 1 first, reaches coverage 5, stops,
    // and reports 2. Efficiency per unit of coverage is meaningless once you only need 2 units.
    {
        vector<int> c{1,2}, t{1,4};
        assert(Solution().paintWalls(c, t) == 1);
        assert(SolutionBrute().paintWalls(c, t) == 1);
        assert(SolutionWrongGreedy().paintWalls(c, t) == 2);
        // The greedy passes both official samples, which is what makes it survive a sample-only check.
        vector<int> c1{1,2,3,2}, t1{1,2,3,2}, c2{2,3,4,2}, t2{1,1,1,1};
        assert(SolutionWrongGreedy().paintWalls(c1, t1) == 3);
        assert(SolutionWrongGreedy().paintWalls(c2, t2) == 4);
    }

    // Randomized cross-check of both DPs against subset brute force.
    {
        mt19937 rng(2742);
        for (int trial = 0; trial < 500; ++trial) {
            int n = 1 + rng() % 10;
            vector<int> c(n), t(n);
            for (int i = 0; i < n; ++i) { c[i] = 1 + rng() % 20; t[i] = 1 + rng() % 6; }
            int want = SolutionBrute().paintWalls(c, t);
            assert(Solution().paintWalls(c, t) == want);
            assert(SolutionMemo().paintWalls(c, t) == want);
        }
    }

    // Boundary: n at the limit (500) with cost at the limit (1e6) and time 1, so 250 paid walls at
    // 1e6 = 2.5e8. Exercises the sum staying inside int while INT_MAX as a sentinel would not have.
    {
        vector<int> c(500, 1000000), t(500, 1);
        int got = Solution().paintWalls(c, t);
        assert(got == 250 * 1000000);
        assert(SolutionMemo().paintWalls(c, t) == got);
    }
    // Worst case for the sum: every wall must be paid for (time 1 would let one free wall through,
    // but with n = 1 the free painter is unusable). Here 500 walls each with time 500 means one paid
    // wall covers 501 >= 500, so the answer is the single cheapest wall.
    {
        vector<int> c(500, 1000000), t(500, 500);
        c[300] = 1;
        assert(Solution().paintWalls(c, t) == 1);
    }

    // Stress at the stated limit: n = 500 random walls. O(n^2) is 250k steps; the 2^n brute force is
    // not an option, so this checks it runs fast and agrees with the memo version.
    {
        mt19937 rng(11);
        vector<int> c(500), t(500);
        for (int i = 0; i < 500; ++i) { c[i] = 1 + rng() % 1000000; t[i] = 1 + rng() % 500; }
        int a = Solution().paintWalls(c, t);
        assert(a == SolutionMemo().paintWalls(c, t));
        assert(a > 0);
    }

    puts("painting-the-walls: ok");
}
#endif
