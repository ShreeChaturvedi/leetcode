// path-with-minimum-effort | LC 1631 | Medium | https://leetcode.com/problems/path-with-minimum-effort/
// Approaches: 1) Dijkstra on the bottleneck (minimax) metric O(RC log RC) <- primary
// 2) binary search the effort + BFS reachability O(RC log H)  3) Kruskal / union-find on sorted edges
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Dijkstra where "distance" is the largest edge on the path, not the sum. Time
// O(RC log(RC)), Space O(RC). PRIMARY.
//
// A route's cost is max |height difference| over its consecutive cells, so this is the classic
// bottleneck-shortest-path (minimax path) problem. The only change from textbook Dijkstra is the
// relaxation:
//     sum version:  cand = dist[u] + w(u,v)
//     this version: cand = max(dist[u], w(u,v))
// Dijkstra's correctness argument survives verbatim because max, like +, is monotone and never
// decreases: max(d, w) >= d for w >= 0, so extending a path never makes it cheaper. That is the exact
// property the "pop the smallest, it is final" invariant needs. If edge weights could be negative this
// would break, and here they are absolute differences, so they cannot.
//
// The cell is finalised WHEN POPPED, not when pushed. Marking cells done at push time is the standard
// way to get this wrong, and sample 1 already catches it: the good route to (2,2) goes down the left
// column, which is discovered after the cheap-looking route across the top has already reached (2,2)
// with effort 3. See the note in main().
//
// Lazy deletion (`if (d > dist[r][c]) continue;`) instead of decrease-key: std::priority_queue has no
// decrease-key, and a cell can be pushed once per relaxation, so stale entries must be skipped. The
// queue holds O(RC) entries because there are O(RC) edges.
//
// Movement is 4-directional and unrestricted, so a right/down-only DP is wrong. Sample 3 is exactly
// that counterexample: its zero-effort route has to walk down, right, then back UP a column.
//
// Bounds: R, C <= 100 so at most 10^4 cells and ~2*10^4 edges; heights <= 10^6 so every effort fits in
// int with room to spare and no widening is needed. A 1x1 grid needs no moves, so the answer is 0 and
// the loop returns dist[0][0] = 0 immediately.
class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int R = heights.size(), C = heights[0].size();
        vector<vector<int>> dist(R, vector<int>(C, INT_MAX));
        dist[0][0] = 0;
        // (effort so far, row, col), smallest effort first
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
        pq.push({0, 0, 0});
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!pq.empty()) {
            auto [d, r, c] = pq.top();
            pq.pop();
            if (d > dist[r][c]) continue;                   // stale entry, already improved
            if (r == R - 1 && c == C - 1) return d;         // popped => final, safe to stop early
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                int cand = max(d, abs(heights[nr][nc] - heights[r][c]));    // max, not +
                if (cand < dist[nr][nc]) {
                    dist[nr][nc] = cand;
                    pq.push({cand, nr, nc});
                }
            }
        }
        return dist[R - 1][C - 1];                          // unreachable in a grid, kept for totality
    }
};

// ===== Approach 2: binary search the answer, BFS over edges of weight <= k. Time O(RC log H) where H
// is the height range, Space O(RC). Kept because it is the reduction the hints push and because it is
// the shape to reach for when the metric is not something Dijkstra can relax (any monotone predicate
// works). "Can I get there with effort <= k" is monotone in k, which is what makes the search legal.
// The search range is [0, max adjacent difference]; starting at 1 would miss sample 3's answer of 0.
class SolutionBinarySearch {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int R = heights.size(), C = heights[0].size();
        const int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        int hi = 0;
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c)
                for (int k = 0; k < 4; ++k) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                    hi = max(hi, abs(heights[nr][nc] - heights[r][c]));
                }
        auto reachable = [&](int limit) {
            vector<vector<char>> seen(R, vector<char>(C, 0));
            vector<pair<int, int>> stk{{0, 0}};
            seen[0][0] = 1;
            while (!stk.empty()) {
                auto [r, c] = stk.back();
                stk.pop_back();
                if (r == R - 1 && c == C - 1) return true;
                for (int k = 0; k < 4; ++k) {
                    int nr = r + dr[k], nc = c + dc[k];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C || seen[nr][nc]) continue;
                    if (abs(heights[nr][nc] - heights[r][c]) > limit) continue;
                    seen[nr][nc] = 1;
                    stk.push_back({nr, nc});
                }
            }
            return false;
        };
        int lo = 0;                                         // 0 is a legal answer (sample 3)
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (reachable(mid)) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};

// ===== Approach 3: Kruskal. Sort all grid edges by weight and add them cheapest first; the answer is
// the weight of the edge that first connects (0,0) to (R-1,C-1). Time O(RC log(RC)), Space O(RC).
// Kept because it is the cleanest statement of why the metric is a bottleneck: the minimax path
// between two nodes is exactly the maximum edge on their path in the minimum spanning tree, so adding
// edges in increasing weight and watching for the merge reads the answer off directly. It is also the
// version that answers many (source, target) pairs after one sort.
class SolutionKruskal {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int R = heights.size(), C = heights[0].size();
        vector<array<int, 3>> edges;                        // {weight, cellA, cellB}
        auto id = [&](int r, int c) { return r * C + c; };
        for (int r = 0; r < R; ++r)
            for (int c = 0; c < C; ++c) {
                if (r + 1 < R) edges.push_back({abs(heights[r + 1][c] - heights[r][c]), id(r, c), id(r + 1, c)});
                if (c + 1 < C) edges.push_back({abs(heights[r][c + 1] - heights[r][c]), id(r, c), id(r, c + 1)});
            }
        sort(edges.begin(), edges.end(),
             [](const array<int, 3>& a, const array<int, 3>& b) { return a[0] < b[0]; });
        vector<int> par(R * C), sz(R * C, 1);
        iota(par.begin(), par.end(), 0);
        auto find = [&](int x) {
            while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
            return x;
        };
        int src = id(0, 0), dst = id(R - 1, C - 1);
        if (src == dst) return 0;                           // 1x1 grid: no move, no effort
        for (const array<int, 3>& e : edges) {
            int a = find(e[1]), b = find(e[2]);
            if (a != b) {
                if (sz[a] < sz[b]) swap(a, b);
                par[b] = a;
                sz[a] += sz[b];
            }
            if (find(src) == find(dst)) return e[0];        // this edge closed the connection
        }
        return 0;                                           // grid is always connected, unreachable
    }
};

#ifndef LEETCODE_SUBMIT
// The wrong solution worth naming: a DP that only allows right and down moves. It is not given its own
// Solution class because official sample 3 already refutes it, so no constructed input is needed.
static int monotoneDP(const vector<vector<int>>& h) {
    int R = h.size(), C = h[0].size();
    vector<vector<int>> dp(R, vector<int>(C, INT_MAX));
    dp[0][0] = 0;
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c) {
            if (r) dp[r][c] = min(dp[r][c], max(dp[r - 1][c], abs(h[r][c] - h[r - 1][c])));
            if (c) dp[r][c] = min(dp[r][c], max(dp[r][c - 1], abs(h[r][c] - h[r][c - 1])));
        }
    return dp[R - 1][C - 1];
}
static void check(vector<vector<int>> h, int want) {
    vector<vector<int>> a = h, b = h, c = h;
    assert(Solution().minimumEffortPath(a) == want);
    assert(SolutionBinarySearch().minimumEffortPath(b) == want);
    assert(SolutionKruskal().minimumEffortPath(c) == want);
}
int main() {
    check({{1, 2, 2}, {3, 8, 2}, {5, 3, 5}}, 2);            // sample 1
    check({{1, 2, 3}, {3, 8, 4}, {5, 3, 5}}, 1);            // sample 2
    check({{1, 2, 1, 1, 1},                                 // sample 3: the 0-effort route goes UP
           {1, 2, 1, 2, 1},
           {1, 2, 1, 2, 1},
           {1, 2, 1, 2, 1},
           {1, 1, 1, 2, 1}}, 0);
    // Sample 3 is the counterexample to right/down-only DP, so that wrong answer needs no new input.
    assert(monotoneDP({{1, 2, 1, 1, 1},
                       {1, 2, 1, 2, 1},
                       {1, 2, 1, 2, 1},
                       {1, 2, 1, 2, 1},
                       {1, 1, 1, 2, 1}}) == 1);             // says 1, the real answer is 0
    // Sample 1 is the counterexample to finalising a cell when it is PUSHED rather than popped: the
    // top route reaches (2,2) with effort 3 before the left-column route reaches it with 2.

    check({{1}}, 0);                                        // 1x1: the stated minimum, no moves at all
    check({{1, 10}}, 9);                                    // single row, forced
    check({{1}, {10}}, 9);                                  // single column, forced
    check({{1, 1000000}}, 999999);                          // stated height extremes, max possible effort
    check({{1000000, 1}}, 999999);
    check({{5, 5, 5}, {5, 5, 5}, {5, 5, 5}}, 0);            // flat grid
    check({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, 3);            // every step down costs 3, right costs 1
    // A detour that is longer but cheaper: the direct right/down route pays 100, going around pays 1.
    check({{1, 100, 2}, {2, 100, 3}, {3, 4, 4}}, 1);

    for (int t = 0; t < 1500; ++t) {                        // randomised agreement between all three
        mt19937 rng(1631 + t);
        int R = (int)(rng() % 5) + 1, C = (int)(rng() % 5) + 1;
        int span = (t % 3 == 0) ? 3 : 25;                   // narrow span forces ties and 0 answers
        vector<vector<int>> h(R, vector<int>(C));
        for (auto& row : h)
            for (int& x : row) x = (int)(rng() % span) + 1; // heights[i][j] >= 1
        vector<vector<int>> a = h, b = h, c = h;
        int want = Solution().minimumEffortPath(a);
        assert(SolutionBinarySearch().minimumEffortPath(b) == want);
        assert(SolutionKruskal().minimumEffortPath(c) == want);
        assert(monotoneDP(h) >= want);                      // restricting moves can never help
    }
    {                                                       // R, C at the stated limit of 100
        int n = 100;
        vector<vector<int>> flat(n, vector<int>(n, 7));
        check(flat, 0);
        vector<vector<int>> ramp(n, vector<int>(n));
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c) ramp[r][c] = r * n + c + 1;     // +1 right, +n down
        check(ramp, n);                                     // any route must take n-1 down steps of n
        mt19937 rng(20201);
        vector<vector<int>> noise(n, vector<int>(n));
        for (auto& row : noise)
            for (int& x : row) x = (int)(rng() % 1000000) + 1;
        vector<vector<int>> a = noise, b = noise, c = noise;
        int want = Solution().minimumEffortPath(a);
        assert(SolutionBinarySearch().minimumEffortPath(b) == want);
        assert(SolutionKruskal().minimumEffortPath(c) == want);
        // A 1-wide zero-effort corridor buried in a maximally hostile grid.
        vector<vector<int>> maze(n, vector<int>(n, 1000000));
        for (int c = 0; c < n; ++c) maze[0][c] = 1;         // top row, then down the last column
        for (int r = 0; r < n; ++r) maze[r][n - 1] = 1;
        check(maze, 0);
    }
    puts("path-with-minimum-effort: ok");
}
#endif
