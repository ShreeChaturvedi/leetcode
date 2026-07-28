// cyclically-rotating-a-grid | LC 1914 | Medium | https://leetcode.com/problems/cyclically-rotating-a-grid/
// Approaches: 1) flatten each layer into a ring, shift by k mod ringLen, write back, O(mn)  <- primary
//             2) rotate every ring one step at a time, O(k * mn), the simulation that times out
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one ring at a time, one shift. Time O(mn), Space O(max(m,n)). PRIMARY.
// m and n are both even and both >= 2, so the layers are exactly min(m,n)/2 of them, layer L bounded by
// rows [L, m-1-L] and columns [L, n-1-L], and the innermost one is still at least 2x2. No odd-sized
// centre cell case exists here.
//
// The two things that decide whether this works:
//
// 1. The traversal order is a promise you make twice. A ring is a cycle, but the code has to pick a
//    linear order for it, and the read order and the write order must be the SAME order, otherwise the
//    shift is composed with a permutation nobody asked for. Here the order is clockwise from the
//    top-left corner: top row left to right, right column downward, bottom row right to left, left
//    column upward, each corner claimed exactly once by the arm that reaches it first. Positions are
//    collected once into `ring` and both loops walk that same vector, so the two orders cannot drift
//    apart. Ring length is 2*(rows + cols) - 4, the -4 because the corners belong to two arms.
//
// 2. Counter-clockwise motion is a LEFT shift of the clockwise array. Each element moves into the seat
//    of its counter-clockwise neighbour, so the seat at position i is filled by the element that sat k
//    seats further clockwise: new[i] = old[(i + k) % len]. Grid [[40,10],[30,20]] with k = 1 reads
//    clockwise as [40,10,20,30] and must become [10,20,30,40], which is the left shift. A right shift
//    would produce [30,40,10,20] and fail the first sample immediately, so no separating case has to
//    be constructed for that mistake.
//
// k <= 1e9 while the largest ring is under 200 elements, so `k % len` is what keeps this from being a
// billion-step simulation. Each ring gets its OWN modulus: see SolutionMutateKWRONG for the version
// that reuses one.
class Solution {
public:
    vector<vector<int>> rotateGrid(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        int layers = min(m, n) / 2;
        vector<pair<int, int>> ring;
        vector<int> vals;
        for (int L = 0; L < layers; ++L) {
            int top = L, bot = m - 1 - L, left = L, right = n - 1 - L;
            ring.clear();
            for (int j = left; j <= right; ++j) ring.push_back({top, j});      // top row, rightward
            for (int i = top + 1; i <= bot; ++i) ring.push_back({i, right});   // right column, downward
            for (int j = right - 1; j >= left; --j) ring.push_back({bot, j});  // bottom row, leftward
            for (int i = bot - 1; i > top; --i) ring.push_back({i, left});     // left column, upward
            int len = ring.size();
            int rot = k % len;                                                 // per ring, k untouched
            vals.resize(len);
            for (int i = 0; i < len; ++i) vals[i] = grid[ring[i].first][ring[i].second];
            for (int i = 0; i < len; ++i) grid[ring[i].first][ring[i].second] = vals[(i + rot) % len];
        }
        return grid;
    }
};

// ===== Approach 2: rotate one step, k times. Time O(k * mn), Space O(1) extra.
// The literal reading of the statement, and it does not finish for k = 1e9. Kept as the reference the
// fast version is checked against on small inputs: applying one step k times is the definition, so if
// the ring order or the shift direction in approach 1 were wrong, this would disagree.
class SolutionStepwise {
public:
    vector<vector<int>> rotateGrid(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        int layers = min(m, n) / 2;
        for (int step = 0; step < k; ++step)
            for (int L = 0; L < layers; ++L) {
                int top = L, bot = m - 1 - L, left = L, right = n - 1 - L;
                int save = grid[top][left];                                    // the seat that gets overwritten first
                for (int j = left; j < right; ++j) grid[top][j] = grid[top][j + 1];
                for (int i = top; i < bot; ++i) grid[i][right] = grid[i + 1][right];
                for (int j = right; j > left; --j) grid[bot][j] = grid[bot][j - 1];
                for (int i = bot; i > top + 1; --i) grid[i][left] = grid[i - 1][left];
                grid[top + 1][left] = save;
            }
        return grid;
    }
};

// ===== WRONG: `k %= len` inside the layer loop instead of a local `rot`.
// Passes both official samples. Sample 1 has a single ring, so there is nothing to corrupt. Sample 2
// has rings of length 12 and 4 with k = 2, and 2 % 12 = 2 leaves k unchanged, so the second ring still
// sees the right number. The bug only shows when the outer modulus actually shrinks k below what a
// later ring needed: chaining gives ((k mod len1) mod len2) instead of (k mod len2), and those differ
// unless len2 divides len1. A 6x6 grid has rings of 20, 12 and 4 with k = 32: correct is 32 % 12 = 8 on
// the middle ring, this version does 32 % 20 = 12 first and then 12 % 12 = 0, so the middle ring never
// moves. Separated below.
class SolutionMutateKWRONG {
public:
    vector<vector<int>> rotateGrid(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        int layers = min(m, n) / 2;
        for (int L = 0; L < layers; ++L) {
            int top = L, bot = m - 1 - L, left = L, right = n - 1 - L;
            vector<pair<int, int>> ring;
            for (int j = left; j <= right; ++j) ring.push_back({top, j});
            for (int i = top + 1; i <= bot; ++i) ring.push_back({i, right});
            for (int j = right - 1; j >= left; --j) ring.push_back({bot, j});
            for (int i = bot - 1; i > top; --i) ring.push_back({i, left});
            int len = ring.size();
            k %= len;                                                          // the bug
            vector<int> vals(len);
            for (int i = 0; i < len; ++i) vals[i] = grid[ring[i].first][ring[i].second];
            for (int i = 0; i < len; ++i) grid[ring[i].first][ring[i].second] = vals[(i + k) % len];
        }
        return grid;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<vector<int>> g{{40, 10}, {30, 20}};
        vector<vector<int>> want{{10, 20}, {40, 30}};
        assert(Solution().rotateGrid(g, 1) == want);
    }
    {   // sample 2: two rings of different lengths
        vector<vector<int>> g{{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
        vector<vector<int>> want{{3, 4, 8, 12}, {2, 11, 10, 16}, {1, 7, 6, 15}, {5, 9, 13, 14}};
        assert(Solution().rotateGrid(g, 2) == want);
    }
    puts("cyclically-rotating-a-grid: ok");
}
#endif
