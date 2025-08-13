// number-of-islands | LC 200 | Medium | https://leetcode.com/problems/number-of-islands/
// Approaches: 1) iterative BFS flood fill O(mn)  <- primary  2) recursive DFS  3) union-find
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: scan every cell, BFS-sink each unvisited '1'. Time O(mn), Space O(min(m,n)) queue.
// PRIMARY. Iterative on purpose: m,n <= 300 means a single snake-shaped island is 90000 cells deep,
// and recursive DFS blows the default 8MB stack on the judge.
// Marking '1' -> '0' at ENQUEUE time, not at dequeue, is what keeps a cell from entering twice.
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size(), n = m ? grid[0].size() : 0, islands = 0;
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        queue<pair<int, int>> q;
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '1') continue;
                ++islands;
                grid[i][j] = '0';
                q.push({i, j});
                while (!q.empty()) {
                    auto [r, c] = q.front();
                    q.pop();
                    for (int d = 0; d < 4; ++d) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                        if (grid[nr][nc] != '1') continue;
                        grid[nr][nc] = '0';          // mark on push, not on pop
                        q.push({nr, nc});
                    }
                }
            }
        return islands;
    }
};

// ===== Approach 2: recursive DFS. Time O(mn), Space O(mn) worst-case call stack.
// The version everybody writes first. Correct, and it does pass the judge, but the recursion depth
// equals the island size, so it is one grid shape away from a stack overflow. Know the risk.
class SolutionDFS {
    int m, n;
    void sink(vector<vector<char>>& g, int r, int c) {
        if (r < 0 || r >= m || c < 0 || c >= n || g[r][c] != '1') return;
        g[r][c] = '0';
        sink(g, r - 1, c); sink(g, r + 1, c); sink(g, r, c - 1); sink(g, r, c + 1);
    }
public:
    int numIslands(vector<vector<char>>& grid) {
        m = grid.size(); n = m ? grid[0].size() : 0;
        int islands = 0;
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                if (grid[i][j] == '1') { ++islands; sink(grid, i, j); }
        return islands;
    }
};

// ===== Approach 3: union-find. Time O(mn a(mn)), Space O(mn). Does not mutate the grid.
// Start with one component per land cell, union each cell with its left and up neighbour only
// (right and down get covered when that cell is the one scanning). Earns its slot when the grid
// is read-only, or when the follow-up adds land incrementally (LC 305, Number of Islands II).
class SolutionUnionFind {
    vector<int> p, sz;
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return true;
    }
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size(), n = m ? grid[0].size() : 0, islands = 0;
        p.resize(m * n); sz.assign(m * n, 1);
        iota(p.begin(), p.end(), 0);
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '1') continue;
                ++islands;                                    // every land cell starts its own island
                if (i && grid[i - 1][j] == '1' && unite(i * n + j, (i - 1) * n + j)) --islands;
                if (j && grid[i][j - 1] == '1' && unite(i * n + j, i * n + j - 1)) --islands;
            }
        return islands;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<char>> mk(vector<string> rows) {
    vector<vector<char>> g;
    for (auto& r : rows) g.push_back(vector<char>(r.begin(), r.end()));
    return g;
}
static void check(vector<string> rows, int want) {          // all three, small inputs only
    auto a = mk(rows), b = mk(rows), c = mk(rows);
    assert(Solution().numIslands(a) == want);
    assert(SolutionDFS().numIslands(b) == want);
    assert(SolutionUnionFind().numIslands(c) == want);
}
static void checkBig(vector<string> rows, int want) {       // skips the recursive one on purpose
    auto a = mk(rows), c = mk(rows);
    assert(Solution().numIslands(a) == want);
    assert(SolutionUnionFind().numIslands(c) == want);
}
int main() {
    check({"11110", "11010", "11000", "00000"}, 1);                  // sample 1
    check({"11000", "11000", "00100", "00011"}, 3);                  // sample 2
    check({"0"}, 0);                                                 // single water cell
    check({"1"}, 1);                                                 // single land cell
    check({"101", "010", "101"}, 5);                                 // checkerboard, diagonals do NOT connect
    check({"111", "010", "111"}, 1);                                 // H shape, one island via the bridge
    {                                                                // stress: 300x300 all land, one island,
        vector<string> rows(300, string(300, '1'));                  // 90000-cell flood fill in one BFS
        checkBig(rows, 1);
    }
    {                                                                // stress: 300x300 snake. Recursive DFS
        vector<string> rows(300, string(300, '0'));                  // would recurse ~45000 deep here.
        for (int i = 0; i < 300; i += 2) {
            rows[i] = string(300, '1');
            if (i + 1 < 300) rows[i + 1][(i / 2) % 2 ? 0 : 299] = '1';
        }
        checkBig(rows, 1);
    }
    puts("number-of-islands: ok");
}
#endif
