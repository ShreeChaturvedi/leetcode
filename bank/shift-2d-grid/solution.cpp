// shift-2d-grid | LC 1260 | Easy | https://leetcode.com/problems/shift-2d-grid/
// Approaches: 1) simulate k single shifts O(k*m*n)  2) flatten to one index, one pass O(m*n)  <- primary
//             3) in-place triple reverse of the flattened grid, O(m*n) time O(1) extra space
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: index arithmetic on the flattened grid. Time O(m*n), Space O(m*n) for the output.
// PRIMARY.
// The three bullets in the statement describe one operation, not three: the grid read row by row is
// a single array of length m*n, and a shift is a cyclic rotation right by one. The wrap from
// grid[m-1][n-1] to grid[0][0] is just the array wrapping. So k shifts send flat index p to
// (p + k) % (m*n), and the whole thing is one pass.
//
// k <= 100 and m*n <= 2500 here, so k is not what forces the modulo; correctness is. Without
// `% (m*n)` the destination runs off the end. Note k is never negative (0 <= k), so no rotate-left
// adjustment is needed, but total = m*n is the modulus, not n and not k.
class Solution {
public:
    vector<vector<int>> shiftGrid(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size(), total = m * n;
        k %= total;
        vector<vector<int>> out(m, vector<int>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                int p = (i * n + j + k) % total;
                out[p / n][p % n] = grid[i][j];
            }
        return out;
    }
};

// ===== Approach 1: simulate one shift at a time. Time O(k*m*n), Space O(m*n). Kept for the derivation.
// The literal reading of the three bullets. 100 * 2500 = 250k moves, well inside the limits, so this
// passes; it is here because seeing the row-to-row carry written out is what makes the "it is one
// flat array" observation obvious.
class SolutionSimulate {
public:
    vector<vector<int>> shiftGrid(vector<vector<int>> grid, int k) {
        int m = grid.size(), n = grid[0].size();
        while (k--) {
            int carry = grid[m - 1][n - 1];          // the element that wraps to grid[0][0]
            for (int i = 0; i < m; i++)
                for (int j = 0; j < n; j++)
                    swap(carry, grid[i][j]);         // push carry in, take the displaced value out
        }
        return grid;
    }
};

// ===== Approach 3: triple reverse, in place. Time O(m*n), Space O(1) extra.
// The standard array-rotation trick applied through the flat index: reverse the whole thing, then
// reverse the first k and the remaining total - k. Only version that mutates grid instead of
// allocating an output, which matters if the grid is huge and the signature let you return it by
// reference. Same answer, no second grid.
class SolutionReverse {
public:
    vector<vector<int>> shiftGrid(vector<vector<int>> grid, int k) {
        int m = grid.size(), n = grid[0].size(), total = m * n;
        k %= total;
        auto rev = [&](int lo, int hi) {             // inclusive flat range
            while (lo < hi) {
                swap(grid[lo / n][lo % n], grid[hi / n][hi % n]);
                ++lo; --hi;
            }
        };
        rev(0, total - 1);
        rev(0, k - 1);
        rev(k, total - 1);
        return grid;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    using G = vector<vector<int>>;
    {   // sample 1
        G g{{1,2,3},{4,5,6},{7,8,9}};
        G want{{9,1,2},{3,4,5},{6,7,8}};
        assert(Solution().shiftGrid(g, 1) == want);
        assert(SolutionSimulate().shiftGrid(g, 1) == want);
        assert(SolutionReverse().shiftGrid(g, 1) == want);
    }
    {   // sample 2: k equal to the row length, so the whole grid slides down one row
        G g{{3,8,1,9},{19,7,2,5},{4,6,11,10},{12,0,21,13}};
        G want{{12,0,21,13},{3,8,1,9},{19,7,2,5},{4,6,11,10}};
        assert(Solution().shiftGrid(g, 4) == want);
        assert(SolutionSimulate().shiftGrid(g, 4) == want);
        assert(SolutionReverse().shiftGrid(g, 4) == want);
    }
    {   // sample 3: k == m*n, a full cycle, grid unchanged. This is the case `% total` exists for.
        G g{{1,2,3},{4,5,6},{7,8,9}};
        assert(Solution().shiftGrid(g, 9) == g);
        assert(SolutionReverse().shiftGrid(g, 9) == g);
    }
    {   // k = 0 is allowed by the constraints and must be a no-op. In the reverse approach this is
        // the degenerate rev(0, -1), which must not do anything.
        G g{{1,2},{3,4}};
        assert(Solution().shiftGrid(g, 0) == g);
        assert(SolutionSimulate().shiftGrid(g, 0) == g);
        assert(SolutionReverse().shiftGrid(g, 0) == g);
    }
    {   // 1x1 grid: total == 1, every k collapses to 0
        G g{{7}};
        for (int k = 0; k <= 100; k++) assert(Solution().shiftGrid(g, k) == g);
        assert(SolutionReverse().shiftGrid(g, 100) == g);
    }
    {   // single row: pure array rotation, no row carry involved
        G g{{1,2,3,4,5}};
        G want{{4,5,1,2,3}};
        assert(Solution().shiftGrid(g, 2) == want);
        assert(SolutionReverse().shiftGrid(g, 2) == want);
    }
    {   // single column: every shift moves down exactly one row, so k mod m is the whole story
        G g{{1},{2},{3}};
        G want{{2},{3},{1}};
        assert(Solution().shiftGrid(g, 2) == want);
        assert(SolutionReverse().shiftGrid(g, 2) == want);
    }
    {   // k larger than m*n, with negatives at the stated value bound
        G g{{-1000,1000},{0,-1}};
        G want = SolutionSimulate().shiftGrid(g, 7);
        assert(Solution().shiftGrid(g, 7) == want);
        assert(SolutionReverse().shiftGrid(g, 7) == want);
        assert(Solution().shiftGrid(g, 7) == Solution().shiftGrid(g, 7 % 4));
    }
    {   // grid at the stated maximum 50x50 with k at its maximum 100, all three must agree
        G g(50, vector<int>(50));
        int v = -1000;
        for (auto& row : g) for (int& x : row) x = (v = v + 1 > 1000 ? -1000 : v + 1);
        G want = SolutionSimulate().shiftGrid(g, 100);
        assert(Solution().shiftGrid(g, 100) == want);
        assert(SolutionReverse().shiftGrid(g, 100) == want);
    }
    {   // random cross-check over ragged shapes and every k in range
        mt19937 rng(1260);
        for (int t = 0; t < 200; t++) {
            int m = 1 + rng() % 6, n = 1 + rng() % 6, k = rng() % 101;
            G g(m, vector<int>(n));
            for (auto& row : g) for (int& x : row) x = (int)(rng() % 2001) - 1000;
            G want = SolutionSimulate().shiftGrid(g, k);
            assert(Solution().shiftGrid(g, k) == want);
            assert(SolutionReverse().shiftGrid(g, k) == want);
        }
    }
    puts("shift-2d-grid: ok");
}
#endif
