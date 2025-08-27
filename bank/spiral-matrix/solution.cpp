// spiral-matrix | LC 54 | Medium | https://leetcode.com/problems/spiral-matrix/
// Approaches: 1) four shrinking boundaries  <- primary  2) walk and turn on a visited grid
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

// ===== Approach 2: one walker, turn right when the next step is off-grid or already seen.
// Time O(m*n), Space O(m*n) for the visited grid. No boundary bookkeeping and no re-emission
// guards, at the cost of the extra grid. Take exactly m*n steps, so no termination condition to
// get wrong either. Worth knowing because it is what you reach for when the region is not a
// rectangle and the boundary trick stops applying.
class SolutionWalk {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        vector<vector<char>> seen(m, vector<char>(n, 0));
        const int dr[4] = {0, 1, 0, -1}, dc[4] = {1, 0, -1, 0};   // right, down, left, up
        vector<int> out;
        out.reserve(m * n);
        for (int r = 0, c = 0, d = 0, k = 0; k < m * n; ++k) {
            out.push_back(matrix[r][c]);
            seen[r][c] = 1;
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || seen[nr][nc]) {
                d = (d + 1) & 3;
                nr = r + dr[d];
                nc = c + dc[d];
            }
            r = nr;
            c = nc;
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
using Mat = vector<vector<int>>;

static void check(Mat m, vector<int> want) {
    assert(Solution().spiralOrder(m) == want);
    assert(SolutionWalk().spiralOrder(m) == want);
}

int main() {
    check({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}},                  // sample 1
          {1, 2, 3, 6, 9, 8, 7, 4, 5});
    check({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}},      // sample 2
          {1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7});
    check({{7}}, {7});                                        // 1x1
    check({{1, 2, 3, 4}}, {1, 2, 3, 4});                      // single row: only the first edge runs
    check({{1}, {2}, {3}, {4}}, {1, 2, 3, 4});                // single column
    check({{1, 2}, {3, 4}, {5, 6}},                           // 3x2: the leftover-column case the
          {1, 2, 4, 6, 5, 3});                                // `if (left <= right)` guard protects
    check({{1, 2, 3}, {4, 5, 6}},                             // 2x3: the leftover-row case
          {1, 2, 3, 6, 5, 4});
    check({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}},   // full inward spiral
          {1, 2, 3, 4, 8, 12, 16, 15, 14, 13, 9, 5, 6, 7, 11, 10});
    for (int m = 1; m <= 10; ++m)                             // every shape at the stated limit:
        for (int n = 1; n <= 10; ++n) {                       // output is a permutation, and the
            Mat a(m, vector<int>(n));                         // two approaches agree
            int v = 0;
            for (auto& row : a) for (auto& x : row) x = v++;
            auto got = Solution().spiralOrder(a);
            assert(got == SolutionWalk().spiralOrder(a));
            assert((int)got.size() == m * n);
            sort(got.begin(), got.end());
            for (int i = 0; i < m * n; ++i) assert(got[i] == i);
        }
    puts("spiral-matrix: ok");
}
#endif
