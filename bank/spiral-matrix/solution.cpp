// spiral-matrix | LC 54 | Medium | https://leetcode.com/problems/spiral-matrix/
// Approaches: 1) four shrinking boundaries  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: four shrinking boundaries. Time O(m*n), Space O(1) extra. PRIMARY.
// top/bottom/left/right fence the unvisited rectangle. Walk one edge, then retire that edge by
// moving its boundary inward. The two mid-loop `if` guards are the whole difficulty: after the
// top row and right column are consumed, a single leftover row or column would otherwise be
// emitted twice (once going right, once coming back left).
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        int top = 0, bottom = m - 1, left = 0, right = n - 1;
        vector<int> out;
        out.reserve(m * n);
        while (top <= bottom && left <= right) {
            for (int c = left; c <= right; ++c) out.push_back(matrix[top][c]);
            ++top;
            for (int r = top; r <= bottom; ++r) out.push_back(matrix[r][right]);
            --right;
            if (top <= bottom)                                // else the top row is re-emitted
                for (int c = right; c >= left; --c) out.push_back(matrix[bottom][c]);
            --bottom;
            if (left <= right)                                // else the left column is re-emitted
                for (int r = bottom; r >= top; --r) out.push_back(matrix[r][left]);
            ++left;
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
using Mat = vector<vector<int>>;

int main() {
    {                                                         // sample 1
        Mat m{{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
        assert((Solution().spiralOrder(m) == vector<int>{1, 2, 3, 6, 9, 8, 7, 4, 5}));
    }
    {                                                         // sample 2
        Mat m{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
        assert((Solution().spiralOrder(m) == vector<int>{1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7}));
    }
    {                                                         // 1x1
        Mat m{{7}};
        assert((Solution().spiralOrder(m) == vector<int>{7}));
    }
    {                                                         // single row: only the first edge runs
        Mat m{{1, 2, 3, 4}};
        assert((Solution().spiralOrder(m) == vector<int>{1, 2, 3, 4}));
    }
    {                                                         // single column
        Mat m{{1}, {2}, {3}, {4}};
        assert((Solution().spiralOrder(m) == vector<int>{1, 2, 3, 4}));
    }
    {                                                         // 3x2: the leftover-column case the
        Mat m{{1, 2}, {3, 4}, {5, 6}};                        // `if (left <= right)` guard protects
        assert((Solution().spiralOrder(m) == vector<int>{1, 2, 4, 6, 5, 3}));
    }
    {                                                         // 4x4, full inward spiral
        Mat m{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
        assert((Solution().spiralOrder(m) ==
                vector<int>{1, 2, 3, 4, 8, 12, 16, 15, 14, 13, 9, 5, 6, 7, 11, 10}));
    }
    for (int m = 1; m <= 10; ++m)                             // every shape at the stated limit:
        for (int n = 1; n <= 10; ++n) {                       // output is a permutation of the input
            Mat a(m, vector<int>(n));
            int v = 0;
            for (auto& row : a) for (auto& x : row) x = v++;
            auto got = Solution().spiralOrder(a);
            assert((int)got.size() == m * n);
            sort(got.begin(), got.end());
            for (int i = 0; i < m * n; ++i) assert(got[i] == i);
        }
    puts("spiral-matrix: ok");
}
#endif
