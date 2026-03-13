// maximum-score-from-grid-operations | LC 3225 | Hard | https://leetcode.com/problems/maximum-score-from-grid-operations/
// Each operation blackens column j from row 0 down to row i, so repeated operations on a column only
// matter through the deepest one: a solution IS a height vector h[0..n-1] with h[j] in [0, n].
// A white cell (i, j) scores when a horizontal neighbour is black, i.e. when
//     h[j] <= i < max(h[j-1], h[j+1]),
// so column j contributes the column-j sum over rows [h[j], max(h[j-1], h[j+1])).
// Approaches: 1) enumerate every height vector, (n+1)^n  2) DP over (column, h[j-1], h[j]) with an
//             explicit max over h[j-2], O(n^4)  3) same DP with the max over h[j-2] split into its
//             two cases and hoisted, O(n^3)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: column DP, O(n^3) time, O(n^2) space. PRIMARY.
// State dp[a][b] after choosing column j: a = h[j-1], b = h[j], value = everything columns 0..j-1
// score. Column j-1's own score needs max(h[j-2], h[j]), which is why two heights are carried.
//     dp_j[a][b] = max over c of ( dp_{j-1}[c][a] + col(j-1, a, max(c, b)) )
// with col(j, lo, hi) = sum of grid[lo..hi-1][j] (0 when hi <= lo), a prefix sum.
// The O(n) scan over c is what makes the naive version O(n^4). Split on which side wins the max:
//     c >= b: the term is dp_{j-1}[c][a] + col(j-1, a, c), which no longer mentions b;
//     c <= b: the term is dp_{j-1}[c][a] + col(j-1, a, b), whose first half no longer mentions b.
// So precompute, per a, P[a] = max_c (dp[c][a] + col(j-1,a,c)) and Q[a] = max_c dp[c][a], and take
// dp_j[a][b] = max(P[a], Q[a] + col(j-1,a,b)). Dropping the c >= b / c <= b guards is safe because
// grid values are non-negative: using the wrong branch replaces col(...,max(c,b)) by a prefix of it,
// which only ever UNDERstates that c's value, and the branch that matches the true max is always one
// of the two. So each entry is still an exact maximum, and both P and Q cost O(n^2) per column.
// Virtual columns -1 and n have height 0 and no cells, which handles the ends: the run starts from
// dp[0][b] = 0 and finishes by adding col(n-1, b, a), column n-1's score against max(a, 0).
class Solution {
public:
    long long maximumScore(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        vector<vector<long long>> pre(n, vector<long long>(n + 1, 0));
        for (int j = 0; j < n; ++j)
            for (int i = 0; i < n; ++i) pre[j][i + 1] = pre[j][i] + grid[i][j];
        auto col = [&](int j, int lo, int hi) { return hi > lo ? pre[j][hi] - pre[j][lo] : 0LL; };

        const long long NEG = LLONG_MIN / 4;
        vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, NEG));
        for (int b = 0; b <= n; ++b) dp[0][b] = 0;    // h[-1] = 0, nothing scored yet
        vector<long long> P(n + 1), Q(n + 1);
        for (int j = 1; j < n; ++j) {
            for (int a = 0; a <= n; ++a) {
                P[a] = Q[a] = NEG;
                for (int c = 0; c <= n; ++c) {
                    if (dp[c][a] == NEG) continue;
                    P[a] = max(P[a], dp[c][a] + col(j - 1, a, c));
                    Q[a] = max(Q[a], dp[c][a]);
                }
            }
            vector<vector<long long>> ndp(n + 1, vector<long long>(n + 1, NEG));
            for (int a = 0; a <= n; ++a) {
                if (Q[a] == NEG) continue;
                for (int b = 0; b <= n; ++b) ndp[a][b] = max(P[a], Q[a] + col(j - 1, a, b));
            }
            dp.swap(ndp);
        }
        long long best = 0;                           // doing nothing scores 0, never negative
        for (int a = 0; a <= n; ++a)
            for (int b = 0; b <= n; ++b)
                if (dp[a][b] != NEG) best = max(best, dp[a][b] + col(n - 1, b, a));
        return best;
    }
};

// ===== Approach 2: the same states with the max over h[j-2] written out. Time O(n^4), Space O(n^2).
// 100 * 101^3 is about 10^8, which is the version the hints call "solve it in O(N^4)". It is the
// honest recurrence; approach 3 is only this loop with the c-scan hoisted out of b.
class SolutionQuartic {
public:
    long long maximumScore(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        vector<vector<long long>> pre(n, vector<long long>(n + 1, 0));
        for (int j = 0; j < n; ++j)
            for (int i = 0; i < n; ++i) pre[j][i + 1] = pre[j][i] + grid[i][j];
        auto col = [&](int j, int lo, int hi) { return hi > lo ? pre[j][hi] - pre[j][lo] : 0LL; };

        const long long NEG = LLONG_MIN / 4;
        vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, NEG));
        for (int b = 0; b <= n; ++b) dp[0][b] = 0;
        for (int j = 1; j < n; ++j) {
            vector<vector<long long>> ndp(n + 1, vector<long long>(n + 1, NEG));
            for (int a = 0; a <= n; ++a)
                for (int b = 0; b <= n; ++b) {
                    long long best = NEG;
                    for (int c = 0; c <= n; ++c)
                        if (dp[c][a] != NEG) best = max(best, dp[c][a] + col(j - 1, a, max(c, b)));
                    ndp[a][b] = best;
                }
            dp.swap(ndp);
        }
        long long best = 0;
        for (int a = 0; a <= n; ++a)
            for (int b = 0; b <= n; ++b)
                if (dp[a][b] != NEG) best = max(best, dp[a][b] + col(n - 1, b, a));
        return best;
    }
};

// ===== Approach 1: try every height vector. Time O((n+1)^n * n), usable to about n = 6.
// The definition, and the only thing that checks the DP's virtual-column bookkeeping at the edges.
class SolutionBrute {
public:
    long long maximumScore(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        vector<int> h(n, 0);
        long long best = 0;
        function<void(int)> rec = [&](int j) {
            if (j == n) {
                long long score = 0;
                for (int c = 0; c < n; ++c) {
                    int left = c > 0 ? h[c - 1] : 0, right = c + 1 < n ? h[c + 1] : 0;
                    for (int i = h[c]; i < max(left, right); ++i) score += grid[i][c];
                }
                best = max(best, score);
                return;
            }
            for (int v = 0; v <= n; ++v) { h[j] = v; rec(j + 1); }
        };
        rec(0);
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> grid, long long want) {
    assert(Solution().maximumScore(grid) == want);
    assert(SolutionQuartic().maximumScore(grid) == want);
    assert(SolutionBrute().maximumScore(grid) == want);
}
int main() {
    check({{0, 0, 0, 0, 0},                           // sample 1: answer 11
           {0, 0, 3, 0, 0},
           {0, 1, 0, 0, 0},
           {5, 0, 0, 3, 0},
           {0, 0, 0, 0, 2}}, 11);
    check({{10, 9, 0, 0, 15},                         // sample 2: answer 94
           {7, 1, 0, 8, 0},
           {5, 20, 0, 11, 0},
           {0, 0, 0, 1, 2},
           {8, 12, 1, 10, 3}}, 94);
    check({{7}}, 0);                                  // n = 1: no horizontal neighbour exists
    check({{0, 0}, {0, 0}}, 0);                       // all zeros
    check({{1, 2}, {3, 4}}, 6);                       // n = 2: the answer is the larger column sum
    check({{1000000000}}, 0);                         // largest value, still unreachable
    check({{5, 0, 0}, {0, 0, 0}, {0, 0, 5}}, 10);     // both corners collected at once
    {                                                 // 2x2 at the value limit: no 32-bit overflow
        vector<vector<int>> grid{{1000000000, 1000000000}, {1000000000, 1000000000}};
        check(grid, 2000000000LL);
    }
    {                                                 // exhaustive-ish: random small grids vs brute
        mt19937 rng(2024);
        for (int n = 1; n <= 5; ++n)
            for (int trial = 0; trial < (n <= 4 ? 40 : 8); ++trial) {
                vector<vector<int>> grid(n, vector<int>(n));
                for (auto& row : grid) for (int& x : row) x = (int)(rng() % 10);
                long long want = SolutionBrute().maximumScore(grid);
                assert(Solution().maximumScore(grid) == want);
                assert(SolutionQuartic().maximumScore(grid) == want);
            }
    }
    {                                                 // sparse grids: mostly zeros, a few big cells
        mt19937 rng(99);
        for (int trial = 0; trial < 30; ++trial) {
            int n = 4 + (int)(rng() % 2);
            vector<vector<int>> grid(n, vector<int>(n, 0));
            for (int k = 0; k < 3; ++k) grid[rng() % n][rng() % n] = 1 + (int)(rng() % 1000);
            assert(Solution().maximumScore(grid) == SolutionBrute().maximumScore(grid));
        }
    }
    {                                                 // medium n, the two DPs must agree where brute
        mt19937 rng(7);                               // force cannot reach
        for (int n : {8, 13, 20}) {
            vector<vector<int>> grid(n, vector<int>(n));
            for (auto& row : grid) for (int& x : row) x = (int)(rng() % 1000000);
            assert(Solution().maximumScore(grid) == SolutionQuartic().maximumScore(grid));
        }
    }
    {                                                 // n at the limit with values at the limit: the
        int n = 100;                                  // total needs 64 bits (about 10^13)
        vector<vector<int>> grid(n, vector<int>(n, 1000000000));
        long long got = Solution().maximumScore(grid);
        assert(got == SolutionQuartic().maximumScore(grid));
        assert(got > 4000000000LL);                   // far past 2^32
        vector<vector<int>> zeros(n, vector<int>(n, 0));
        assert(Solution().maximumScore(zeros) == 0);
    }
    puts("maximum-score-from-grid-operations: ok");
}
#endif
