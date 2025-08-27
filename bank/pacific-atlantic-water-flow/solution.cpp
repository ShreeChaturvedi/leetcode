// pacific-atlantic-water-flow | LC 417 | Medium | https://leetcode.com/problems/pacific-atlantic-water-flow/
// Approaches: 1) reverse BFS from both coastlines O(mn)  <- primary  2) per-cell forward DFS O((mn)^2)
// The whole trick is flipping the direction. Water flows DOWNHILL to the ocean, so start AT each
// ocean and walk UPHILL (neighbour height >= current), marking everything that can drain there.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two multi-source BFS floods, intersect. Time O(mn), Space O(mn). PRIMARY.
// Seed the Pacific set with row 0 and column 0, the Atlantic set with row m-1 and column n-1.
// Answer = cells reached by both. Each cell is enqueued at most once per ocean.
class Solution {
    void flood(vector<vector<int>>& h, vector<vector<char>>& seen, queue<pair<int, int>>& q) {
        int m = h.size(), n = h[0].size();
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n || seen[nr][nc]) continue;
                if (h[nr][nc] < h[r][c]) continue;        // uphill only: >= is the reverse of "can flow"
                seen[nr][nc] = 1;
                q.push({nr, nc});
            }
        }
    }
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int m = heights.size(), n = m ? heights[0].size() : 0;
        if (!m || !n) return {};
        vector<vector<char>> pac(m, vector<char>(n, 0)), atl(m, vector<char>(n, 0));
        queue<pair<int, int>> qp, qa;
        for (int c = 0; c < n; ++c) {
            pac[0][c] = 1;         qp.push({0, c});
            atl[m - 1][c] = 1;     qa.push({m - 1, c});
        }
        for (int r = 0; r < m; ++r) {
            pac[r][0] = 1;         qp.push({r, 0});
            atl[r][n - 1] = 1;     qa.push({r, n - 1});
        }
        flood(heights, pac, qp);
        flood(heights, atl, qa);
        vector<vector<int>> res;
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c)
                if (pac[r][c] && atl[r][c]) res.push_back({r, c});
        return res;
    }
};

// ===== Approach 2: from every cell, DFS downhill and see which oceans it reaches.
// Time O((mn)^2) worst case, Space O(mn). At 200x200 that is 1.6e9 steps, too slow for the judge.
// Kept because it is the literal reading of the statement and shows what the flip buys you.
class SolutionBrute {
    int m, n;
    void go(vector<vector<int>>& h, int r, int c, vector<vector<char>>& seen, bool& pac, bool& atl) {
        seen[r][c] = 1;
        if (r == 0 || c == 0) pac = true;
        if (r == m - 1 || c == n - 1) atl = true;
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; ++d) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= m || nc < 0 || nc >= n || seen[nr][nc]) continue;
            if (h[nr][nc] > h[r][c]) continue;            // downhill (or flat) only
            go(h, nr, nc, seen, pac, atl);
        }
    }
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        m = heights.size(); n = m ? heights[0].size() : 0;
        vector<vector<int>> res;
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) {
                vector<vector<char>> seen(m, vector<char>(n, 0));
                bool pac = false, atl = false;
                go(heights, r, c, seen, pac, atl);
                if (pac && atl) res.push_back({r, c});
            }
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<int>> norm(vector<vector<int>> v) { sort(v.begin(), v.end()); return v; }
static void check(vector<vector<int>> h, vector<vector<int>> want) {
    want = norm(want);                                    // output order is unspecified
    assert(norm(Solution().pacificAtlantic(h)) == want);
    assert(norm(SolutionBrute().pacificAtlantic(h)) == want);
}
int main() {
    check({{1, 2, 2, 3, 5},                               // sample 1
           {3, 2, 3, 4, 4},
           {2, 4, 5, 3, 1},
           {6, 7, 1, 4, 5},
           {5, 1, 1, 2, 4}},
          {{0, 4}, {1, 3}, {1, 4}, {2, 2}, {3, 0}, {3, 1}, {4, 0}});
    check({{1}}, {{0, 0}});                               // sample 2, 1x1 touches both oceans
    check({{1, 1}, {1, 1}}, {{0, 0}, {0, 1}, {1, 0}, {1, 1}});   // all flat: every cell qualifies
    check({{1, 2, 3}}, {{0, 0}, {0, 1}, {0, 2}});         // single row: every cell is on both coasts
    check({{3}, {2}, {1}}, {{0, 0}, {1, 0}, {2, 0}});     // single column, same reason
    {                                                     // a strict staircase down to the Atlantic:
        vector<vector<int>> h{{5, 4, 3},                  // only the Pacific coast can reach both
                              {4, 3, 2},
                              {3, 2, 1}};
        check(h, {{0, 0}, {0, 1}, {0, 2}, {1, 0}, {2, 0}});
    }
    {                                                     // stress: 200x200, only the fast one.
        int m = 200, n = 200;                             // heights descend toward the Atlantic corner,
        vector<vector<int>> h(m, vector<int>(n));         // so every cell drains to it, and only the
        for (int r = 0; r < m; ++r)                       // Pacific edge drains to the Pacific.
            for (int c = 0; c < n; ++c) h[r][c] = 100000 - r - c;
        auto got = Solution().pacificAtlantic(h);
        assert(got.size() == (size_t)(m + n - 1));
    }
    puts("pacific-atlantic-water-flow: ok");
}
#endif
