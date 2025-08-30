// search-a-2d-matrix | LC 74 | Medium | https://leetcode.com/problems/search-a-2d-matrix/
// Approaches: 1) one binary search over the flattened matrix O(log(m*n)) <- primary
//             2) row binary search then column binary search  3) staircase from the top-right O(m+n)
// The constraint that makes this Easy-in-disguise: the first integer of each row is greater than the
// last integer of the previous row. Read row by row, the matrix is one sorted array. LC 240
// (Search a 2D Matrix II) drops that and only approach 3 survives.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search the virtual flat array. Time O(log(m*n)), Space O(1). PRIMARY.
// Index k in [0, m*n) maps to (k / n, k % n). No flattened copy is built; the division does it.
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();
        int lo = 0, hi = m * n;                          // m*n <= 100 * 100, no overflow
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            int v = matrix[mid / n][mid % n];
            if (v == target) return true;
            if (v < target) lo = mid + 1;
            else hi = mid;
        }
        return false;
    }
};

// ===== Approach 2: two binary searches. Time O(log m + log n), Space O(1).
// Same complexity as approach 1 (log m + log n == log(m*n)), more code. First find the only row that
// could contain target: the last row whose first element is <= target. Then search that row.
class SolutionTwoPass {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();
        int lo = 0, hi = m - 1, row = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (matrix[mid][0] <= target) { row = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        if (row < 0) return false;                       // target is below matrix[0][0]
        lo = 0, hi = n - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (matrix[row][mid] == target) return true;
            if (matrix[row][mid] < target) lo = mid + 1;
            else hi = mid - 1;
        }
        return false;
    }
};

// ===== Approach 3: staircase from the top-right. Time O(m + n), Space O(1).
// Slower here, but it only needs rows sorted left to right and columns sorted top to bottom, so it
// is the one that carries over to LC 240. At the top-right corner, everything left is smaller and
// everything below is larger, so each comparison eliminates a whole row or a whole column.
class SolutionStaircase {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int r = 0, c = (int)matrix[0].size() - 1;
        while (r < (int)matrix.size() && c >= 0) {
            if (matrix[r][c] == target) return true;
            if (matrix[r][c] > target) --c;              // this whole column is too big
            else ++r;                                    // this whole row is too small
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> m, int target, bool want) {
    assert(Solution().searchMatrix(m, target) == want);
    assert(SolutionTwoPass().searchMatrix(m, target) == want);
    assert(SolutionStaircase().searchMatrix(m, target) == want);
}
int main() {
    vector<vector<int>> a{{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
    check(a, 3, true);                                   // sample 1
    check(a, 13, false);                                 // sample 2: falls between two rows
    check(a, 1, true);                                   // first cell
    check(a, 60, true);                                  // last cell
    check(a, 0, false);                                  // below everything
    check(a, 61, false);                                 // above everything
    check(a, 10, true);                                  // first cell of an interior row
    check(a, 20, true);                                  // last cell of an interior row
    check({{1}}, 1, true);                               // 1x1 hit
    check({{1}}, 2, false);                              // 1x1 miss
    check({{1, 2, 3}}, 2, true);                         // single row
    check({{1}, {3}, {5}}, 3, true);                     // single column
    check({{-10000, -1}, {0, 10000}}, -10000, true);     // boundary values from the constraints
    check({{-10000, -1}, {0, 10000}}, 10000, true);
    {                                                    // large: 100 x 100 at the stated limit
        int m = 100, n = 100;
        vector<vector<int>> big(m, vector<int>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) big[i][j] = 2 * (i * n + j);
        for (int k = 0; k < m * n; ++k) {
            assert(Solution().searchMatrix(big, 2 * k));         // every value present
            assert(!Solution().searchMatrix(big, 2 * k + 1));    // every gap absent
        }
        assert(!Solution().searchMatrix(big, -1));
    }
    puts("search-a-2d-matrix: ok");
}
#endif
