// unique-paths | LC 62 | Medium | https://leetcode.com/problems/unique-paths/
// Approaches: 1) 2-D DP O(m*n) time O(m*n) space  2) 1-D rolling row O(m*n) time O(n) space <- primary
//             3) combinatorics C(m+n-2, m-1) O(min(m,n))
// C++ only: Python would tempt you into math.comb, which hides the whole point of approach 3.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: rolling 1-D row. Time O(m*n), Space O(n). PRIMARY.
// dp[j] after processing row i = paths to cell (i, j). The recurrence
// dp[i][j] = dp[i-1][j] + dp[i][j-1] only ever reads the row above and the cell to the left,
// so one array suffices: when you write dp[j] in place, dp[j] still holds the row above
// (the "from above" term) and dp[j-1] already holds this row (the "from the left" term).
// Row 0 is all 1s: exactly one way to walk straight right.
class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<int> dp(n, 1);
        for (int i = 1; i < m; ++i)
            for (int j = 1; j < n; ++j)
                dp[j] += dp[j - 1];
        return dp[n - 1];
    }
};

// ===== Approach 1: full 2-D table. Time O(m*n), Space O(m*n).
// The version to write on the whiteboard first. Column 0 and row 0 are 1 (one straight path),
// every interior cell is the sum of its up and left neighbours.
class SolutionDP2D {
public:
    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m, vector<int>(n, 1));
        for (int i = 1; i < m; ++i)
            for (int j = 1; j < n; ++j)
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
        return dp[m - 1][n - 1];
    }
};

// ===== Approach 3: combinatorics. Time O(min(m,n)), Space O(1).
// Every path is exactly (m-1) downs and (n-1) rights in some order, so the count is
// C(m+n-2, m-1): choose which of the m+n-2 moves are the downs.
// Computed as a running product with an exact division at each step: after multiplying by
// (n-1+i) the partial product is C(n-1+i, i), which is an integer, so i divides it exactly.
// __int128 keeps the intermediate safe; the answer itself is capped at 2e9 by the problem
// but C(198,99) would overflow anything smaller if the caps were removed.
class SolutionMath {
public:
    int uniquePaths(int m, int n) {
        if (m > n) swap(m, n);                       // iterate min(m,n)-1 times
        __int128 result = 1;
        for (int i = 1; i <= m - 1; ++i) {
            result *= (n - 1 + i);
            result /= i;                             // exact: partial product is C(n-1+i, i)
        }
        return (int)result;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int m, int n, int want) {
    assert(Solution().uniquePaths(m, n) == want);
    assert(SolutionDP2D().uniquePaths(m, n) == want);
    assert(SolutionMath().uniquePaths(m, n) == want);
}
int main() {
    check(3, 7, 28);                    // sample 1
    check(3, 2, 3);                     // sample 2
    check(1, 1, 1);                     // the 1x1 grid: already at the goal
    check(1, 100, 1);                   // single row: one straight path
    check(100, 1, 1);                   // single column
    check(2, 2, 2);                     // smallest branching grid
    check(7, 3, 28);                    // symmetric in m and n
    check(10, 10, 48620);               // C(18,9)
    check(3, 3, 6);                     // C(4,2)
    check(23, 12, 193536720);           // large but still < 2^31; exercises the __int128 path
    {                                   // m = n = 100 is the stated limit. C(198,99) overflows
        assert(Solution().uniquePaths(51, 5) == SolutionDP2D().uniquePaths(51, 5));  // int, so only
        assert(Solution().uniquePaths(51, 5) == SolutionMath().uniquePaths(51, 5));  // check that the
        assert(Solution().uniquePaths(100, 2) == 100);                               // three agree on
        assert(Solution().uniquePaths(2, 100) == 100);                               // in-range inputs
    }
    puts("unique-paths: ok");
}
#endif
