// spiral-matrix-ii | LC 59 | Medium | https://leetcode.com/problems/spiral-matrix-ii/
// Approaches: 1) shrinking boundaries, one ring per pass  <- primary  2) direction vector, turn when blocked
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: four boundaries, one ring per outer pass. Time O(n^2), Space O(1) extra. PRIMARY.
// top/bottom/left/right bracket the not-yet-filled sub-square. Each pass writes the top row left to
// right, the right column downward, the bottom row right to left, the left column upward, shrinking the
// bracket after each leg. The loop is driven by the counter (v <= n*n) rather than by the boundaries, so
// the odd-n centre cell is written exactly once: on the final pass top == bottom == left == right, the
// first leg writes that single cell, and the remaining three legs have empty ranges.
// The matrix is square, so the `if (top <= bottom)` / `if (left <= right)` guards that Spiral Matrix I
// (LC 54, rectangular) needs are not required here - after the first two legs of the last pass the
// counter has already passed n*n. n <= 20, so n*n <= 400 fits in an int with room to spare.
class Solution {
public:
    vector<vector<int>> generateMatrix(int n) {
        vector<vector<int>> m(n, vector<int>(n, 0));
        int top = 0, bottom = n - 1, left = 0, right = n - 1, v = 1;
        while (v <= n * n) {
            for (int j = left; j <= right; ++j) m[top][j] = v++;
            ++top;
            for (int i = top; i <= bottom; ++i) m[i][right] = v++;
            --right;
            for (int j = right; j >= left; --j) m[bottom][j] = v++;
            --bottom;
            for (int i = bottom; i >= top; --i) m[i][left] = v++;
            ++left;
        }
        return m;
    }
};

// ===== Approach 2: walk with a direction vector, turn right when the next cell is off-grid or filled.
// Time O(n^2), Space O(1) extra. No boundary bookkeeping at all: the already-written cells (all nonzero,
// since the values are 1..n^2 and the grid starts at 0) act as the wall. Shorter to reason about and it
// generalises to any traversal shape, at the cost of one extra bounds test per step.
class SolutionWalk {
public:
    vector<vector<int>> generateMatrix(int n) {
        vector<vector<int>> m(n, vector<int>(n, 0));
        const int di[4] = {0, 1, 0, -1}, dj[4] = {1, 0, -1, 0};     // right, down, left, up
        int i = 0, j = 0, d = 0;
        for (int v = 1; v <= n * n; ++v) {
            m[i][j] = v;
            int ni = i + di[d], nj = j + dj[d];
            if (ni < 0 || ni >= n || nj < 0 || nj >= n || m[ni][nj] != 0) {
                d = (d + 1) & 3;                                    // blocked, turn right
                ni = i + di[d];
                nj = j + dj[d];
            }
            i = ni;
            j = nj;
        }
        return m;
    }
};

#ifndef LEETCODE_SUBMIT
// No WRONG class here: the two official samples already separate the plausible mistakes. n = 3 catches
// an off-by-one loop bound (`v < n*n` leaves the centre 0), the wrong starting direction, and a
// counter-clockwise walk; n = 1 catches a first pass that assumes at least two rows.

// Independent check of the definition: the values 1..n^2 in spiral visiting order, derived by walking
// the ring structure directly rather than by filling.
static void checkSpiralShape(const vector<vector<int>>& m, int n) {
    assert((int)m.size() == n);
    vector<int> seen;
    for (const auto& row : m) {
        assert((int)row.size() == n);
        for (int v : row) seen.push_back(v);
    }
    sort(seen.begin(), seen.end());
    for (int i = 0; i < n * n; ++i) assert(seen[i] == i + 1);       // exactly 1..n^2, no repeats

    // Reading the matrix back in spiral order must give 1, 2, 3, ... in sequence.
    int top = 0, bottom = n - 1, left = 0, right = n - 1, want = 1;
    while (top <= bottom && left <= right) {
        for (int j = left; j <= right; ++j) assert(m[top][j] == want++);
        ++top;
        for (int i = top; i <= bottom; ++i) assert(m[i][right] == want++);
        --right;
        if (top <= bottom) { for (int j = right; j >= left; --j) assert(m[bottom][j] == want++); --bottom; }
        if (left <= right) { for (int i = bottom; i >= top; --i) assert(m[i][left] == want++); ++left; }
    }
    assert(want == n * n + 1);
}

int main() {
    {
        vector<vector<int>> want{{1, 2, 3}, {8, 9, 4}, {7, 6, 5}};  // sample 1
        assert(Solution().generateMatrix(3) == want);
        assert(SolutionWalk().generateMatrix(3) == want);
    }
    {
        vector<vector<int>> want{{1}};                              // sample 2: n = 1, the minimum
        assert(Solution().generateMatrix(1) == want);
        assert(SolutionWalk().generateMatrix(1) == want);
    }
    {
        vector<vector<int>> want{{1, 2}, {4, 3}};                   // n = 2: no centre cell, even ring
        assert(Solution().generateMatrix(2) == want);
        assert(SolutionWalk().generateMatrix(2) == want);
    }
    {
        vector<vector<int>> want{{1, 2, 3, 4}, {12, 13, 14, 5}, {11, 16, 15, 6}, {10, 9, 8, 7}};
        assert(Solution().generateMatrix(4) == want);               // two full rings
        assert(SolutionWalk().generateMatrix(4) == want);
    }
    {
        vector<vector<int>> want{{1, 2, 3, 4, 5}, {16, 17, 18, 19, 6}, {15, 24, 25, 20, 7},
                                 {14, 23, 22, 21, 8}, {13, 12, 11, 10, 9}};
        assert(Solution().generateMatrix(5) == want);               // odd n, centre written once
        assert(SolutionWalk().generateMatrix(5) == want);
    }

    // Every n in the stated range, both approaches, checked against the spiral definition.
    for (int n = 1; n <= 20; ++n) {
        vector<vector<int>> a = Solution().generateMatrix(n), b = SolutionWalk().generateMatrix(n);
        assert(a == b);
        checkSpiralShape(a, n);
    }
    puts("spiral-matrix-ii: ok");
}
#endif
