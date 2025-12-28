// unique-paths-ii | LC 63 | Medium | https://leetcode.com/problems/unique-paths-ii/
// Approaches: 1) 2D DP O(mn) space  2) rolling 1D row, O(n) space  <- primary
//
// Two traps, both from the obstacles:
//   - the first row/column is NOT all 1s. Once an obstacle appears in row 0, every cell to its
//     right is unreachable. Same down column 0. Initialising them to 1 unconditionally is the
//     single most common wrong answer here, and it still passes the two samples.
//   - an obstacle on the start or end cell means 0 paths, no special-casing needed if the
//     recurrence reads the obstacle before writing.
// Overflow: the statement only guarantees the FINAL answer is <= 2e9, not the intermediates.
// A 100x100 grid that is open in the middle and walled off at the corner has interior counts of
// C(198,99) (~2e58) feeding a final answer of 0, so 32-bit and even 64-bit accumulators are
// undefined there. dp is long long and clamped at CAP; the clamp can never touch a legal answer.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: one rolling row. Time O(mn), Space O(n). PRIMARY.
class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        const long long CAP = 4000000000LL;             // > 2e9, the stated answer bound
        int m = obstacleGrid.size(), n = obstacleGrid[0].size();
        vector<long long> dp(n, 0);
        dp[0] = 1;                                      // virtual "one way to be before (0,0)"
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (obstacleGrid[i][j]) dp[j] = 0;      // blocked: nothing reaches or leaves here
                else if (j > 0) dp[j] = min(dp[j] + dp[j - 1], CAP);
                // j == 0 and open: dp[0] keeps the value from the row above, which is correct
            }
        return (int)dp[n - 1];
    }
};

// ===== Approach 1: full 2D table. Time O(mn), Space O(mn). Kept because the row/column
// initialisation is where the problem actually bites, and it is explicit here.
class SolutionDP2D {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& g) {
        const long long CAP = 4000000000LL;
        int m = g.size(), n = g[0].size();
        vector<vector<long long>> dp(m, vector<long long>(n, 0));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (g[i][j]) { dp[i][j] = 0; continue; }
                if (i == 0 && j == 0) { dp[i][j] = 1; continue; }
                long long up = i ? dp[i - 1][j] : 0, left = j ? dp[i][j - 1] : 0;
                dp[i][j] = min(up + left, CAP);
            }
        return (int)dp[m - 1][n - 1];
    }
};

#ifndef LEETCODE_SUBMIT
static int both(vector<vector<int>> g) {
    int a = Solution().uniquePathsWithObstacles(g);
    int b = SolutionDP2D().uniquePathsWithObstacles(g);
    assert(a == b);
    return a;
}

int main() {
    assert(both({{0,0,0},{0,1,0},{0,0,0}}) == 2);        // sample 1
    assert(both({{0,1},{0,0}}) == 1);                    // sample 2
    assert(both({{0}}) == 1);                            // 1x1 open
    assert(both({{1}}) == 0);                            // 1x1 blocked: start is the obstacle
    assert(both({{0,0},{0,1}}) == 0);                    // obstacle sits on the destination
    assert(both({{1,0},{0,0}}) == 0);                    // obstacle sits on the start

    // The first-row trap: an obstacle in row 0 kills everything to its right, it is not still 1.
    assert(both({{0,0,1,0}}) == 0);                      // single row, wall in the middle
    assert(both({{0},{0},{1},{0}}) == 0);                // single column, wall in the middle
    assert(both({{0,1,0},{0,0,0},{0,0,0}}) == 3);        // naive "row 0 is all 1s" answers 4 here

    // Free grid, no obstacles: C(4,2) = 6 for 3x3.
    assert(both({{0,0,0},{0,0,0},{0,0,0}}) == 6);

    // Intermediate-overflow probe. 100x100 open interior, but the destination is walled in on
    // both sides, so the answer is 0 while unclamped counts would be ~C(198,99).
    {
        int m = 100, n = 100;
        vector<vector<int>> g(m, vector<int>(n, 0));
        for (int i = 0; i < m - 1; ++i) g[i][n - 1] = 1; // whole last column except the corner
        for (int j = 0; j < n - 1; ++j) g[m - 1][j] = 1; // whole last row except the corner
        assert(both(g) == 0);
    }

    // Biggest obstacle-free grid whose answer still obeys the 2e9 bound: 17x17 = C(32,16).
    // 18x18 would already be 2333606220 and is therefore not a legal test case.
    {
        vector<vector<int>> g(17, vector<int>(17, 0));
        assert(both(g) == 601080390);
    }
    // n at the stated limit, 100x100, with only an L-shaped corridor open: exactly one path.
    {
        int m = 100, n = 100;
        vector<vector<int>> g(m, vector<int>(n, 1));
        for (int j = 0; j < n; ++j) g[0][j] = 0;         // top row open
        for (int i = 0; i < m; ++i) g[i][n - 1] = 0;     // right column open
        assert(both(g) == 1);
    }
    // 2 x 100: the answer is just the number of places to drop down.
    {
        vector<vector<int>> g(2, vector<int>(100, 0));
        assert(both(g) == 100);
    }
    puts("unique-paths-ii: ok");
}
#endif
