// rotate-image | LC 48 | Medium | https://leetcode.com/problems/rotate-image/
// Approaches: 1) transpose then reverse each row  <- primary  2) four-way cycle, layer by layer
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: transpose, then reverse each row. Time O(n^2), Space O(1). PRIMARY.
// Clockwise 90 sends (r, c) -> (c, n-1-r). Split that into two involutions you can do in place:
//   transpose        (r, c) -> (c, r)          reflect across the main diagonal
//   reverse rows     (r, c) -> (r, n-1-c)      reflect across the vertical axis
// Compose them and you get (r, c) -> (c, n-1-r). Two reflections about axes 45 degrees apart
// equal a rotation by 90. Transpose only the strict upper triangle (j > i) or you swap twice
// and end up back where you started.
class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                swap(matrix[i][j], matrix[j][i]);
        for (auto& row : matrix) reverse(row.begin(), row.end());
    }
};

// ===== Approach 2: rotate each concentric ring four cells at a time. Time O(n^2), Space O(1).
// One pass instead of two, and it generalizes to counterclockwise by reversing the assignment
// chain. Layer `l` runs from index l to n-1-l; within it, offset i names the four cells that map
// onto each other. Save the top, then pull left -> top, bottom -> left, right -> bottom, saved -> right.
class SolutionCycle {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();
        for (int l = 0; l < n / 2; ++l) {
            int last = n - 1 - l;
            for (int i = l; i < last; ++i) {
                int off = i - l;
                int top = matrix[l][i];
                matrix[l][i] = matrix[last - off][l];
                matrix[last - off][l] = matrix[last][last - off];
                matrix[last][last - off] = matrix[i][last];
                matrix[i][last] = top;
            }
        }
    }
};

#ifndef LEETCODE_SUBMIT
using Mat = vector<vector<int>>;

static void check(Mat in, Mat want) {
    Mat a = in, b = in;
    Solution().rotate(a);
    SolutionCycle().rotate(b);
    assert(a == want);
    assert(b == want);
}

int main() {
    check({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}},                  // both approaches, sample 1
          {{7, 4, 1}, {8, 5, 2}, {9, 6, 3}});
    check({{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}},
          {{15, 13, 2, 5}, {14, 3, 4, 1}, {12, 6, 8, 9}, {16, 7, 10, 11}});
    check({{1}}, {{1}});
    check({{1, 2}, {3, 4}}, {{3, 1}, {4, 2}});
    {                                                         // sample 1
        Mat m{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
        Solution().rotate(m);
        assert((m == Mat{{7, 4, 1}, {8, 5, 2}, {9, 6, 3}}));
    }
    {                                                         // sample 2
        Mat m{{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}};
        Solution().rotate(m);
        assert((m == Mat{{15, 13, 2, 5}, {14, 3, 4, 1}, {12, 6, 8, 9}, {16, 7, 10, 11}}));
    }
    {                                                         // n = 1, nothing moves
        Mat m{{1}};
        Solution().rotate(m);
        assert((m == Mat{{1}}));
    }
    {                                                         // n = 2, the smallest real cycle
        Mat m{{1, 2}, {3, 4}};
        Solution().rotate(m);
        assert((m == Mat{{3, 1}, {4, 2}}));
    }
    {                                                         // four rotations are the identity,
        Mat m(20, vector<int>(20)), orig;                     // n = 20 is the stated maximum
        int v = -1000;                                        // value range is -1000..1000
        for (auto& row : m) for (auto& x : row) x = v++;
        orig = m;
        for (int k = 0; k < 4; ++k) Solution().rotate(m);
        assert(m == orig);
        for (int k = 0; k < 4; ++k) SolutionCycle().rotate(m);
        assert(m == orig);
    }
    for (int n = 1; n <= 20; ++n) {                           // every n: the two agree everywhere
        Mat in(n, vector<int>(n));
        int v = 0;
        for (auto& row : in) for (auto& x : row) x = v++;
        Mat a = in, b = in;
        Solution().rotate(a);
        SolutionCycle().rotate(b);
        assert(a == b);
        for (int r = 0; r < n; ++r)                           // and match (r, c) -> (c, n-1-r)
            for (int c = 0; c < n; ++c) assert(a[c][n - 1 - r] == in[r][c]);
    }
    puts("rotate-image: ok");
}
#endif
