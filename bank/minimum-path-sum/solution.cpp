// minimum-path-sum | LC 64 | Medium | https://leetcode.com/problems/minimum-path-sum/
// Approaches: 1) 2D DP table O(m*n) space  2) rolling 1D row O(n) space  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: single rolling row. Time O(m*n), Space O(n). PRIMARY.
// dp[j] holds the answer for the cell above while it is being read and for the current cell after
// it is written, so `dp[j] = grid[i][j] + min(dp[j] /*up*/, dp[j-1] /*left*/)` needs no second row.
// Column 0 has no left neighbour, hence the separate first-column case.
class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> dp(n);
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (i == 0 && j == 0)      dp[j] = grid[0][0];
                else if (i == 0)           dp[j] = dp[j - 1] + grid[i][j];      // top row: only left
                else if (j == 0)           dp[j] = dp[j] + grid[i][j];          // left col: only up
                else                       dp[j] = min(dp[j], dp[j - 1]) + grid[i][j];
            }
        return dp[n - 1];
    }
};

// ===== Approach 1: full DP table. Time O(m*n), Space O(m*n).
// Same recurrence, written out. Greedy (always step toward the smaller neighbour) is the tempting
// wrong answer here: a cheap first step can lead into an expensive row.
class SolutionTable {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> dp(m, vector<int>(n));
        dp[0][0] = grid[0][0];
        for (int j = 1; j < n; ++j) dp[0][j] = dp[0][j - 1] + grid[0][j];
        for (int i = 1; i < m; ++i) dp[i][0] = dp[i - 1][0] + grid[i][0];
        for (int i = 1; i < m; ++i)
            for (int j = 1; j < n; ++j)
                dp[i][j] = min(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
        return dp[m - 1][n - 1];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> grid, int want) {
    assert(Solution().minPathSum(grid) == want);
    assert(SolutionTable().minPathSum(grid) == want);
}
int main() {
    check({{1, 3, 1}, {1, 5, 1}, {4, 2, 1}}, 7);                    // sample: 1->3->1->1->1
    check({{1, 2, 3}, {4, 5, 6}}, 12);                              // sample 2
    check({{5}}, 5);                                                // 1x1
    check({{1, 2, 3, 4}}, 10);                                      // single row
    check({{1}, {2}, {3}}, 6);                                      // single column
    check({{0, 0}, {0, 0}}, 0);                                     // zeros are legal values
    check({{1, 3, 3}, {2, 100, 100}}, 107);                         // greedy takes 2 over 3 and loses
    {                                                               // 200x200, the stated limit
        vector<vector<int>> g(200, vector<int>(200, 1));
        assert(Solution().minPathSum(g) == 399);                    // 200+200-1 cells of value 1
    }
    puts("minimum-path-sum: ok");
}
#endif
