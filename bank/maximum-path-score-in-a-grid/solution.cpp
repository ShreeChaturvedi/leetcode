// maximum-path-score-in-a-grid | LC 3742 | Medium | https://leetcode.com/problems/maximum-path-score-in-a-grid/
// Approaches: 1) DP over (cell, exact cost so far), one rolling row, O(mnK)  <- primary
//             2) enumerate every monotone path, O(C(m+n-2, m-1)), test reference only
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: DP with cost as a third dimension. Time O(mnK), Space O(nK). PRIMARY.
// The plain "max score to reach (i,j)" DP is wrong here, because the best-scoring prefix can be the
// one that has already blown the budget. Score and cost are not ordered the same way, so the state
// has to carry the budget: dp[i][j][c] = the best score reaching (i,j) having spent EXACTLY c, with
// -1 meaning that combination is unreachable. Each cell adds score grid[i][j] and cost
// (grid[i][j] != 0), so a transition just shifts along the cost axis.
//
// The cost axis never needs to be longer than the path itself: a path visits exactly m + n - 1 cells
// and each costs at most 1, so cost <= m + n - 1 always. Clamping K = min(k, m + n - 1) turns the
// stated k <= 1000 into at most 399 at the 200x200 limit, which is what keeps this at ~16M states
// instead of 40M.
//
// Only the previous row is ever read, so one array of n cost-vectors is enough: when column j of row
// i is being computed, dp[j] still holds row i-1 (the cell above) while dp[j-1] has already been
// overwritten with row i (the cell to the left).
//
// Worth noticing but not needed: since a 1 costs 1 and a 2 costs 1, score == cost + (number of 2s on
// the path). Maximizing score for a fixed cost is therefore the same as maximizing the count of 2s,
// which is why no greedy on score alone can work.
class Solution {
public:
    int maxPathScore(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        int K = min(k, m + n - 1);                             // longer budgets are unspendable
        vector<vector<int>> dp(n, vector<int>(K + 1, -1));     // dp[j][c], row i-1 until overwritten
        vector<int> pred(K + 1), cur(K + 1);

        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                int v = grid[i][j], cost = (v != 0) ? 1 : 0;

                fill(pred.begin(), pred.end(), -1);
                if (i == 0 && j == 0) {
                    pred[0] = 0;                               // the virtual state before entering (0,0)
                } else {
                    if (i > 0)
                        for (int c = 0; c <= K; ++c) pred[c] = dp[j][c];            // from above
                    if (j > 0)
                        for (int c = 0; c <= K; ++c) pred[c] = max(pred[c], dp[j - 1][c]);  // from the left
                }

                fill(cur.begin(), cur.end(), -1);
                for (int c = cost; c <= K; ++c)
                    if (pred[c - cost] >= 0) cur[c] = pred[c - cost] + v;
                dp[j] = cur;
            }
        }

        int best = -1;
        for (int c = 0; c <= K; ++c) best = max(best, dp[n - 1][c]);
        return best;                                           // -1 when the corner is unreachable in budget
    }
};

// ===== Approach 2: try every right/down path. Time O(C(m+n-2, m-1)), Space O(m+n).
// Exponential, so it is only the reference the DP is checked against on small grids. It is also the
// clearest statement of what "valid" means: the budget is checked at the END, on the completed path,
// which is the note in the problem about reaching the last cell over budget still being invalid.
class SolutionBrute {
public:
    int maxPathScore(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        int best = -1;
        function<void(int, int, int, int)> walk = [&](int i, int j, int cost, int score) {
            cost += (grid[i][j] != 0);
            score += grid[i][j];
            if (cost > k) return;                              // no cell ever reduces cost, so prune
            if (i == m - 1 && j == n - 1) { best = max(best, score); return; }
            if (i + 1 < m) walk(i + 1, j, cost, score);
            if (j + 1 < n) walk(i, j + 1, cost, score);
        };
        walk(0, 0, 0, 0);
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> grid, int k, int want) {
    assert(Solution().maxPathScore(grid, k) == want);
    assert(SolutionBrute().maxPathScore(grid, k) == want);
}
int main() {
    check({{0, 1}, {2, 0}}, 1, 2);                 // sample 1: down then right, cost 1, score 2
    check({{0, 1}, {1, 2}}, 1, -1);                // sample 2: every path costs 2
    check({{0}}, 0, 0);                            // 1x1, the smallest grid
    check({{0, 0, 0}}, 0, 0);                      // single row of zeros, budget 0
    check({{0}, {0}, {0}}, 0, 0);                  // single column of zeros
    check({{0, 1, 2}}, 0, -1);                     // single row, forced cost 2, budget 0
    check({{0, 1, 2}}, 1, -1);                     // still short by one
    check({{0, 1, 2}}, 2, 3);                      // exactly affordable
    check({{0, 1, 2}}, 1000, 3);                   // budget far above the max possible cost
    check({{0, 2}, {1, 2}}, 1, -1);                // both routes need 2 nonzero cells
    check({{0, 2}, {1, 2}}, 2, 4);                 // right-then-down (2,2) beats down-then-right (1,2)
    check({{0, 0}, {0, 0}}, 0, 0);                 // all zeros: free, score 0, never -1
    check({{0, 2, 2}, {0, 0, 0}, {0, 0, 2}}, 1, 2);   // budget 1 forces skipping the row of 2s
    check({{0, 2, 2}, {0, 0, 0}, {0, 0, 2}}, 3, 6);   // budget 3 buys 2 + 2 + 2
    check({{0, 1, 1}, {1, 2, 1}, {1, 1, 2}}, 2, -1);  // the corner needs 4 nonzero cells minimum
    check({{0, 1, 1}, {1, 2, 1}, {1, 1, 2}}, 4, 6);   // 0 + 1 + 2 + 1 + 2 costs 4, scores 6
    check({{0, 1, 1}, {1, 2, 1}, {1, 1, 2}}, 100, 6); // extra budget cannot buy more than 4 cells
    {   // the greedy trap. At k = 3 the highest-scoring prefix is a dead end: taking all three 2s
        // along the top row spends the budget at (0,3) and the remaining column still costs 3, so
        // the answer takes one 2 early and drops into the free middle block instead.
        vector<vector<int>> g{{0, 2, 2, 2},
                              {0, 0, 0, 2},
                              {0, 0, 0, 2},
                              {1, 1, 1, 2}};
        check(g, 3, 6);
        check(g, 6, 12);   // budget 6 finally affords the whole top-row-then-right-column route
    }
    {   // 200x200 at the stated limit, all 2s except the required grid[0][0] = 0.
        // A path is 399 cells, 398 of them 2s: cost 398, score 796.
        int m = 200, n = 200;
        vector<vector<int>> g(m, vector<int>(n, 2));
        g[0][0] = 0;
        assert(Solution().maxPathScore(g, 1000) == 796);       // budget above the max cost
        assert(Solution().maxPathScore(g, 398) == 796);        // budget exactly the max cost
        assert(Solution().maxPathScore(g, 397) == -1);         // one short: no path fits
        assert(Solution().maxPathScore(g, 0) == -1);
    }
    {   // 200x200 with a free row and a free column carved through it, so a zero-cost path exists
        vector<vector<int>> g(200, vector<int>(200, 1));
        g[0][0] = 0;
        for (int j = 0; j < 200; ++j) g[0][j] = 0;             // free top row
        for (int i = 0; i < 200; ++i) g[i][199] = 0;           // free right column
        assert(Solution().maxPathScore(g, 0) == 0);            // the free L-shaped route
        assert(Solution().maxPathScore(g, 1000) == 397);       // down col 0 then across row 199:
                                                               // 399 cells, only the two corners are free
    }
    {   // randomized cross-check against the path enumeration
        mt19937 rng(20260727);
        for (int t = 0; t < 600; ++t) {
            int m = 1 + rng() % 6, n = 1 + rng() % 6;
            vector<vector<int>> g(m, vector<int>(n));
            for (auto& row : g) for (auto& c : row) c = rng() % 3;
            g[0][0] = 0;                                       // the stated constraint
            for (int k = 0; k <= m + n; ++k)
                assert(Solution().maxPathScore(g, k) == SolutionBrute().maxPathScore(g, k));
            assert(Solution().maxPathScore(g, 1000) == SolutionBrute().maxPathScore(g, 1000));
        }
    }
    puts("maximum-path-score-in-a-grid: ok");
}
#endif
