// search-a-2d-matrix-ii | LC 240 | Medium | https://leetcode.com/problems/search-a-2d-matrix-ii/
// Approaches: 1) binary search each row O(m log n)  2) staircase from the top-right O(m + n)  <- primary
// Rows increase left to right and columns increase top to bottom, but rows do NOT continue into
// each other (that is LC 74). So the matrix is not one sorted array and a single binary search
// over m*n is wrong here.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: staircase search. Time O(m + n), Space O(1). PRIMARY.
// Start at the top-right corner, the only cell that is simultaneously the max of its row and the
// min of its column. Every comparison then eliminates a whole row or a whole column:
//   cur > target -> the entire column is too big, move left.
//   cur < target -> the entire row is too small, move down.
// Bottom-left works identically. The other two corners give no information.
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = (int)matrix.size();
        if (m == 0) return false;
        int n = (int)matrix[0].size();
        int r = 0, c = n - 1;
        while (r < m && c >= 0) {
            if (matrix[r][c] == target) return true;
            if (matrix[r][c] > target) --c;
            else ++r;
        }
        return false;
    }
};

// ===== Approach 1: binary search every row. Time O(m log n), Space O(1).
// The natural first answer, and fine at m, n <= 300. It is beaten because it re-searches rows the
// staircase would have skipped entirely.
class SolutionRowBinary {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        for (auto& row : matrix) {
            if (row.empty() || row.front() > target || row.back() < target) continue;
            if (binary_search(row.begin(), row.end(), target)) return true;
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> m, int target, bool want) {
    assert(Solution().searchMatrix(m, target) == want);
    assert(SolutionRowBinary().searchMatrix(m, target) == want);
}
int main() {
    vector<vector<int>> sample{{1, 4, 7, 11, 15}, {2, 5, 8, 12, 19}, {3, 6, 9, 16, 22},
                               {10, 13, 14, 17, 24}, {18, 21, 23, 26, 30}};
    check(sample, 5, true);                       // sample 1
    check(sample, 20, false);                     // sample 2
    check(sample, 1, true);                       // top-left corner
    check(sample, 30, true);                      // bottom-right corner
    check(sample, 15, true);                      // the start cell of the staircase
    check(sample, 18, true);                      // bottom-left corner
    check(sample, 0, false);                      // below every value
    check(sample, 31, false);                     // above every value
    check({{1}}, 1, true);                        // 1x1 hit
    check({{1}}, 2, false);                       // 1x1 miss
    check({{1, 3, 5}}, 3, true);                  // single row
    check({{1}, {3}, {5}}, 4, false);             // single column, miss between values
    check({{-5, -1}, {-3, 0}}, -3, true);         // negatives
    check({{-1000000000, 0}, {0, 1000000000}}, 1000000000, true);   // value bounds
    check({{1, 2}, {1, 2}}, 2, true);             // duplicates across rows are allowed
    {                                             // 300x300 (the stated max): every value present
        int n = 300;
        vector<vector<int>> big(n, vector<int>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) big[i][j] = i * n + j;   // sorted both ways
        for (int v : {0, 1, n * n / 2, n * n - 1}) assert(Solution().searchMatrix(big, v));
        assert(!Solution().searchMatrix(big, n * n));
        assert(!Solution().searchMatrix(big, -1));
    }
    puts("search-a-2d-matrix-ii: ok");
}
#endif
