// flood-fill | LC 733 | Easy | https://leetcode.com/problems/flood-fill/
// Approaches: 1) DFS from the start pixel O(mn)  <- primary   2) BFS with an explicit queue O(mn)
// C++ only: the recursion-depth story is the same and the grid walk is identical.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: DFS, recolour in place. Time O(mn), Space O(mn) worst-case recursion. PRIMARY.
// The trap: if color already equals the starting pixel's colour, recolouring changes nothing, so the
// "already visited" test never fires and the recursion never terminates. Bail out up front.
// Recolouring in place doubles as the visited marker, so no separate seen[][] is needed.
class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int start = image[sr][sc];
        if (start == color) return image;           // guard against the infinite recursion
        fill(image, sr, sc, start, color);
        return image;
    }

private:
    void fill(vector<vector<int>>& g, int r, int c, int from, int to) {
        if (r < 0 || r >= (int)g.size() || c < 0 || c >= (int)g[0].size()) return;
        if (g[r][c] != from) return;
        g[r][c] = to;
        fill(g, r + 1, c, from, to);
        fill(g, r - 1, c, from, to);
        fill(g, r, c + 1, from, to);
        fill(g, r, c - 1, from, to);
    }
};

// ===== Approach 2: BFS with a queue. Time O(mn), Space O(mn). No recursion, so no stack-depth worry
// on a 50x50 grid that is one long snake. Recolour on push, not on pop, or a cell can enter twice.
class SolutionBFS {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int start = image[sr][sc];
        if (start == color) return image;
        int m = (int)image.size(), n = (int)image[0].size();
        queue<pair<int, int>> q;
        q.push({sr, sc});
        image[sr][sc] = color;
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                if (image[nr][nc] != start) continue;
                image[nr][nc] = color;              // mark on push
                q.push({nr, nc});
            }
        }
        return image;
    }
};

#ifndef LEETCODE_SUBMIT
using Grid = vector<vector<int>>;

static void check(Grid image, int sr, int sc, int color, Grid want) {
    Grid a = image, b = image;
    assert(Solution().floodFill(a, sr, sc, color) == want);
    assert(SolutionBFS().floodFill(b, sr, sc, color) == want);
}

int main() {
    check({{1, 1, 1}, {1, 1, 0}, {1, 0, 1}}, 1, 1, 2,
          {{2, 2, 2}, {2, 2, 0}, {2, 0, 1}});                       // sample 1: the far corner is not connected
    check({{0, 0, 0}, {0, 0, 0}}, 0, 0, 0,
          {{0, 0, 0}, {0, 0, 0}});                                  // sample 2: color == start, the infinite-loop case
    check({{5}}, 0, 0, 7, {{7}});                                   // 1x1 grid
    check({{1, 2, 1}}, 0, 0, 9, {{9, 2, 1}});                       // a single row, blocked immediately
    check({{1}, {1}, {2}}, 2, 0, 3, {{1}, {1}, {3}});               // a single column, start at the bottom
    check({{1, 0, 1}, {0, 1, 0}, {1, 0, 1}}, 1, 1, 4,
          {{1, 0, 1}, {0, 4, 0}, {1, 0, 1}});                       // diagonals are NOT adjacent
    {                                                               // 50x50 all one colour: whole grid flips
        Grid g(50, vector<int>(50, 1));
        Grid want(50, vector<int>(50, 8));
        check(g, 25, 25, 8, want);
    }
    {                                       // 50x50 boustrophedon snake: one width-1 path, deepest DFS
        Grid g(50, vector<int>(50, 9));     // full rows joined by a single connector cell each time
        for (int r = 0; r < 50; r += 2) for (int c = 0; c < 50; ++c) g[r][c] = 1;
        for (int r = 1; r < 50; r += 2) g[r][(r / 2) % 2 == 0 ? 49 : 0] = 1;
        Grid a = g, b = g;
        Grid ra = Solution().floodFill(a, 0, 0, 5);
        Grid rb = SolutionBFS().floodFill(b, 0, 0, 5);
        assert(ra == rb);
        int painted = 0;
        for (auto& row : ra) for (int v : row) if (v == 5) ++painted;
        assert(painted == 25 * 50 + 25);    // 25 full rows plus 25 connectors, all one region
    }
    puts("flood-fill: ok");
}
#endif
