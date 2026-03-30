// find-a-safe-walk-through-a-grid | LC 3286 | Medium |
// https://leetcode.com/problems/find-a-safe-walk-through-a-grid/
// Approaches: 1) 0-1 BFS with a deque, O(m*n)  <- primary
//             2) Dijkstra with a priority queue, O(m*n log(m*n))
//             3) the version that forgets the starting cell's cost, kept as the counterexample
//
// "Can I arrive with health >= 1" is a shortest-path question in disguise: minimise the total damage
// taken over the path, then compare. Entering a cell costs grid[i][j] (0 or 1), so the edge weights
// are 0 and 1 and 0-1 BFS applies: a 0-cost move goes on the FRONT of the deque, a 1-cost move on the
// back, which keeps the deque sorted by distance with at most two distinct values in it. That is the
// linear version of Dijkstra for binary weights.
//
// The two traps:
//   * The starting cell is entered too. If grid[0][0] == 1 it costs a point before the first move.
//     Every official example has grid[0][0] == 0 except example 3, where dropping that cost changes
//     the damage from 4 to 3 and the answer stays true, so NO sample catches the bug.
//     SolutionNoStartCostWRONG below is pinned to the separating input [[1,0],[0,0]] with health = 1:
//     the truth is false (health hits 0 on the starting cell) and the buggy version says true.
//   * Fewest steps is not least damage. Example 3 is exactly that: the 4-step routes around the edge
//     all take 5 damage, and the answer needs the detour through the safe centre. A plain BFS over
//     step count answers false there, so that mistake IS covered by the samples.
//
// The comparison is health - damage >= 1, not > 0 on some running counter: health must stay positive
// the whole way, and since it only decreases, positive at the end implies positive throughout.
// m, n <= 50, so the grid is tiny; the interesting part is the weighting, not the size.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: 0-1 BFS. Time O(m*n), Space O(m*n). PRIMARY.
// dist[i][j] is the least damage taken on any path ending at (i, j), the starting cell included.
class Solution {
public:
    bool findSafeWalk(vector<vector<int>>& grid, int health) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        deque<pair<int, int>> dq;
        dist[0][0] = grid[0][0];
        dq.emplace_front(0, 0);
        const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
        while (!dq.empty()) {
            auto [i, j] = dq.front();
            dq.pop_front();
            for (int d = 0; d < 4; ++d) {
                int ni = i + di[d], nj = j + dj[d];
                if (ni < 0 || ni >= m || nj < 0 || nj >= n) continue;
                int nd = dist[i][j] + grid[ni][nj];
                if (nd >= dist[ni][nj]) continue;
                dist[ni][nj] = nd;
                if (grid[ni][nj] == 0) dq.emplace_front(ni, nj);
                else dq.emplace_back(ni, nj);
            }
        }
        return health - dist[m - 1][n - 1] >= 1;
    }
};

// ===== Approach 2: Dijkstra. Time O(m*n log(m*n)), Space O(m*n).
// What 0-1 BFS degenerates from. Worth keeping because the moment a cell costs 3 instead of 1 the
// deque trick dies and this is the version that still works.
class SolutionDijkstra {
public:
    bool findSafeWalk(vector<vector<int>>& grid, int health) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        using Node = pair<int, int>;  // (damage, cell id)
        priority_queue<Node, vector<Node>, greater<Node>> pq;
        dist[0][0] = grid[0][0];
        pq.emplace(dist[0][0], 0);
        const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [dmg, id] = pq.top();
            pq.pop();
            int i = id / n, j = id % n;
            if (dmg > dist[i][j]) continue;  // stale entry, no decrease-key in a heap
            for (int d = 0; d < 4; ++d) {
                int ni = i + di[d], nj = j + dj[d];
                if (ni < 0 || ni >= m || nj < 0 || nj >= n) continue;
                int nd = dmg + grid[ni][nj];
                if (nd < dist[ni][nj]) {
                    dist[ni][nj] = nd;
                    pq.emplace(nd, ni * n + nj);
                }
            }
        }
        return health - dist[m - 1][n - 1] >= 1;
    }
};

// ===== Approach 3: the WRONG start. Kept only as the counterexample.
// dist[0][0] = 0 instead of grid[0][0], i.e. standing on a trap for free.
class SolutionNoStartCostWRONG {
public:
    bool findSafeWalk(vector<vector<int>>& grid, int health) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        deque<pair<int, int>> dq;
        dist[0][0] = 0;
        dq.emplace_front(0, 0);
        const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
        while (!dq.empty()) {
            auto [i, j] = dq.front();
            dq.pop_front();
            for (int d = 0; d < 4; ++d) {
                int ni = i + di[d], nj = j + dj[d];
                if (ni < 0 || ni >= m || nj < 0 || nj >= n) continue;
                int nd = dist[i][j] + grid[ni][nj];
                if (nd >= dist[ni][nj]) continue;
                dist[ni][nj] = nd;
                if (grid[ni][nj] == 0) dq.emplace_front(ni, nj);
                else dq.emplace_back(ni, nj);
            }
        }
        return health - dist[m - 1][n - 1] >= 1;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
using Grid = vector<vector<int>>;

void check(Grid grid, int health, bool want) {
    Grid a = grid, b = grid;
    assert(Solution().findSafeWalk(a, health) == want);
    assert(SolutionDijkstra().findSafeWalk(b, health) == want);
}

// Exhaustive simple-path search, exponential but exact. Ground truth on small grids.
int bruteDamage(const Grid& g) {
    int m = g.size(), n = g[0].size(), best = INT_MAX;
    vector<vector<char>> vis(m, vector<char>(n, 0));
    const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
    auto dfs = [&](auto&& self, int i, int j, int dmg) -> void {
        if (dmg >= best) return;
        if (i == m - 1 && j == n - 1) { best = dmg; return; }
        vis[i][j] = 1;
        for (int d = 0; d < 4; ++d) {
            int ni = i + di[d], nj = j + dj[d];
            if (ni < 0 || ni >= m || nj < 0 || nj >= n || vis[ni][nj]) continue;
            self(self, ni, nj, dmg + g[ni][nj]);
        }
        vis[i][j] = 0;
    };
    dfs(dfs, 0, 0, g[0][0]);
    return best;
}
}  // namespace

int main() {
    check({{0, 1, 0, 0, 0}, {0, 1, 0, 1, 0}, {0, 0, 0, 1, 0}}, 1, true);   // sample 1
    check({{0, 1, 1, 0, 0, 0},
           {1, 0, 1, 0, 0, 0},
           {0, 1, 1, 1, 0, 1},
           {0, 0, 1, 0, 1, 0}}, 3, false);                                  // sample 2: needs 4
    check({{1, 1, 1}, {1, 0, 1}, {1, 1, 1}}, 5, true);                      // sample 3: detour costs 4

    // The separating input for the missing start-cell cost. Standing on (0, 0) already costs the only
    // health point, so the walk is impossible; ignoring that cost reports true. No official sample
    // splits these two (sample 3 is the only one with grid[0][0] == 1 and it answers true either way).
    {
        Grid g{{1, 0}, {0, 0}};
        check(g, 1, false);
        assert(SolutionNoStartCostWRONG().findSafeWalk(g, 1) == true);
        Grid s3{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
        assert(SolutionNoStartCostWRONG().findSafeWalk(s3, 5) == true);  // agrees with the truth here
    }

    // fewest steps is not least damage: the 2-step route costs 2, the 4-step detour costs 0
    check({{0, 1, 0}, {0, 0, 0}, {0, 0, 0}}, 1, true);

    check({{0, 0}}, 1, true);       // smallest legal grid, m * n == 2
    check({{1, 1}}, 1, false);      // both cells unsafe, damage 2
    check({{1, 1}}, 2, false);      // health 2 - damage 2 = 0, and 0 is not >= 1
    check({{1, 1}}, 3, true);
    check({{0, 1}}, 1, false);      // the destination itself costs the last point
    check({{0}, {1}}, 2, true);     // single column
    // a wall of unsafe cells with exactly one gap
    check({{0, 1, 0}, {0, 1, 0}, {0, 0, 0}}, 1, true);
    check({{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, 5, false);  // 5 cells on the shortest route, 5 - 5 = 0
    check({{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, 6, true);

    // randomised cross-check against exhaustive path enumeration
    {
        mt19937 rng(3286);
        for (int t = 0; t < 400; ++t) {
            int m = 1 + (int)(rng() % 4), n = 1 + (int)(rng() % 4);
            if (m * n < 2) { n = 2; }
            Grid g(m, vector<int>(n));
            for (auto& row : g)
                for (int& x : row) x = (int)(rng() % 2);
            int dmg = bruteDamage(g);
            for (int h = 1; h <= m + n; ++h) check(g, h, h - dmg >= 1);
        }
    }

    // m and n at the stated limit: 50 x 50, checkerboard of traps, and the all-unsafe worst case
    {
        int m = 50, n = 50;
        Grid board(m, vector<int>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) board[i][j] = (i + j) % 2;
        // any monotone route alternates 0 and 1 over 99 steps: 49 unsafe cells plus the safe corner
        check(board, 49, false);
        check(board, 50, true);

        // every cell unsafe: the cheapest route is the 99 cells of a monotone walk, and health tops
        // out at m + n = 100, so 100 - 99 = 1 is exactly enough and 99 is exactly not.
        Grid all(m, vector<int>(n, 1));
        check(all, m + n, true);
        check(all, m + n - 1, false);
    }

    puts("find-a-safe-walk-through-a-grid: ok");
}
#endif
