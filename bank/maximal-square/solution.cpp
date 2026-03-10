// maximal-square | LC 221 | Medium | https://leetcode.com/problems/maximal-square/
// Approaches: 1) DP on the bottom-right corner, one rolling row O(mn) time O(n) space  <- primary
//             2) the same DP with a full 2D table, which is where the recurrence is readable
//             3) prefix-sum brute force over every (corner, side) pair, O(mn * min(m,n))
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: rolling-row DP. Time O(mn), Space O(n). PRIMARY.
// dp[i][j] = the side of the largest all-ones square whose BOTTOM-RIGHT corner is (i,j). If the cell
// is '0' that is 0; otherwise
//
//     dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])
//
// Why min and not max: a square of side s ending at (i,j) contains, as sub-squares, a square of side
// s-1 ending at each of those three neighbours. So all three must independently support s-1, and the
// weakest of them is the binding constraint. Taking max would claim a square that one of the three
// directions cannot actually cover. The diagonal term is not redundant either: the up and left
// neighbours can both be large while the block between them has a hole, and only dp[i-1][j-1] sees it.
//
// The 2D table is never needed all at once, since a cell reads only the row above. One array plus a
// single saved scalar for the diagonal is enough. dp is sized n+1 with a zero at index 0 so column 0
// needs no special case; the row above row 0 is the initial all-zero array. Return the AREA, side^2.
class Solution {
public:
    int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<int> dp(n + 1, 0);
        int best = 0;
        for (int i = 0; i < m; ++i) {
            int diag = 0;                                      // dp[i-1][j-1], saved before it is clobbered
            for (int j = 1; j <= n; ++j) {
                int above = dp[j];                             // still the previous row here
                if (matrix[i][j - 1] == '1') {
                    dp[j] = 1 + min({above, dp[j - 1], diag}); // dp[j-1] is already this row: the left one
                    best = max(best, dp[j]);
                } else {
                    dp[j] = 0;
                }
                diag = above;                                  // becomes the diagonal for the next column
            }
        }
        return best * best;
    }
};

// ===== Approach 2: the same DP with a full table. Time O(mn), Space O(mn).
// Kept because the recurrence is legible without the index bookkeeping, and the padding row/column
// makes the base case disappear.
class SolutionDP2D {
public:
    int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0)); // row 0 and column 0 are the sentinel zeros
        int best = 0;
        for (int i = 1; i <= m; ++i)
            for (int j = 1; j <= n; ++j)
                if (matrix[i - 1][j - 1] == '1') {
                    dp[i][j] = 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
                    best = max(best, dp[i][j]);
                }
        return best * best;
    }
};

// ===== Approach 3: brute force over every square, O(1) per square via a 2D prefix sum.
// Time O(mn * min(m,n)), Space O(mn). Kept as the independent reference the DP is tested against:
// a square of side s at (r,c) is all ones exactly when its rectangle sum equals s*s.
class SolutionBrute {
public:
    int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<int>> pre(m + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= m; ++i)
            for (int j = 1; j <= n; ++j)
                pre[i][j] = (matrix[i - 1][j - 1] == '1') + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1];
        auto rect = [&](int r1, int c1, int r2, int c2) {      // inclusive, 0-indexed
            return pre[r2 + 1][c2 + 1] - pre[r1][c2 + 1] - pre[r2 + 1][c1] + pre[r1][c1];
        };
        int best = 0;
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c)
                for (int s = best + 1; r + s <= m && c + s <= n; ++s)
                    if (rect(r, c, r + s - 1, c + s - 1) == s * s) best = s;
        return best * best;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<char>> grid(vector<string> rows) {
    vector<vector<char>> g;
    for (auto& r : rows) g.push_back(vector<char>(r.begin(), r.end()));
    return g;
}
static void check(vector<string> rows, int want) {
    auto g = grid(rows);
    assert(Solution().maximalSquare(g) == want);
    assert(SolutionDP2D().maximalSquare(g) == want);
    assert(SolutionBrute().maximalSquare(g) == want);
}
int main() {
    check({"10100", "10111", "11111", "10010"}, 4);            // sample 1: side 2 at rows 1-2, cols 2-3
    check({"01", "10"}, 1);                                    // sample 2: no 2x2 anywhere
    check({"0"}, 0);                                           // sample 3: the all-zero degenerate case
    check({"1"}, 1);                                           // 1x1 of ones
    check({"1111"}, 1);                                        // a single row can never beat side 1
    check({"1", "1", "1"}, 1);                                 // same for a single column
    check({"11", "11"}, 4);                                    // exactly a 2x2
    check({"111", "111", "111"}, 9);                           // full 3x3
    check({"111", "101", "111"}, 1);                           // a hole in the middle: only the diagonal
                                                               // term catches this, up/left both look fine
    check({"0000", "0000"}, 0);                                // all zeros, larger
    check({"1101", "1111", "1111", "0111"}, 9);                // the best square is not at a corner
    {   // stress at the stated limit: 300x300 all ones, answer 90000. The brute force is
        // 300*300*300 prefix-sum probes at worst, still fine, so all three run.
        vector<vector<char>> g(300, vector<char>(300, '1'));
        assert(Solution().maximalSquare(g) == 90000);
        assert(SolutionDP2D().maximalSquare(g) == 90000);
        assert(SolutionBrute().maximalSquare(g) == 90000);
        g[150][150] = '0';                                     // one hole splits it into 150-side pieces
        assert(Solution().maximalSquare(g) == 150 * 150);
        assert(SolutionBrute().maximalSquare(g) == 150 * 150);
    }
    {   // randomized cross-check of the DP against the prefix-sum reference
        mt19937 rng(20260727);
        for (int t = 0; t < 400; ++t) {
            int m = 1 + rng() % 8, n = 1 + rng() % 8;
            vector<vector<char>> g(m, vector<char>(n));
            for (auto& row : g) for (auto& c : row) c = (rng() % 100 < 65) ? '1' : '0';
            int want = SolutionBrute().maximalSquare(g);
            assert(Solution().maximalSquare(g) == want);
            assert(SolutionDP2D().maximalSquare(g) == want);
        }
    }
    puts("maximal-square: ok");
}
#endif
