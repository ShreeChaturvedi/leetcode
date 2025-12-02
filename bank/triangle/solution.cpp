// triangle | LC 120 | Medium | https://leetcode.com/problems/triangle/
// Approaches: 1) top-down DP, full table  2) bottom-up DP in one row, O(n) space  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: bottom-up DP over a single row. Time O(n^2), Space O(n). PRIMARY.
// Answers the follow-up. Walking upward removes the edge cases entirely: from row i, cell j
// can step to j or j+1 below, both of which always exist, so there is no boundary handling
// at all. Going downward instead forces special cases for j == 0 and j == i.
class Solution {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<int> dp(triangle.back());               // last row: cost is the cell itself
        for (int i = n - 2; i >= 0; --i)
            for (int j = 0; j <= i; ++j)
                dp[j] = triangle[i][j] + min(dp[j], dp[j + 1]);
        return dp[0];
    }
};

// ===== Approach 1: top-down DP, full table. Time O(n^2), Space O(n^2). Kept for the derivation.
// dp[i][j] = best path cost from the apex down to (i, j); the answer is the row minimum.
// Note the boundary work that the bottom-up version does not need.
class SolutionTopDown {
public:
    int minimumTotal(vector<vector<int>>& triangle) {
        int n = triangle.size();
        vector<vector<int>> dp(n);
        dp[0] = {triangle[0][0]};
        for (int i = 1; i < n; ++i) {
            dp[i].assign(i + 1, 0);
            for (int j = 0; j <= i; ++j) {
                int best;
                if (j == 0)            best = dp[i - 1][0];
                else if (j == i)       best = dp[i - 1][i - 1];
                else                   best = min(dp[i - 1][j - 1], dp[i - 1][j]);
                dp[i][j] = triangle[i][j] + best;
            }
        }
        return *min_element(dp[n - 1].begin(), dp[n - 1].end());
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<vector<int>> t{{2},{3,4},{6,5,7},{4,1,8,3}};
      assert(Solution().minimumTotal(t) == 11);
      assert(SolutionTopDown().minimumTotal(t) == 11); }
    // single row
    { vector<vector<int>> t{{-10}};
      assert(Solution().minimumTotal(t) == -10);
      assert(SolutionTopDown().minimumTotal(t) == -10); }
    // the greedy trap: taking the smaller next cell (1) leads to 100, the answer is 1+2+3
    { vector<vector<int>> t{{1},{2,3},{100,100,4}};
      assert(Solution().minimumTotal(t) == 8);
      assert(SolutionTopDown().minimumTotal(t) == 8); }
    // all negative, so the best path is the most negative one, not an early exit
    { vector<vector<int>> t{{-1},{-2,-3},{-4,-5,-6}};
      assert(Solution().minimumTotal(t) == -10);
      assert(SolutionTopDown().minimumTotal(t) == -10); }
    // n at the stated limit with the most negative allowed value: 200 * -10^4 = -2e6, fits in int
    { int n = 200;
      vector<vector<int>> t(n);
      for (int i = 0; i < n; ++i) t[i].assign(i + 1, -10000);
      assert(Solution().minimumTotal(t) == -2000000);
      assert(SolutionTopDown().minimumTotal(t) == -2000000); }
    // random triangles: the O(n) space version must agree with the full table
    { mt19937 rng(120);
      for (int trial = 0; trial < 50; ++trial) {
          int n = 1 + rng() % 12;
          vector<vector<int>> t(n);
          for (int i = 0; i < n; ++i) {
              t[i].resize(i + 1);
              for (int j = 0; j <= i; ++j) t[i][j] = (int)(rng() % 20001) - 10000;
          }
          assert(Solution().minimumTotal(t) == SolutionTopDown().minimumTotal(t));
      } }
    puts("triangle: ok");
}
#endif
