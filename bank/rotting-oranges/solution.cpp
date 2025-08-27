// rotting-oranges | LC 994 | Medium | https://leetcode.com/problems/rotting-oranges/
// Approaches: 1) repeated full-grid sweeps O((mn)^2)  2) multi-source BFS O(mn)  <- primary
// Return -1 if any fresh orange is unreachable, 0 if there were never any fresh ones.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: multi-source BFS. Time O(mn), Space O(mn). PRIMARY.
// Seed the queue with EVERY rotten orange at once instead of running one BFS per source: the
// rot spreads in lockstep, so a cell's BFS level is exactly the minute it turns. Drain the
// queue one level at a time and count the levels.
// Two traps: the answer is levels - 1 (the seed level is minute 0), and a grid with no fresh
// oranges must return 0 even when it is full of rotten ones.
class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), fresh = 0, minutes = 0;
        queue<pair<int, int>> q;
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 2) q.push({r, c});
                else if (grid[r][c] == 1) ++fresh;
            }
        const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        while (fresh && !q.empty()) {                     // stop as soon as nothing is left to rot
            ++minutes;
            for (int sz = q.size(); sz; --sz) {           // one whole level = one minute
                auto [r, c] = q.front(); q.pop();
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= m || nc < 0 || nc >= n || grid[nr][nc] != 1) continue;
                    grid[nr][nc] = 2;                     // mark on push, not on pop, or it queues twice
                    --fresh;
                    q.push({nr, nc});
                }
            }
        }
        return fresh ? -1 : minutes;                      // fresh > 0 means walled off by empty cells
    }
};

// ===== Approach 1: sweep the grid until nothing changes. Time O((mn)^2), Space O(1) extra.
// One pass per minute, each pass scanning the whole grid. m, n <= 10 so it passes, but the
// wasted rescanning of settled cells is what the BFS removes.
// The pass must record newly rotted cells with a temporary marker (3), otherwise an orange
// rotted earlier in the same sweep would rot its neighbour in that same minute.
class SolutionSweep {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), minutes = 0;
        const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (;; ++minutes) {
            bool changed = false;
            for (int r = 0; r < m; ++r)
                for (int c = 0; c < n; ++c)
                    if (grid[r][c] == 2)
                        for (int d = 0; d < 4; ++d) {
                            int nr = r + dr[d], nc = c + dc[d];
                            if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                            if (grid[nr][nc] == 1) { grid[nr][nc] = 3; changed = true; }
                        }
            for (auto& row : grid)
                for (int& v : row) if (v == 3) v = 2;     // promote this minute's batch
            if (!changed) break;
        }
        for (auto& row : grid)
            for (int v : row) if (v == 1) return -1;
        return minutes;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> grid, int want) {
    { auto g = grid; assert(Solution().orangesRotting(g) == want); }
    { auto g = grid; assert(SolutionSweep().orangesRotting(g) == want); }
}
int main() {
    check({{2, 1, 1}, {1, 1, 0}, {0, 1, 1}}, 4);          // sample
    check({{2, 1, 1}, {0, 1, 1}, {1, 0, 1}}, -1);         // sample: bottom-left is walled off
    check({{0, 2}}, 0);                                   // sample: no fresh oranges at all
    check({{0}}, 0);                                      // 1x1 empty cell
    check({{1}}, -1);                                     // one fresh orange, no source
    check({{2}}, 0);                                      // one rotten orange, nothing to do
    check({{2, 2}, {1, 1}}, 1);                           // two sources spread in parallel
    check({{2, 1, 1}, {1, 1, 1}, {0, 1, 2}}, 2);          // two sources meeting in the middle
    {                                                     // 10x10 = the size limit, worst case:
        vector<vector<int>> g(10, vector<int>(10, 1));    // one corner source, snake to the far corner
        g[0][0] = 2;
        check(g, 18);                                     // Manhattan distance to (9,9)
    }
    {                                                     // long single-file corridor: 1 x 10
        vector<vector<int>> g(1, vector<int>(10, 1));
        g[0][0] = 2;
        check(g, 9);
    }
    puts("rotting-oranges: ok");
}
#endif
