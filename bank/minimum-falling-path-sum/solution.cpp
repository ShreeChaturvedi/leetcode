// minimum-falling-path-sum | LC 931 | Medium | https://leetcode.com/problems/minimum-falling-path-sum/
// Approaches: 1) row-by-row DP with a rolling array O(n^2) time O(n) space  <- primary
//             2) plain recursion over all 3^(n-1) paths, the definition
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: DP over rows, one row of state. Time O(n^2), Space O(n). PRIMARY.
// best[c] = cheapest path ending at (row, c). A path reaching (r, c) came from (r-1, c-1), (r-1, c)
// or (r-1, c+1), so best only ever reads the previous row and the array can roll. The two traps are
// the column edges: c = 0 has no c-1 and c = n-1 has no c+1, and reading past them is the usual
// wrong answer here. Answer is the min over the last row, since a path may end in any column.
// Values are in [-100, 100] with n <= 100, so a path sums to at most 10^4 in magnitude; int is fine
// and no INT_MAX sentinel is needed because every column is reachable.
class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        vector<int> best = matrix[0];                        // row 0: the cell itself
        for (int r = 1; r < n; ++r) {
            vector<int> cur(n);
            for (int c = 0; c < n; ++c) {
                int from = best[c];
                if (c > 0)     from = min(from, best[c - 1]);
                if (c + 1 < n) from = min(from, best[c + 1]);
                cur[c] = matrix[r][c] + from;
            }
            best.swap(cur);
        }
        return *min_element(best.begin(), best.end());
    }
};

// ===== Approach 2: recurse down every path. Time O(3^n), Space O(n) stack.
// The literal definition, and the derivation for the DP: the recursion re-solves the same
// (row, col) subproblem from many different prefixes, and memoizing that pair is exactly the table
// above. Unusable past n ~ 15, so the tests only cross-check it on small matrices.
class SolutionBrute {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size(), best = INT_MAX;
        for (int c = 0; c < n; ++c) best = min(best, go(matrix, 0, c));
        return best;
    }

private:
    int go(const vector<vector<int>>& m, int r, int c) {
        int n = m.size();
        if (r == n - 1) return m[r][c];
        int nxt = INT_MAX;
        for (int d = -1; d <= 1; ++d)
            if (c + d >= 0 && c + d < n) nxt = min(nxt, go(m, r + 1, c + d));
        return m[r][c] + nxt;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<vector<int>> m{{2,1,3},{6,5,4},{7,8,9}}; assert(Solution().minFallingPathSum(m) == 13); }  // sample 1
    { vector<vector<int>> m{{-19,57},{-40,-5}};       assert(Solution().minFallingPathSum(m) == -59); } // sample 2
    { vector<vector<int>> m{{-48}};                   assert(Solution().minFallingPathSum(m) == -48); } // n = 1
    { vector<vector<int>> m{{100,100,100},{100,100,100},{100,100,100}}; assert(Solution().minFallingPathSum(m) == 300); } // all same
    {   // the cheap path must move diagonally; staying in one column is a trap
        vector<vector<int>> m{{1,99,99},{99,1,99},{99,99,1}};
        assert(Solution().minFallingPathSum(m) == 3);
        vector<vector<int>> m2{{99,99,1},{99,1,99},{1,99,99}};
        assert(Solution().minFallingPathSum(m2) == 3);
    }
    {   // edge columns: the answer lives at c = 0 and at c = n-1, so neither may be clipped
        vector<vector<int>> m{{-100,50,50},{-100,50,50},{-100,50,50}};
        assert(Solution().minFallingPathSum(m) == -300);
        vector<vector<int>> m2{{50,50,-100},{50,50,-100},{50,50,-100}};
        assert(Solution().minFallingPathSum(m2) == -300);
    }
    {   // cross-check the DP against the exhaustive recursion on random small matrices
        mt19937 rng(931);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + rng() % 6;
            vector<vector<int>> m(n, vector<int>(n));
            for (auto& row : m) for (int& x : row) x = (int)(rng() % 201) - 100;
            assert(Solution().minFallingPathSum(m) == SolutionBrute().minFallingPathSum(m));
        }
    }
    {   // n at the stated limit with the extreme values: 100 rows of -100 is the floor
        vector<vector<int>> m(100, vector<int>(100, -100));
        assert(Solution().minFallingPathSum(m) == -10000);
        vector<vector<int>> hi(100, vector<int>(100, 100));
        assert(Solution().minFallingPathSum(hi) == 10000);
    }
    puts("minimum-falling-path-sum: ok");
}
#endif
