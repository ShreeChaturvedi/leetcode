// swim-in-rising-water | LC 778 | Hard | https://leetcode.com/problems/swim-in-rising-water/
// Approaches: 1) Dijkstra on a minimax path, O(n^2 log n)  <- primary  2) union-find over cells in
//             elevation order  3) binary search the time + BFS, the version that follows the wording
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: min-heap, minimize the maximum cell on the path. Time O(n^2 log n), Space O(n^2).
// PRIMARY.
// The answer is not a sum of costs, it is the largest elevation you are forced to step on: you swim
// instantly, so the only thing time buys is permission to enter high cells. That makes it a minimax
// (bottleneck) path problem, and Dijkstra solves it by swapping the relaxation `dist + w` for
// `max(dist, w)`. max is still monotone non-decreasing along a path, which is the only property
// Dijkstra's greedy pop needs, so the first time (n-1, n-1) comes off the heap its label is final.
class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> best(n, vector<int>(n, INT_MAX));
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;

        best[0][0] = grid[0][0];                        // you already stand on (0,0) at t = grid[0][0]
        pq.emplace(best[0][0], 0, 0);
        const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
        while (!pq.empty()) {
            auto [t, r, c] = pq.top(); pq.pop();
            if (r == n - 1 && c == n - 1) return t;
            if (t > best[r][c]) continue;               // stale heap entry
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                int nt = max(t, grid[nr][nc]);          // the bottleneck relaxation
                if (nt < best[nr][nc]) { best[nr][nc] = nt; pq.emplace(nt, nr, nc); }
            }
        }
        return -1;                                      // unreachable: the grid is fully connected
    }
};

// ===== Approach 2: union-find, flood the grid in elevation order. Time O(n^2 a(n^2)), Space O(n^2).
// Elevations are a permutation of 0..n^2-1, so "raise the water to t" is just "activate cell t".
// Activate cells in increasing elevation, union each with its already-active neighbours, and the
// first t at which corner and corner share a root is the answer. No sorting needed, and no heap.
class SolutionDSU {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<int> parent(n * n), at(n * n);
        for (int i = 0; i < n * n; ++i) parent[i] = i;
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c) at[grid[r][c]] = r * n + c;   // elevation -> cell index

        vector<char> active(n * n, 0);
        const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
        for (int t = 0; t < n * n; ++t) {
            int cell = at[t], r = cell / n, c = cell % n;
            active[cell] = 1;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                if (active[nr * n + nc]) unite(parent, cell, nr * n + nc);
            }
            if (active[0] && active[n * n - 1] && find(parent, 0) == find(parent, n * n - 1)) return t;
        }
        return n * n - 1;
    }

private:
    int find(vector<int>& p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
    void unite(vector<int>& p, int a, int b) { a = find(p, a); b = find(p, b); if (a != b) p[a] = b; }
};

// ===== Approach 3: binary search t, BFS to test it. Time O(n^2 log(n^2)), Space O(n^2).
// Reachability at time t is monotone (more water never disconnects anything), so bisect t and ask
// "is (n-1,n-1) reachable using only cells <= t". Slowest of the three, but it is the literal reading
// of the problem and needs no idea beyond BFS.
class SolutionBinarySearch {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        int lo = grid[0][0], hi = n * n - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (reaches(grid, mid)) hi = mid; else lo = mid + 1;
        }
        return lo;
    }

private:
    bool reaches(const vector<vector<int>>& grid, int t) {
        int n = grid.size();
        if (grid[0][0] > t) return false;
        vector<vector<char>> seen(n, vector<char>(n, 0));
        queue<pair<int, int>> q;
        q.emplace(0, 0);
        seen[0][0] = 1;
        const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            if (r == n - 1 && c == n - 1) return true;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                if (seen[nr][nc] || grid[nr][nc] > t) continue;
                seen[nr][nc] = 1;
                q.emplace(nr, nc);
            }
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> grid, int want) {
    assert(Solution().swimInWater(grid) == want);
    assert(SolutionDSU().swimInWater(grid) == want);
    assert(SolutionBinarySearch().swimInWater(grid) == want);
}
int main() {
    check({{0, 2}, {1, 3}}, 3);                                 // sample 1
    check({{0, 1, 2, 3, 4},                                     // sample 2: the spiral, answer 16
           {24, 23, 22, 21, 5},
           {12, 13, 14, 15, 16},
           {11, 17, 18, 19, 20},
           {10, 9, 8, 7, 6}}, 16);
    check({{0}}, 0);                                            // n = 1, start is the end
    check({{3, 2}, {0, 1}}, 3);                                 // the start cell itself is the bottleneck
    check({{0, 1}, {2, 3}}, 3);                                 // corner is the max, both routes tie
    check({{0, 3}, {1, 2}}, 2);                                 // going around beats the direct step
    check({{0, 1, 2}, {5, 4, 3}, {6, 7, 8}}, 8);                // snake: forced through everything

    // Brute force cross-check on random 1..4 sized grids: try every t and BFS.
    mt19937 rng(778);
    for (int trial = 0; trial < 400; ++trial) {
        int n = 1 + rng() % 4;
        vector<int> vals(n * n);
        iota(vals.begin(), vals.end(), 0);                      // elevations are a permutation
        shuffle(vals.begin(), vals.end(), rng);
        vector<vector<int>> grid(n, vector<int>(n));
        for (int i = 0; i < n * n; ++i) grid[i / n][i % n] = vals[i];

        int want = -1;                                          // smallest t whose sublevel set connects
        for (int t = 0; t < n * n && want < 0; ++t) {
            vector<vector<char>> seen(n, vector<char>(n, 0));
            if (grid[0][0] > t) continue;
            vector<pair<int, int>> st{{0, 0}};
            seen[0][0] = 1;
            while (!st.empty()) {
                auto [r, c] = st.back(); st.pop_back();
                const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                    if (seen[nr][nc] || grid[nr][nc] > t) continue;
                    seen[nr][nc] = 1;
                    st.push_back({nr, nc});
                }
            }
            if (seen[n - 1][n - 1]) want = t;
        }
        check(grid, want);
    }

    // n = 50, the stated limit, elevations 0..2499 in row-major order: the path must reach 2499.
    {
        const int n = 50;
        vector<vector<int>> grid(n, vector<int>(n));
        for (int i = 0; i < n * n; ++i) grid[i / n][i % n] = i;
        check(grid, n * n - 1);
    }
    puts("swim-in-rising-water: ok");
}
#endif
