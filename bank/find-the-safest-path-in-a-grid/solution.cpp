// find-the-safest-path-in-a-grid | LC 2812 | Medium |
// https://leetcode.com/problems/find-the-safest-path-in-a-grid/
// Approaches: 0) multi-source BFS for the distance field (every approach starts here)
//             1) best-first search on the bottleneck value, a max-heap Dijkstra, O(n^2 log n)  <- primary
//             2) binary search on the answer + reachability BFS over cells with d >= v, O(n^2 log n)
//             3) the version that skips the starting cell's own distance, kept as the counterexample
//
// Two independent halves.
//
// Half one, the distance field. safeness is measured against the NEAREST thief, so precompute
// d[r][c] = Manhattan distance from (r, c) to the closest 1. Seed a queue with every thief at
// distance 0 and run one BFS: on an unobstructed 4-connected grid, BFS layers ARE Manhattan balls, so
// the layer a cell is discovered in is exactly its Manhattan distance to the nearest source. One pass,
// O(n^2), regardless of how many thieves there are. Doing a per-cell scan over all thieves instead is
// O(n^4) = 2.5 * 10^10 at n = 400.
//
// Half two, the path. The safeness of a path is the MINIMUM d over its cells, and we want the maximum
// such minimum: a widest-path / bottleneck problem, not a shortest-path one. Dijkstra transfers
// directly with (min, max) replacing (+, min): the value of extending a path into a neighbour is
// min(current, d[neighbour]), and a max-heap always finalises the cell with the best achievable
// bottleneck. Equivalently, binary search v and ask whether (0, 0) and (n-1, n-1) are still connected
// once every cell with d < v is deleted; feasibility is monotone in v, which is what makes the search
// legal.
//
// The trap is the endpoints. Both (0, 0) and (n-1, n-1) are cells OF the path, so their own d values
// cap the answer. Example 1 answers 0 precisely because both corners hold thieves. Forgetting the
// start alone survives all three official examples (in example 2 and 3 the start is not the
// bottleneck, and in example 1 the destination is a thief so the answer is 0 either way), so
// SolutionNoStartWRONG below is pinned to the separating input [[1,0,0],[0,0,0],[0,0,0]]: the truth is
// 0 because the walk begins standing on the thief, and the buggy version reports 1.
//
// n <= 400, at least one thief is guaranteed (so the BFS never leaves a -1 behind), and distances stay
// under 2n, so everything is int.
#include <bits/stdc++.h>
using namespace std;

namespace {
// Multi-source BFS: d[r][c] = Manhattan distance to the nearest thief. Shared by every approach.
vector<vector<int>> thiefDistance(const vector<vector<int>>& grid) {
    int n = grid.size();
    vector<vector<int>> d(n, vector<int>(n, -1));
    queue<pair<int, int>> q;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (grid[i][j] == 1) {
                d[i][j] = 0;
                q.emplace(i, j);
            }
    const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();
        for (int k = 0; k < 4; ++k) {
            int ni = i + di[k], nj = j + dj[k];
            if (ni < 0 || ni >= n || nj < 0 || nj >= n || d[ni][nj] != -1) continue;
            d[ni][nj] = d[i][j] + 1;
            q.emplace(ni, nj);
        }
    }
    return d;
}
}  // namespace

// ===== Approach 1: max-heap bottleneck search. Time O(n^2 log n), Space O(n^2). PRIMARY.
// best[cell] is the largest bottleneck of any path from (0, 0) to that cell. Seeding it with d[0][0]
// is what makes the start count; popping the destination is the finalisation, so it can return early.
class Solution {
public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> d = thiefDistance(grid);
        vector<vector<int>> best(n, vector<int>(n, -1));
        priority_queue<pair<int, int>> pq;  // (bottleneck, cell id), max-heap
        best[0][0] = d[0][0];
        pq.emplace(best[0][0], 0);
        const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [v, id] = pq.top();
            pq.pop();
            int i = id / n, j = id % n;
            if (i == n - 1 && j == n - 1) return v;
            if (v < best[i][j]) continue;  // stale entry, a heap has no decrease-key
            for (int k = 0; k < 4; ++k) {
                int ni = i + di[k], nj = j + dj[k];
                if (ni < 0 || ni >= n || nj < 0 || nj >= n) continue;
                int nv = min(v, d[ni][nj]);
                if (nv > best[ni][nj]) {
                    best[ni][nj] = nv;
                    pq.emplace(nv, ni * n + nj);
                }
            }
        }
        return best[n - 1][n - 1];  // unreachable: the grid is always fully connected
    }
};

// ===== Approach 2: binary search the answer. Time O(n^2 log n), Space O(n^2).
// feasible(v) is monotone decreasing in v, so the largest feasible v is a clean binary search. Note
// the check tests the start and the destination against v like any other cell.
class SolutionBinarySearch {
public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> d = thiefDistance(grid);
        int lo = 0, hi = min(d[0][0], d[n - 1][n - 1]);  // no path can beat either endpoint
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (feasible(d, mid)) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }

private:
    bool feasible(const vector<vector<int>>& d, int v) {
        int n = d.size();
        if (d[0][0] < v || d[n - 1][n - 1] < v) return false;
        vector<vector<char>> seen(n, vector<char>(n, 0));
        queue<pair<int, int>> q;
        q.emplace(0, 0);
        seen[0][0] = 1;
        const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [i, j] = q.front();
            q.pop();
            if (i == n - 1 && j == n - 1) return true;
            for (int k = 0; k < 4; ++k) {
                int ni = i + di[k], nj = j + dj[k];
                if (ni < 0 || ni >= n || nj < 0 || nj >= n || seen[ni][nj] || d[ni][nj] < v) continue;
                seen[ni][nj] = 1;
                q.emplace(ni, nj);
            }
        }
        return false;
    }
};

// ===== Approach 3: the WRONG start. Kept only as the counterexample.
// Seeding the search with "infinite safeness" at (0, 0) drops the starting cell from the minimum.
class SolutionNoStartWRONG {
public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> d = thiefDistance(grid);
        vector<vector<int>> best(n, vector<int>(n, -1));
        priority_queue<pair<int, int>> pq;
        best[0][0] = INT_MAX;
        pq.emplace(INT_MAX, 0);
        const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [v, id] = pq.top();
            pq.pop();
            int i = id / n, j = id % n;
            if (i == n - 1 && j == n - 1) return v;
            if (v < best[i][j]) continue;
            for (int k = 0; k < 4; ++k) {
                int ni = i + di[k], nj = j + dj[k];
                if (ni < 0 || ni >= n || nj < 0 || nj >= n) continue;
                int nv = min(v, d[ni][nj]);
                if (nv > best[ni][nj]) {
                    best[ni][nj] = nv;
                    pq.emplace(nv, ni * n + nj);
                }
            }
        }
        return best[n - 1][n - 1];
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
using Grid = vector<vector<int>>;

void check(Grid grid, int want) {
    Grid a = grid, b = grid;
    assert(Solution().maximumSafenessFactor(a) == want);
    assert(SolutionBinarySearch().maximumSafenessFactor(b) == want);
}

// Ground truth on small grids: the distance field straight from the definition (scan every thief),
// then exhaustive enumeration of simple paths.
int bruteForce(const Grid& grid) {
    int n = grid.size();
    Grid d(n, vector<int>(n, INT_MAX));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            for (int a = 0; a < n; ++a)
                for (int b = 0; b < n; ++b)
                    if (grid[a][b] == 1) d[i][j] = min(d[i][j], abs(i - a) + abs(j - b));
    int best = -1;
    vector<vector<char>> vis(n, vector<char>(n, 0));
    const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
    auto dfs = [&](auto&& self, int i, int j, int cur) -> void {
        cur = min(cur, d[i][j]);
        if (cur <= best) return;  // cannot improve
        if (i == n - 1 && j == n - 1) { best = cur; return; }
        vis[i][j] = 1;
        for (int k = 0; k < 4; ++k) {
            int ni = i + di[k], nj = j + dj[k];
            if (ni < 0 || ni >= n || nj < 0 || nj >= n || vis[ni][nj]) continue;
            self(self, ni, nj, cur);
        }
        vis[i][j] = 0;
    };
    dfs(dfs, 0, 0, INT_MAX);
    return best;
}
}  // namespace

int main() {
    check({{1, 0, 0}, {0, 0, 0}, {0, 0, 1}}, 0);  // sample 1: both corners hold thieves
    check({{0, 0, 1}, {0, 0, 0}, {0, 0, 0}}, 2);  // sample 2
    check({{0, 0, 0, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {1, 0, 0, 0}}, 2);  // sample 3

    // the separating input for "the starting cell does not count": one thief, sitting on the start.
    // All three official samples agree with the buggy version, this one does not.
    {
        Grid g{{1, 0, 0}, {0, 0, 0}, {0, 0, 0}};
        check(g, 0);
        assert(SolutionNoStartWRONG().maximumSafenessFactor(g) == 1);
        Grid s1{{1, 0, 0}, {0, 0, 0}, {0, 0, 1}}, s2{{0, 0, 1}, {0, 0, 0}, {0, 0, 0}};
        Grid s3{{0, 0, 0, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {1, 0, 0, 0}};
        assert(SolutionNoStartWRONG().maximumSafenessFactor(s1) == 0);
        assert(SolutionNoStartWRONG().maximumSafenessFactor(s2) == 2);
        assert(SolutionNoStartWRONG().maximumSafenessFactor(s3) == 2);
    }

    check({{1}}, 0);           // n == 1, start == destination, and it must hold the thief
    check({{1, 0}, {0, 0}}, 0);  // thief on the start
    check({{0, 0}, {0, 1}}, 0);  // thief on the destination
    check({{0, 1}, {0, 0}}, 1);  // the safest route hugs the far corner; both endpoints are 1 away
    // a thief dead centre: every route squeezes past it
    check({{0, 0, 0, 0, 0},
           {0, 0, 0, 0, 0},
           {0, 0, 1, 0, 0},
           {0, 0, 0, 0, 0},
           {0, 0, 0, 0, 0}}, 2);
    // thieves along the whole top row: the answer is capped by the start, one row below the wall
    check({{0, 0, 0}, {1, 1, 1}, {0, 0, 0}}, 0);

    // randomised cross-check against exhaustive path enumeration
    {
        mt19937 rng(2812);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + (int)(rng() % 4);
            Grid g(n, vector<int>(n, 0));
            int thieves = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (rng() % 5 == 0) { g[i][j] = 1; ++thieves; }
            if (!thieves) g[rng() % n][rng() % n] = 1;  // at least one thief is guaranteed
            check(g, bruteForce(g));
        }
    }

    // the two approaches against each other on grids too big to enumerate paths for
    {
        mt19937 rng(7);
        for (int t = 0; t < 40; ++t) {
            int n = 5 + (int)(rng() % 20);
            Grid g(n, vector<int>(n, 0));
            int thieves = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (rng() % 30 == 0) { g[i][j] = 1; ++thieves; }
            if (!thieves) g[rng() % n][rng() % n] = 1;
            Grid a = g, b = g;
            assert(Solution().maximumSafenessFactor(a) == SolutionBinarySearch().maximumSafenessFactor(b));
        }
    }

    // n at the stated limit. A single thief in one corner makes the opposite corner the safest place
    // to be and forces the bottleneck to sit on the start; the per-cell-scan distance field would be
    // 2.5 * 10^10 operations here.
    {
        int n = 400;
        Grid g(n, vector<int>(n, 0));
        g[0][0] = 1;
        check(g, 0);              // the start is the thief
        Grid h(n, vector<int>(n, 0));
        h[0][n - 1] = 1;          // thief in the top-right corner
        // d[0][0] = n - 1 and d[n-1][n-1] = n - 1, and the route down the left edge then along the
        // bottom never gets closer than that.
        check(h, n - 1);
        Grid diag(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i) diag[i][n - 1 - i] = 1;  // thieves on the anti-diagonal
        check(diag, 0);           // it cuts the grid in two, so every route steps onto a thief
    }

    puts("find-the-safest-path-in-a-grid: ok");
}
#endif
