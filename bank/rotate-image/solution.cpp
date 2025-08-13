// rotate-image | LC 48 | Medium | https://leetcode.com/problems/rotate-image/
// Approaches: 1) transpose then reverse each row  <- primary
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

#ifndef LEETCODE_SUBMIT
using Mat = vector<vector<int>>;

int main() {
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
    {                                                         // four rotations are the identity
        Mat m(20, vector<int>(20)), orig;                     // n = 20 is the stated maximum
        int v = -1000;
        for (auto& row : m) for (auto& x : row) x = v++;
        orig = m;
        for (int k = 0; k < 4; ++k) Solution().rotate(m);
        assert(m == orig);
    }
    puts("rotate-image: ok");
}
#endif
