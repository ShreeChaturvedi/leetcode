// set-matrix-zeroes | LC 73 | Medium | https://leetcode.com/problems/set-matrix-zeroes/
// Approaches: 1) row/col flag sets O(m+n) space  2) first row and column as the flags, O(1) <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: use row 0 and column 0 as the marker arrays. Time O(m*n), Space O(1). PRIMARY.
// The trap: zeroing as you scan cascades, so you must record first and write second. Approach 1
// records into two side arrays; this one stores the same bits inside the matrix. Cell (i, j) == 0
// writes a 0 into (i, 0) and (0, j). Those two lines overlap at (0, 0), so one extra scalar
// `col0` carries "column 0 itself must be zeroed" and (0, 0) is left to mean row 0.
// Write phase runs bottom-right to top-left so the markers are still intact when they are read.
class Solution {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        bool col0 = false;
        for (int i = 0; i < m; ++i) {                         // mark
            if (matrix[i][0] == 0) col0 = true;
            for (int j = 1; j < n; ++j)
                if (matrix[i][j] == 0) matrix[i][0] = matrix[0][j] = 0;
        }
        for (int i = m - 1; i >= 0; --i) {                    // write, backwards
            for (int j = n - 1; j >= 1; --j)
                if (matrix[i][0] == 0 || matrix[0][j] == 0) matrix[i][j] = 0;
            if (col0) matrix[i][0] = 0;
        }
    }
};

// ===== Approach 1: remember which rows and columns to clear. Time O(m*n), Space O(m+n).
// The honest first answer, and the one to write if you are asked for it under time pressure.
class SolutionFlags {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<char> row(m, 0), col(n, 0);
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                if (matrix[i][j] == 0) row[i] = col[j] = 1;
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                if (row[i] || col[j]) matrix[i][j] = 0;
    }
};

#ifndef LEETCODE_SUBMIT
using Mat = vector<vector<int>>;

static void check(Mat in, Mat want) {
    Mat a = in, b = in;
    Solution().setZeroes(a);
    SolutionFlags().setZeroes(b);
    assert(a == want);
    assert(b == want);
}

int main() {
    check({{1, 1, 1}, {1, 0, 1}, {1, 1, 1}},                  // sample 1
          {{1, 0, 1}, {0, 0, 0}, {1, 0, 1}});
    check({{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}},         // sample 2, zeros in row 0
          {{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}});
    check({{1}}, {{1}});                                      // 1x1, no zero
    check({{0}}, {{0}});                                      // 1x1, zero
    check({{1, 0, 3}}, {{0, 0, 0}});                          // single row
    check({{1}, {0}, {3}}, {{0}, {0}, {0}});                  // single column
    check({{0, 0}, {0, 0}}, {{0, 0}, {0, 0}});                // already all zeros
    check({{1, 2}, {3, 4}}, {{1, 2}, {3, 4}});                // no zero at all
    check({{5, 0}, {0, 5}}, {{0, 0}, {0, 0}});                // zeros only in the marker lines
    check({{INT_MIN, 1}, {2, 0}},                             // sentinel-value hacks die here:
          {{INT_MIN, 0}, {0, 0}});                            // every int is a legal cell value
    {                                                         // randomized: O(1) space == O(m+n)
        mt19937 rng(48);
        for (int t = 0; t < 300; ++t) {
            int m = 1 + rng() % 8, n = 1 + rng() % 8;
            Mat in(m, vector<int>(n));
            for (auto& row : in)
                for (auto& x : row) x = (rng() % 4 == 0) ? 0 : (int)(rng() % 100) + 1;
            Mat a = in, b = in;
            Solution().setZeroes(a);
            SolutionFlags().setZeroes(b);
            assert(a == b);
        }
    }
    puts("set-matrix-zeroes: ok");
}
#endif
