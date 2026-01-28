// cherry-pickup | LC 741 | Hard | https://leetcode.com/problems/cherry-pickup/
// Approaches: 1) two walkers moving down-right in lockstep, DP over (step, row1, row2).
//                O(n^3) time, O(n^2) space <- primary
//             2) the same recurrence top-down as a memo on (r1, c1, r2), for the derivation
//             3) exhaustive search over pairs of paths, exponential, oracle for tiny grids
//
// The greedy that everyone writes first is wrong: take the best path down, zero out its cherries,
// take the best path back. On
//     0 -1  0  1  1
//     0 -1 -1  0  0
//     0  1  1  0 -1
//     0  0  1  0  1
//     1  1  1  1  0
// the answer is 8 and the greedy gets 7, and it gets 7 for every choice of best first path, so it
// is not a tie-breaking bug that a smarter first pass repairs. The two trips interact: the first
// one has to give up cherries it could take so the second one can reach more.
//
// The fix is the standard one: a trip from (0,0) to (n-1,n-1) moving right/down and the reverse
// trip moving left/up are the same object, so send two walkers forward simultaneously and let them
// pick the maximum jointly. Both take exactly 2n-2 steps, so after k steps walker i sits at
// (r_i, k - r_i) and the column is not part of the state. That is what turns O(n^4) into O(n^3).
//
// The overlap rule: if both walkers are on the same cell the cherry is counted once, because the
// statement says the cell becomes 0 once picked. Cells are 0/1 so `r1 == r2` is the whole test.
//
// Unreachable states must be -1 (a sentinel), not 0. A thorn wall can make (n-1,n-1) unreachable
// even though grid[0][0] and grid[n-1][n-1] are both non-thorn (example 2), and the answer is then
// 0, not "the best partial sum". Using 0 for unreachable lets a blocked path leak cherries.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: lockstep DP over (step, row1, row2). Time O(n^3), Space O(n^2). PRIMARY.
class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        const int NEG = -1;                                  // unreachable
        vector<vector<int>> dp(n, vector<int>(n, NEG)), nxt;
        dp[0][0] = grid[0][0];                               // step 0: both walkers on (0,0)

        for (int k = 1; k <= 2 * n - 2; ++k) {
            nxt.assign(n, vector<int>(n, NEG));
            int lo = max(0, k - (n - 1)), hi = min(n - 1, k); // r such that 0 <= k - r <= n-1
            for (int r1 = lo; r1 <= hi; ++r1) {
                int c1 = k - r1;
                if (grid[r1][c1] < 0) continue;
                for (int r2 = r1; r2 <= hi; ++r2) {          // r2 >= r1 by symmetry, halves the work
                    int c2 = k - r2;
                    if (grid[r2][c2] < 0) continue;
                    int best = NEG;
                    for (int a = 0; a < 2; ++a)              // walker 1 came from row r1-a
                        for (int b = 0; b < 2; ++b) {        // walker 2 came from row r2-b
                            int p1 = r1 - a, p2 = r2 - b;
                            if (p1 < 0 || p2 < 0) continue;
                            best = max(best, dp[p1][p2]);
                            best = max(best, dp[p2][p1]);    // dp is only filled for row1 <= row2
                        }
                    if (best < 0) continue;                  // no legal way into this pair of cells
                    nxt[r1][r2] = best + grid[r1][c1] + (r1 == r2 ? 0 : grid[r2][c2]);
                }
            }
            dp.swap(nxt);
        }
        return max(0, dp[n - 1][n - 1]);                     // blocked grid -> no cherries at all
    }
};

// ===== Approach 2: top-down memo on (r1, c1, r2). Time O(n^3), Space O(n^3).
// r2 is determined by r1 + c1 == r2 + c2, so three indices are enough. Same recurrence, written
// the way you would derive it at a whiteboard before folding the step index away.
class SolutionMemo {
    int n;
    vector<vector<vector<int>>> memo;
    const vector<vector<int>>* g;
    static constexpr int UNSET = INT_MIN, NEG = -1;

    int go(int r1, int c1, int r2) {
        int c2 = r1 + c1 - r2;
        if (r1 >= n || c1 >= n || r2 >= n || c2 < 0 || c2 >= n) return NEG;
        const auto& grid = *g;
        if (grid[r1][c1] < 0 || grid[r2][c2] < 0) return NEG;
        if (r1 == n - 1 && c1 == n - 1) return grid[r1][c1];  // both walkers are here
        int& m = memo[r1][c1][r2];
        if (m != UNSET) return m;
        int best = NEG;
        best = max(best, go(r1 + 1, c1, r2 + 1));             // down, down
        best = max(best, go(r1 + 1, c1, r2));                 // down, right
        best = max(best, go(r1, c1 + 1, r2 + 1));             // right, down
        best = max(best, go(r1, c1 + 1, r2));                 // right, right
        if (best < 0) return m = NEG;
        return m = best + grid[r1][c1] + (r1 == r2 ? 0 : grid[r2][c2]);
    }
public:
    int cherryPickup(vector<vector<int>>& grid) {
        n = (int)grid.size();
        g = &grid;
        memo.assign(n, vector<vector<int>>(n, vector<int>(n, UNSET)));
        return max(0, go(0, 0, 0));
    }
};

#ifndef LEETCODE_SUBMIT
// ===== Approach 3: enumerate every pair of monotone paths. Exponential, tiny grids only.
// Used as the oracle, and as the thing the O(n^3) DP has to reproduce exactly.
struct SolutionBrute {
    int n;
    vector<vector<int>> g;
    vector<pair<int, int>> cur;
    vector<vector<pair<int, int>>> paths;

    void enumerate(int r, int c) {
        if (g[r][c] < 0) return;
        cur.push_back({r, c});
        if (r == n - 1 && c == n - 1) paths.push_back(cur);
        else {
            if (r + 1 < n) enumerate(r + 1, c);
            if (c + 1 < n) enumerate(r, c + 1);
        }
        cur.pop_back();
    }
    int cherryPickup(vector<vector<int>>& grid) {
        n = (int)grid.size();
        g = grid;
        paths.clear();
        cur.clear();
        enumerate(0, 0);
        int best = 0;
        for (auto& p : paths)
            for (auto& q : paths) {
                set<pair<int, int>> cells(p.begin(), p.end());
                cells.insert(q.begin(), q.end());
                int s = 0;
                for (auto& [r, c] : cells) s += g[r][c];     // a shared cell pays once
                best = max(best, s);
            }
        return best;
    }
};

static void check(vector<vector<int>> grid, int want) {
    auto a = grid, b = grid;
    assert(Solution().cherryPickup(a) == want);
    assert(SolutionMemo().cherryPickup(b) == want);
}

int main() {
    {  // the two samples
        check({{0, 1, -1}, {1, 0, -1}, {1, 1, 1}}, 5);
        check({{1, 1, -1}, {1, -1, 1}, {-1, 1, 1}}, 0);      // (n-1,n-1) is unreachable
    }
    {  // n == 1: the single cell, picked once even though both trips stand on it
        check({{0}}, 0);
        check({{1}}, 1);
    }
    {  // a full 1-grid: 2 paths of 2n-1 cells sharing only the two corners
        check({{1, 1}, {1, 1}}, 4);
        check({{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, 8);        // 9 cells, 1 is unreachable by both
    }
    {  // the greedy trap: best path down, erase it, best path back. Every choice of best first
        // path leaves the return trip at most 7 total; the joint optimum is 8.
        vector<vector<int>> g{{0, -1, 0, 1, 1},
                              {0, -1, -1, 0, 0},
                              {0, 1, 1, 0, -1},
                              {0, 0, 1, 0, 1},
                              {1, 1, 1, 1, 0}};
        SolutionBrute br;
        assert(br.cherryPickup(g) == 8);
        check(g, 8);
    }
    {  // a single corridor: both trips are forced onto the same 5 cells, and each cherry on it is
        // paid for once, not twice
        check({{1, 1, 1}, {-1, -1, 1}, {1, 1, 1}}, 5);
        check({{1, -1}, {1, 1}}, 3);
    }
    {  // random small grids against the exhaustive oracle, including grids with no route at all
        mt19937 rng(741);
        for (int t = 0; t < 400; ++t) {
            int n = (int)(rng() % 4) + 1;
            vector<vector<int>> g(n, vector<int>(n));
            for (auto& row : g)
                for (int& v : row) {
                    int r = (int)(rng() % 10);
                    v = r < 2 ? -1 : (r < 6 ? 0 : 1);
                }
            g[0][0] = max(g[0][0], 0);
            g[n - 1][n - 1] = max(g[n - 1][n - 1], 0);       // both stated to be non-thorn
            SolutionBrute br;
            int want = br.cherryPickup(g);
            auto a = g, b = g;
            assert(Solution().cherryPickup(a) == want);
            assert(SolutionMemo().cherryPickup(b) == want);
        }
    }
    {  // n at the stated limit: 50x50 all cherries, both walkers sweep 2n-1 cells each and share
        // only the two corners, so the answer is 2*(2n-1) - 2 = 4n - 4.
        int n = 50;
        vector<vector<int>> g(n, vector<int>(n, 1));
        auto a = g, b = g;
        assert(Solution().cherryPickup(a) == 4 * n - 4);
        assert(SolutionMemo().cherryPickup(b) == 4 * n - 4);
    }
    {  // n at the limit with a thorn wall sealing off the exit: the answer is 0, not a partial sum
        int n = 50;
        vector<vector<int>> g(n, vector<int>(n, 1));
        for (int c = 0; c < n; ++c) g[n / 2][c] = -1;
        auto a = g;
        assert(Solution().cherryPickup(a) == 0);
    }
    puts("cherry-pickup: ok");
}
#endif
