// count-square-submatrices-with-all-ones | LC 1277 | Medium | https://leetcode.com/problems/count-square-submatrices-with-all-ones/
// Approaches: 1) rolling-row DP on the bottom-right corner, O(mn) time O(n) space  <- primary
//             2) the same DP with a full 2D table, where the recurrence is readable
//             3) 2D prefix sums over every (corner, side) pair, O(mn * min(m,n)), the hint's approach
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: rolling-row DP. Time O(mn), Space O(n). PRIMARY.
// Identical recurrence to maximal-square (LC 221), which is already in the bank:
//
//     dp[i][j] = side of the largest all-ones square whose BOTTOM-RIGHT corner is (i,j)
//              = matrix[i][j] == 0 ? 0 : 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])
//
// The whole problem is what you do with that table. maximal-square returns max(dp)^2. Here the answer
// is sum(dp), because dp[i][j] does not merely name the biggest square ending at (i,j), it COUNTS the
// squares ending there: if a square of side s fits with its corner at (i,j), then so does one of side
// s-1, s-2, ..., 1, each of them the unique square of that side with that corner. So exactly dp[i][j]
// squares end at (i,j), every square in the matrix ends at exactly one cell, and the sum is the total
// with no double counting. Same DP, max versus sum.
//
// min and not max, and the diagonal term is not redundant: a square of side s ending at (i,j) contains
// a square of side s-1 ending at each of the three neighbours, so all three must independently support
// s-1 and the weakest binds. The up and left neighbours can both be large while the block between them
// has a hole, and only dp[i-1][j-1] sees that hole. See SolutionNoDiagWRONG.
//
// Only the row above is ever read, so one array plus a saved scalar for the diagonal replaces the
// table. dp is sized n+1 with a permanent zero at index 0, which removes the column-0 special case.
// Max possible answer is a 300x300 of all ones = sum of t^2 for t in 1..300 = 9,045,050, so int is fine.
class Solution {
public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<int> dp(n + 1, 0);
        int total = 0;
        for (int i = 0; i < m; ++i) {
            int diag = 0;                                       // dp[i-1][j-1], saved before it is clobbered
            for (int j = 1; j <= n; ++j) {
                int above = dp[j];                              // still the previous row at this point
                dp[j] = matrix[i][j - 1] ? 1 + min({above, dp[j - 1], diag}) : 0;
                total += dp[j];
                diag = above;                                   // the diagonal for the next column
            }
        }
        return total;
    }
};

// ===== Approach 2: the same DP with a full table. Time O(mn), Space O(mn).
// Kept because the recurrence reads cleanly without the rolling-index bookkeeping. The padding row and
// column of zeros make the base case vanish.
class SolutionDP2D {
public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));   // row 0 and column 0 are sentinels
        int total = 0;
        for (int i = 1; i <= m; ++i)
            for (int j = 1; j <= n; ++j)
                if (matrix[i - 1][j - 1]) {
                    dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
                    total += dp[i][j];
                }
        return total;
    }
};

// ===== Approach 3: 2D prefix sums, every corner and every side. Time O(mn * min(m,n)), Space O(mn).
// This is what the official hints describe, and it is the honest starting point: a square of side s
// with bottom-right (i,j) is all ones exactly when its cells sum to s*s. Kept as the independent
// cross-check for the DP, since the two share no logic.
class SolutionPrefix {
public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<int>> pre(m + 1, vector<int>(n + 1, 0)); // pre[i][j] = sum of the i x j block at (0,0)
        for (int i = 1; i <= m; ++i)
            for (int j = 1; j <= n; ++j)
                pre[i][j] = matrix[i - 1][j - 1] + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];
        int total = 0;
        for (int i = 1; i <= m; ++i)
            for (int j = 1; j <= n; ++j)
                for (int s = 1; s <= min(i, j); ++s) {
                    int r = i - s, c = j - s;                  // top-left of the candidate square
                    int sum = pre[i][j] - pre[r][j] - pre[i][c] + pre[r][c];
                    if (sum == s * s) ++total; else break;     // if side s fails, so does every larger s
                }
        return total;
    }
};

// ===== WRONG: the recurrence without the diagonal term, 1 + min(up, left).
// A natural thing to write, and it is wrong in a direction that inflates the count: it certifies a
// square of side s from two arms alone, never checking the interior block they straddle. Sample 1
// already separates it (16 against the correct 15), so no input has to be constructed. Sample 2 does
// not: it returns 7 there, the right answer, which is the usual reason this bug survives a spot check.
// Both facts are asserted below.
class SolutionNoDiagWRONG {
public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        int total = 0;
        for (int i = 1; i <= m; ++i)
            for (int j = 1; j <= n; ++j)
                if (matrix[i - 1][j - 1]) {
                    dp[i][j] = 1 + min(dp[i - 1][j], dp[i][j - 1]);
                    total += dp[i][j];
                }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: 10 of side 1, 4 of side 2, 1 of side 3
        vector<vector<int>> a{{0, 1, 1, 1}, {1, 1, 1, 1}, {0, 1, 1, 1}};
        assert(Solution().countSquares(a) == 15);
    }
    {   // sample 2: 6 of side 1, 1 of side 2
        vector<vector<int>> a{{1, 0, 1}, {1, 1, 0}, {1, 1, 0}};
        assert(Solution().countSquares(a) == 7);
    }
    {   // the no-diagonal recurrence: sample 1 separates it, sample 2 does not
        vector<vector<int>> a{{0, 1, 1, 1}, {1, 1, 1, 1}, {0, 1, 1, 1}};
        assert(SolutionNoDiagWRONG().countSquares(a) == 16);      // one square too many
        vector<vector<int>> b{{1, 0, 1}, {1, 1, 0}, {1, 1, 0}};
        assert(SolutionNoDiagWRONG().countSquares(b) == 7);       // agrees with the right answer here
    }
    {   // the smallest grids allowed by 1 <= m, n
        vector<vector<int>> z{{0}};
        assert(Solution().countSquares(z) == 0);
        vector<vector<int>> o{{1}};
        assert(Solution().countSquares(o) == 1);
    }
    {   // a single row and a single column: no square can exceed side 1, so the answer is the ones count
        vector<vector<int>> r{{1, 1, 0, 1, 1, 1}};
        assert(Solution().countSquares(r) == 5);
        vector<vector<int>> c{{1}, {1}, {0}, {1}};
        assert(Solution().countSquares(c) == 3);
    }
    {   // all zeros, and the degenerate hole that only the diagonal term catches
        vector<vector<int>> z(4, vector<int>(4, 0));
        assert(Solution().countSquares(z) == 0);
        vector<vector<int>> hole{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};   // 8 ones, no square of side 2
        assert(Solution().countSquares(hole) == 8);
        assert(SolutionNoDiagWRONG().countSquares(hole) == 9);       // claims a side-2 square over the hole
    }
    {   // the stated limit, all ones: sum of t^2 for t in 1..300, which still fits in an int
        vector<vector<int>> big(300, vector<int>(300, 1));
        assert(Solution().countSquares(big) == 9045050);
        assert(SolutionDP2D().countSquares(big) == 9045050);
    }
    {   // the three approaches agree on randoms, including sparse and dense matrices
        mt19937 rng(1277);
        for (int trial = 0; trial < 150; ++trial) {
            int m = 1 + rng() % 9, n = 1 + rng() % 9;
            int density = 1 + rng() % 9;                          // ones with probability density/10
            vector<vector<int>> g(m, vector<int>(n));
            for (auto& row : g) for (int& v : row) v = (int)(rng() % 10) < density;
            int a = Solution().countSquares(g);
            assert(a == SolutionDP2D().countSquares(g));
            assert(a == SolutionPrefix().countSquares(g));
        }
    }
    puts("count-square-submatrices-with-all-ones: ok");
}
#endif
