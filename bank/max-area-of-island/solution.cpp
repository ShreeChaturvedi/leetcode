// max-area-of-island | LC 695 | Medium | https://leetcode.com/problems/max-area-of-island/
// Approaches: 1) DFS flood fill, sink cells as you visit. O(mn) time, O(mn) worst-case stack <- primary
//             2) iterative BFS, same complexity, no recursion depth risk
//             3) union-find over the 1 cells, O(mn * alpha)
// Every 1 cell belongs to exactly one island, so one pass that starts a flood fill at each unvisited
// 1 touches each cell O(1) times. Marking visited by writing 0 into the grid is what keeps it linear;
// without it a cell is re-entered from all four neighbours. m, n <= 50 so 2500 cells is small, but
// the recursion can still be 2500 deep on a single full-grid island.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: DFS flood fill, sinking visited land. Time O(mn), Space O(mn) stack. PRIMARY.
class Solution {
    int dfs(vector<vector<int>>& g, int r, int c) {
        if (r < 0 || r >= (int)g.size() || c < 0 || c >= (int)g[0].size() || g[r][c] == 0) return 0;
        g[r][c] = 0;  // sink first, then recurse, or the neighbours bounce back into this cell
        return 1 + dfs(g, r + 1, c) + dfs(g, r - 1, c) + dfs(g, r, c + 1) + dfs(g, r, c - 1);
    }
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int best = 0;
        for (int r = 0; r < (int)grid.size(); ++r)
            for (int c = 0; c < (int)grid[0].size(); ++c)
                if (grid[r][c] == 1) best = max(best, dfs(grid, r, c));
        return best;
    }
};

// ===== Approach 2: BFS. Time O(mn), Space O(mn) queue. No recursion depth to worry about.
// Note this one copies the grid so it does not mutate the caller's input.
class SolutionBFS {
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        vector<vector<int>> g = grid;
        int m = (int)g.size(), n = (int)g[0].size(), best = 0;
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        vector<pair<int, int>> q;
        for (int r0 = 0; r0 < m; ++r0)
            for (int c0 = 0; c0 < n; ++c0) {
                if (g[r0][c0] == 0) continue;
                q.clear();
                q.push_back({r0, c0});
                g[r0][c0] = 0;
                int area = 0;
                for (size_t i = 0; i < q.size(); ++i) {
                    auto [r, c] = q[i];
                    ++area;
                    for (int d = 0; d < 4; ++d) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nr >= m || nc < 0 || nc >= n || g[nr][nc] == 0) continue;
                        g[nr][nc] = 0;  // mark on push, not on pop, or a cell enters the queue twice
                        q.push_back({nr, nc});
                    }
                }
                best = max(best, area);
            }
        return best;
    }
};

// ===== Approach 3: union-find. Time O(mn * alpha), Space O(mn).
// Worth having because it is the shape you need when the grid arrives as a stream of added cells
// (number-of-islands-ii), where re-running a flood fill after every addition is too slow.
class SolutionDSU {
    vector<int> parent, sz;
    int find(int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int m = (int)grid.size(), n = (int)grid[0].size();
        parent.resize(m * n);
        sz.assign(m * n, 1);
        iota(parent.begin(), parent.end(), 0);
        int best = 0;
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 0) continue;
                if (r + 1 < m && grid[r + 1][c]) unite(r * n + c, (r + 1) * n + c);
                if (c + 1 < n && grid[r][c + 1]) unite(r * n + c, r * n + c + 1);
            }
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c)
                if (grid[r][c] == 1) best = max(best, sz[find(r * n + c)]);
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static int allThree(vector<vector<int>> g) {
    vector<vector<int>> a = g, b = g, c = g;
    int x = Solution().maxAreaOfIsland(a);
    int y = SolutionBFS().maxAreaOfIsland(b);
    int z = SolutionDSU().maxAreaOfIsland(c);
    assert(x == y && y == z);
    return x;
}

int main() {
    {  // sample 1: eight islands, the biggest has area 6
        vector<vector<int>> g{{0,0,1,0,0,0,0,1,0,0,0,0,0},
                              {0,0,0,0,0,0,0,1,1,1,0,0,0},
                              {0,1,1,0,1,0,0,0,0,0,0,0,0},
                              {0,1,0,0,1,1,0,0,1,0,1,0,0},
                              {0,1,0,0,1,1,0,0,1,1,1,0,0},
                              {0,0,0,0,0,0,0,0,0,0,1,0,0},
                              {0,0,0,0,0,0,0,1,1,1,0,0,0},
                              {0,0,0,0,0,0,0,1,1,0,0,0,0}};
        assert(allThree(g) == 6);
    }
    {  // sample 2: no land at all
        vector<vector<int>> g{{0, 0, 0, 0, 0, 0, 0, 0}};
        assert(allThree(g) == 0);
    }
    {  // 1x1 both ways
        assert(allThree({{0}}) == 0);
        assert(allThree({{1}}) == 1);
    }
    {  // diagonal touching is not connected: five islands of area 1
        vector<vector<int>> g{{1,0,1},{0,1,0},{1,0,1}};
        assert(allThree(g) == 1);
    }
    {  // a snake filling the grid: one island, area = every 1 in it, deep recursion
        int m = 50, n = 50;
        vector<vector<int>> g(m, vector<int>(n, 0));
        int count = 0;
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c)
                if (r % 2 == 0 || c == (r % 4 == 1 ? n - 1 : 0)) { g[r][c] = 1; ++count; }
        }
        assert(allThree(g) == count);
    }
    {  // full 50x50 of land: single island of 2500, the worst case for DFS depth
        vector<vector<int>> g(50, vector<int>(50, 1));
        assert(allThree(g) == 2500);
    }
    {  // random grids, three implementations must agree
        mt19937 rng(695);
        for (int t = 0; t < 200; ++t) {
            int m = (int)(rng() % 8) + 1, n = (int)(rng() % 8) + 1;
            vector<vector<int>> g(m, vector<int>(n));
            for (auto& row : g) for (int& v : row) v = (int)(rng() % 2);
            allThree(g);  // asserts agreement internally
        }
    }
    puts("max-area-of-island: ok");
}
#endif
