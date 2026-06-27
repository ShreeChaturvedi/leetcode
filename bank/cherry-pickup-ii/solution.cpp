// cherry-pickup-ii | LC 1463 | Hard | https://leetcode.com/problems/cherry-pickup-ii/
// Approaches: 1) bottom-up DP over (row, col1, col2), one rolling row. O(r*c^2) time O(c^2) space <- primary
//             2) the same recurrence top-down as a memo on (row, col1, col2), the hint's phrasing
//             3) exhaustive search over every pair of column sequences, 9^(r-1), oracle for tiny grids
// C++ only: this is a dense array DP, nothing about it changes language to language.
//
// NOT the same problem as cherry-pickup (LC 741), which is also in the bank. There, ONE robot walks
// (0,0) -> (n-1,n-1) and back, the grid has -1 thorns, and the trick is that a return trip is the
// same object as a second forward trip, so you invent a second walker. Both walkers move
// down-or-right, which means after k steps a walker at row r is at column k - r, so the column is
// implied by the step and the state is (k, r1, r2). Here the two robots are given, they start at
// (0,0) and (0,cols-1), every move goes down exactly one row, and columns drift freely by -1/0/+1.
// The row IS the step, so the state is (row, col1, col2) and columns are the free coordinates. Same
// "two walkers in lockstep" idea, different state, and no thorns.
//
// Rules that show up in the recurrence:
//   - Each robot moves to (i+1, j-1), (i+1, j), or (i+1, j+1): 3 x 3 = 9 transitions per state.
//   - Same cell, one payout: add grid[r][c1] + (c1 == c2 ? 0 : grid[r][c2]).
//   - "Both robots should reach the bottom row" means ANY column of the bottom row, not the two
//     bottom corners. Answer = max over dp[rows-1][*][*], not dp[rows-1][0][cols-1]. Reading it as
//     the corners still gets sample 1 right (its optimal paths do end at the corners) and gets 24
//     instead of 28 on sample 2, so sample 2 is the one that catches that misreading.
//
// Unreachable states must be a sentinel, not 0. After r rows robot 1 cannot be past column r and
// robot 2 cannot be before column cols-1-r, so most (c1, c2) pairs are impossible early on. Seeding
// the whole table with 0 lets the DP start a path from an impossible position and then collect real
// cherries below it. That is invisible on both official examples (both still give 24 and 28) and
// wrong on grid = [[1,1,2,0],[0,0,2,3]], where the truth is 4 and a 0-seeded table answers 5 by
// pretending robot 1 began at column 2. SolutionZeroInitWRONG below pins that down. LC 741 needs
// the same sentinel for a completely different reason (a thorn wall can make the goal unreachable),
// which is worth noticing: same defect, different cause.
//
// Bounds: rows, cols <= 70 and grid[i][j] <= 100, so the answer is at most 2 * 70 * 100 = 14000 and
// the DP is 70 * 70 * 70 * 9 = 3.1e6 transitions. int is plenty; no pruning needed.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: bottom-up over rows, rolling (c1, c2) table. Time O(r*c^2), Space O(c^2). PRIMARY.
class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int rows = (int)grid.size(), cols = (int)grid[0].size();
        const int NEG = -1;                                   // unreachable, never 0
        vector<vector<int>> dp(cols, vector<int>(cols, NEG)), nxt;
        // cols >= 2 by the constraints, so the two start cells are always distinct.
        dp[0][cols - 1] = grid[0][0] + grid[0][cols - 1];

        for (int r = 1; r < rows; ++r) {
            nxt.assign(cols, vector<int>(cols, NEG));
            for (int a = 0; a < cols; ++a) {
                for (int b = 0; b < cols; ++b) {
                    if (dp[a][b] == NEG) continue;            // do not propagate from nowhere
                    for (int da = -1; da <= 1; ++da) {
                        int c1 = a + da;
                        if (c1 < 0 || c1 >= cols) continue;
                        for (int db = -1; db <= 1; ++db) {
                            int c2 = b + db;
                            if (c2 < 0 || c2 >= cols) continue;
                            int gain = grid[r][c1] + (c1 == c2 ? 0 : grid[r][c2]);
                            nxt[c1][c2] = max(nxt[c1][c2], dp[a][b] + gain);
                        }
                    }
                }
            }
            dp = nxt;
        }

        int best = 0;                                          // any bottom-row pair of columns
        for (const auto& row : dp)
            for (int v : row) best = max(best, v);
        return best;
    }
};

// ===== Approach 2: top-down memo on (row, c1, c2). Time O(r*c^2), Space O(r*c^2).
// The hint's exact phrasing: DP[i][j][k] = best obtainable from row i onward with the robots on
// columns j and k. Reads closer to the problem statement and needs no explicit unreachable
// sentinel, because a state is only ever visited through a legal chain of moves from the start.
// That is the same guarantee the -1 sentinel buys in approach 1, arrived at for free.
class SolutionMemo {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        rows_ = (int)grid.size();
        cols_ = (int)grid[0].size();
        g_ = &grid;
        memo_.assign(rows_ * cols_ * cols_, -1);
        return solve(0, 0, cols_ - 1);
    }

private:
    int rows_ = 0, cols_ = 0;
    vector<vector<int>>* g_ = nullptr;
    vector<int> memo_;

    int solve(int r, int c1, int c2) {
        int key = (r * cols_ + c1) * cols_ + c2;
        if (memo_[key] >= 0) return memo_[key];
        const auto& g = *g_;
        int here = g[r][c1] + (c1 == c2 ? 0 : g[r][c2]);
        int best = 0;
        if (r + 1 < rows_) {
            for (int da = -1; da <= 1; ++da) {
                int n1 = c1 + da;
                if (n1 < 0 || n1 >= cols_) continue;
                for (int db = -1; db <= 1; ++db) {
                    int n2 = c2 + db;
                    if (n2 < 0 || n2 >= cols_) continue;
                    best = max(best, solve(r + 1, n1, n2));
                }
            }
        }
        return memo_[key] = here + best;
    }
};

// ===== Approach 3: enumerate both robots' column sequences. Time O(9^(rows-1) * rows), Space O(rows).
// Only usable for a handful of rows; it exists so the tests have an oracle that shares no code with
// the DP, and to make the state explicit: a robot's whole path is a sequence of -1/0/+1 steps.
class SolutionBrute {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        g_ = &grid;
        rows_ = (int)grid.size();
        cols_ = (int)grid[0].size();
        return walk(0, 0, cols_ - 1);
    }

private:
    vector<vector<int>>* g_ = nullptr;
    int rows_ = 0, cols_ = 0;

    int walk(int r, int c1, int c2) {
        const auto& g = *g_;
        int here = g[r][c1] + (c1 == c2 ? 0 : g[r][c2]);
        if (r + 1 == rows_) return here;
        int best = 0;
        for (int da = -1; da <= 1; ++da)
            for (int db = -1; db <= 1; ++db) {
                int n1 = c1 + da, n2 = c2 + db;
                if (n1 < 0 || n1 >= cols_ || n2 < 0 || n2 >= cols_) continue;
                best = max(best, walk(r + 1, n1, n2));
            }
        return here + best;
    }
};

#ifndef LEETCODE_SUBMIT
// ===== The plausible wrong answer: identical DP, table seeded with 0 instead of an unreachable
// sentinel. Both official examples still come out right; a 2x4 grid does not.
class SolutionZeroInitWRONG {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int rows = (int)grid.size(), cols = (int)grid[0].size();
        vector<vector<int>> dp(cols, vector<int>(cols, 0)), nxt;
        dp[0][cols - 1] = grid[0][0] + grid[0][cols - 1];
        for (int r = 1; r < rows; ++r) {
            nxt.assign(cols, vector<int>(cols, 0));
            for (int a = 0; a < cols; ++a)
                for (int b = 0; b < cols; ++b)
                    for (int da = -1; da <= 1; ++da)
                        for (int db = -1; db <= 1; ++db) {
                            int c1 = a + da, c2 = b + db;
                            if (c1 < 0 || c1 >= cols || c2 < 0 || c2 >= cols) continue;
                            int gain = grid[r][c1] + (c1 == c2 ? 0 : grid[r][c2]);
                            nxt[c1][c2] = max(nxt[c1][c2], dp[a][b] + gain);
                        }
            dp = nxt;
        }
        int best = 0;
        for (const auto& row : dp)
            for (int v : row) best = max(best, v);
        return best;
    }
};

// ===== The other plausible wrong answer: read "both robots should reach the bottom row" as "the two
// bottom corners" and return dp[rows-1][0][cols-1].
class SolutionCornerEndWRONG {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int rows = (int)grid.size(), cols = (int)grid[0].size();
        const int NEG = -1;
        vector<vector<int>> dp(cols, vector<int>(cols, NEG)), nxt;
        dp[0][cols - 1] = grid[0][0] + grid[0][cols - 1];
        for (int r = 1; r < rows; ++r) {
            nxt.assign(cols, vector<int>(cols, NEG));
            for (int a = 0; a < cols; ++a)
                for (int b = 0; b < cols; ++b) {
                    if (dp[a][b] == NEG) continue;
                    for (int da = -1; da <= 1; ++da)
                        for (int db = -1; db <= 1; ++db) {
                            int c1 = a + da, c2 = b + db;
                            if (c1 < 0 || c1 >= cols || c2 < 0 || c2 >= cols) continue;
                            int gain = grid[r][c1] + (c1 == c2 ? 0 : grid[r][c2]);
                            nxt[c1][c2] = max(nxt[c1][c2], dp[a][b] + gain);
                        }
                }
            dp = nxt;
        }
        return dp[0][cols - 1];
    }
};

static void check(vector<vector<int>> grid, int want) {
    auto a = grid, b = grid, c = grid;
    assert(Solution().cherryPickup(a) == want);
    assert(SolutionMemo().cherryPickup(b) == want);
    if (grid.size() <= 7) assert(SolutionBrute().cherryPickup(c) == want);
}

int main() {
    check({{3, 1, 1}, {2, 5, 1}, {1, 5, 5}, {2, 1, 1}}, 24);                       // sample 1
    check({{1, 0, 0, 0, 0, 0, 1},                                                  // sample 2
           {2, 0, 0, 0, 0, 3, 0},
           {2, 0, 9, 0, 0, 0, 0},
           {0, 3, 0, 5, 4, 0, 0},
           {1, 0, 2, 3, 0, 0, 6}}, 28);
    check({{0, 0}, {0, 0}}, 0);                                                    // smallest grid, all empty
    check({{1, 1}, {1, 1}}, 4);                                                    // 2x2, no overlap needed
    check({{100, 100}, {100, 100}}, 400);                                          // 2x2 at the value cap
    check({{1, 1, 1}, {0, 100, 0}}, 102);                                          // both want the middle cell:
                                                                                   // 100 counts once, so one robot
                                                                                   // takes it and the other takes 0
    check({{1, 1, 2, 0}, {0, 0, 2, 3}}, 4);                                        // the zero-init separator
    check({{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0);                                   // all zeros, answer 0 not -1

    {   // the two wrong readings, and exactly which official example catches each
        vector<vector<int>> s1{{3, 1, 1}, {2, 5, 1}, {1, 5, 5}, {2, 1, 1}};
        vector<vector<int>> s2{{1, 0, 0, 0, 0, 0, 1},
                               {2, 0, 0, 0, 0, 3, 0},
                               {2, 0, 9, 0, 0, 0, 0},
                               {0, 3, 0, 5, 4, 0, 0},
                               {1, 0, 2, 3, 0, 0, 6}};
        // Seeding the table with 0 survives both samples.
        assert(SolutionZeroInitWRONG().cherryPickup(s1) == 24);
        assert(SolutionZeroInitWRONG().cherryPickup(s2) == 28);
        vector<vector<int>> sep{{1, 1, 2, 0}, {0, 0, 2, 3}};
        assert(SolutionZeroInitWRONG().cherryPickup(sep) == 5);   // claims robot 1 started at column 2
        assert(Solution().cherryPickup(sep) == 4);
        // Ending at the corners survives sample 1 and dies on sample 2, so no separator is needed.
        assert(SolutionCornerEndWRONG().cherryPickup(s1) == 24);
        assert(SolutionCornerEndWRONG().cherryPickup(s2) == 24);  // want 28
    }

    {   // randomized cross-check of both DPs against exhaustive search on tiny grids
        mt19937 rng(1463);
        for (int trial = 0; trial < 400; ++trial) {
            int rows = 2 + (int)(rng() % 5), cols = 2 + (int)(rng() % 5);
            vector<vector<int>> g(rows, vector<int>(cols));
            for (auto& row : g)
                for (int& v : row) v = (int)(rng() % 8);
            auto a = g, b = g, c = g;
            int want = SolutionBrute().cherryPickup(c);
            assert(Solution().cherryPickup(a) == want);
            assert(SolutionMemo().cherryPickup(b) == want);
        }
    }

    {   // randomized DP-vs-memo on mid-size grids, past the reach of brute force
        mt19937 rng(21463);
        for (int trial = 0; trial < 150; ++trial) {
            int rows = 2 + (int)(rng() % 30), cols = 2 + (int)(rng() % 30);
            vector<vector<int>> g(rows, vector<int>(cols));
            for (auto& row : g)
                for (int& v : row) v = (int)(rng() % 101);
            auto a = g, b = g;
            assert(Solution().cherryPickup(a) == SolutionMemo().cherryPickup(b));
        }
    }

    {   // both dimensions at the stated limit, every cell at the value cap: the robots never need to
        // share a cell (cols = 70 keeps them apart), so it is 2 * 70 rows * 100.
        vector<vector<int>> g(70, vector<int>(70, 100));
        auto a = g, b = g;
        assert(Solution().cherryPickup(a) == 14000);
        assert(SolutionMemo().cherryPickup(b) == 14000);
    }

    {   // 70 rows but only 2 columns: the robots are pinned to opposite columns after the start, so
        // the answer is the whole grid.
        vector<vector<int>> g(70, vector<int>(2, 100));
        assert(Solution().cherryPickup(g) == 70 * 2 * 100);
    }

    puts("cherry-pickup-ii: ok");
}
#endif
