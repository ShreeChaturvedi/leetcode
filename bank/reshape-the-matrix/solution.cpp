// reshape-the-matrix | LC 566 | Easy | https://leetcode.com/problems/reshape-the-matrix/
// Approaches: 1) single index / divmod O(m*n) <- primary  2) rolling row+col cursor O(m*n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: treat both matrices as one flat array. Time O(m*n), Space O(r*c) for the output.
// PRIMARY.
// mat[i][j] is flat position i*n + j, and flat position p is out[p / c][p % c]. Row-major traversal
// order is preserved for free because both mappings are row-major; the reshape is nothing but a
// change of the divisor.
// The gate is r * c == m * n. Not r * c >= m * n, not "r <= m", and it must return the ORIGINAL
// matrix (not an empty one, not a partial fill) when it fails. r, c <= 300 and m, n <= 100, so
// r * c <= 90000 and m * n <= 10000: both fit in int, no overflow guard needed.
// Note r * c == m * n is also true for the identity reshape (r == m, c == n); that is legal and
// must go down the copy path, which happens to produce the same matrix anyway.
class Solution {
public:
    vector<vector<int>> matrixReshape(vector<vector<int>>& mat, int r, int c) {
        int m = mat.size(), n = mat[0].size();
        if (m * n != r * c) return mat;                 // illegal reshape: hand back the original
        vector<vector<int>> out(r, vector<int>(c));
        for (int p = 0; p < m * n; ++p)
            out[p / c][p % c] = mat[p / n][p % n];
        return out;
    }
};

// ===== Approach 2: rolling cursor. Time O(m*n), Space O(r*c). Same traversal without any division,
// which is what you write when the divmod mapping has not clicked yet: walk the source in order and
// advance a (row, col) cursor over the destination, wrapping the column.
class SolutionCursor {
public:
    vector<vector<int>> matrixReshape(vector<vector<int>>& mat, int r, int c) {
        int m = mat.size(), n = mat[0].size();
        if (m * n != r * c) return mat;
        vector<vector<int>> out(r, vector<int>(c));
        int row = 0, col = 0;
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                out[row][col] = mat[i][j];
                if (++col == c) { col = 0; ++row; }
            }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> mat, int r, int c, vector<vector<int>> want) {
    assert(Solution().matrixReshape(mat, r, c) == want);
    assert(SolutionCursor().matrixReshape(mat, r, c) == want);
}
int main() {
    check({{1, 2}, {3, 4}}, 1, 4, {{1, 2, 3, 4}});             // sample 1
    check({{1, 2}, {3, 4}}, 2, 4, {{1, 2}, {3, 4}});           // sample 2: 8 != 4, return the original
    check({{1, 2, 3, 4}}, 2, 2, {{1, 2}, {3, 4}});             // widen -> tall, the reverse direction
    check({{1, 2}, {3, 4}}, 4, 1, {{1}, {2}, {3}, {4}});       // to a single column
    check({{1, 2}, {3, 4}}, 2, 2, {{1, 2}, {3, 4}});           // identity reshape is legal
    check({{5}}, 1, 1, {{5}});                                 // 1x1, the stated minimum
    check({{5}}, 1, 2, {{5}});                                 // 1 != 2, original back
    check({{-1000, 1000}, {0, -7}}, 4, 1,                      // stated value range, negatives kept
          {{-1000}, {1000}, {0}, {-7}});
    check({{1, 2, 3}, {4, 5, 6}}, 3, 2, {{1, 2}, {3, 4}, {5, 6}});  // 2x3 -> 3x2 is NOT a transpose:
                                                               // the transpose is {{1,4},{2,5},{3,6}},
                                                               // which is the classic wrong answer.
    {                                                          // r * c == m * n but r * c does not
        check({{1, 2, 3, 4, 5, 6}}, 6, 1,                      // divide evenly by either dimension
              {{1}, {2}, {3}, {4}, {5}, {6}});
    }
    {                                                          // stated limits: 100x100 -> 1x10000,
        vector<vector<int>> big(100, vector<int>(100));        // and the row-major order must hold
        for (int i = 0; i < 100; ++i)
            for (int j = 0; j < 100; ++j) big[i][j] = i * 100 + j;
        auto got = Solution().matrixReshape(big, 1, 10000);
        assert(got.size() == 1 && got[0].size() == 10000);
        for (int p = 0; p < 10000; ++p) assert(got[0][p] == p);
        auto got2 = Solution().matrixReshape(big, 10000, 1);   // r = 10000 exceeds the stated r <= 300
        assert(got2.size() == 10000 && got2[9999][0] == 9999); // but the code has no such assumption
        auto same = Solution().matrixReshape(big, 300, 300);   // 90000 != 10000: original back
        assert(same == big);
    }
    puts("reshape-the-matrix: ok");
}
#endif
