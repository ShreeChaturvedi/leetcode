// 01-matrix | LC 542 | Medium | https://leetcode.com/problems/01-matrix/
// Approaches: 1) multi-source BFS from every 0 at once, O(m*n)  <- primary
//             2) two-pass DP (down-right sweep, then up-left sweep), O(m*n), no queue
//             3) the one-sweep DP, kept only as the counterexample
//
// The naive answer runs a BFS per 1-cell, which is O((m*n)^2) = 10^8 cell visits at the stated limit
// m*n <= 10^4 and is the classic way to TLE this. Invert it: seed the queue with EVERY 0 at distance 0
// and expand once. BFS off a set of sources computes the distance to the NEAREST source for free,
// because the frontier at step d is exactly the set of cells whose nearest 0 is d away. Each cell is
// dequeued once, so it is O(m*n) total no matter how many zeros there are.
//
// The DP alternative works because a shortest path to a 0 is monotone in neither direction on its own
// but decomposes into "the step to the neighbour that is closer": a down-right sweep resolves every
// cell whose nearest 0 is up or left of it, and an up-left sweep resolves the rest. One sweep alone is
// wrong and BOTH official samples fail to expose it (in sample 1 and sample 2 every 1 has a 0 above or
// to its left), which is why SolutionOneSweepWRONG below is asserted against the separating input
// [[1,0]]: the only 0 is to the RIGHT, so the forward sweep never sees it.
//
// The statement guarantees at least one 0, so no cell is unreachable and no INF survives.
// m and n go up to 10^4 individually while m*n <= 10^4, so a 1 x 10^4 or 10^4 x 1 strip is legal;
// nothing here assumes a squarish grid. Max distance is under m + n, so int is plenty.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: multi-source BFS. Time O(m*n), Space O(m*n). PRIMARY.
// dist doubles as the visited marker: -1 means "not reached yet", which is why the 0-cells are
// initialised to 0 and pushed before the loop starts rather than discovered during it.
class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, -1));
        queue<pair<int, int>> q;
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                if (mat[i][j] == 0) {
                    dist[i][j] = 0;
                    q.emplace(i, j);
                }
        const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [i, j] = q.front();
            q.pop();
            for (int d = 0; d < 4; ++d) {
                int ni = i + di[d], nj = j + dj[d];
                if (ni < 0 || ni >= m || nj < 0 || nj >= n || dist[ni][nj] != -1) continue;
                dist[ni][nj] = dist[i][j] + 1;
                q.emplace(ni, nj);
            }
        }
        return dist;
    }
};

// ===== Approach 2: two DP sweeps. Time O(m*n), Space O(1) beyond the output.
// Sweep 1 (top-left to bottom-right) relaxes against the up and left neighbours, sweep 2 (bottom-right
// to top-left) against the down and right ones. INF is m + n, one more than any real distance, so the
// +1 cannot overflow and an unrelaxed cell stays strictly larger than every reachable value.
class SolutionDP {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        const int INF = m + n;
        vector<vector<int>> d(m, vector<int>(n, INF));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] == 0) { d[i][j] = 0; continue; }
                if (i) d[i][j] = min(d[i][j], d[i - 1][j] + 1);
                if (j) d[i][j] = min(d[i][j], d[i][j - 1] + 1);
            }
        for (int i = m - 1; i >= 0; --i)
            for (int j = n - 1; j >= 0; --j) {
                if (i + 1 < m) d[i][j] = min(d[i][j], d[i + 1][j] + 1);
                if (j + 1 < n) d[i][j] = min(d[i][j], d[i][j + 1] + 1);
            }
        return d;
    }
};

// ===== Approach 3: the WRONG single sweep. Kept only as the counterexample.
// It can only ever look up and left, so any 1 whose nearest 0 lies down or right keeps the sentinel.
class SolutionOneSweepWRONG {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        const int INF = m + n;
        vector<vector<int>> d(m, vector<int>(n, INF));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] == 0) { d[i][j] = 0; continue; }
                if (i) d[i][j] = min(d[i][j], d[i - 1][j] + 1);
                if (j) d[i][j] = min(d[i][j], d[i][j - 1] + 1);
            }
        return d;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
using Grid = vector<vector<int>>;

void check(Grid mat, Grid want) {
    Grid a = mat, b = mat;
    assert(Solution().updateMatrix(a) == want);
    assert(SolutionDP().updateMatrix(b) == want);
}

// O((m*n)^2) reference: a fresh BFS per 1-cell, the approach the constraints rule out.
Grid slowRef(Grid mat) {
    int m = mat.size(), n = mat[0].size();
    Grid out(m, vector<int>(n, 0));
    const int di[4] = {1, -1, 0, 0}, dj[4] = {0, 0, 1, -1};
    for (int si = 0; si < m; ++si)
        for (int sj = 0; sj < n; ++sj) {
            if (mat[si][sj] == 0) continue;
            vector<vector<int>> seen(m, vector<int>(n, 0));
            queue<array<int, 3>> q;
            q.push({si, sj, 0});
            seen[si][sj] = 1;
            while (!q.empty()) {
                auto [i, j, d] = q.front();
                q.pop();
                if (mat[i][j] == 0) { out[si][sj] = d; break; }
                for (int k = 0; k < 4; ++k) {
                    int ni = i + di[k], nj = j + dj[k];
                    if (ni < 0 || ni >= m || nj < 0 || nj >= n || seen[ni][nj]) continue;
                    seen[ni][nj] = 1;
                    q.push({ni, nj, d + 1});
                }
            }
        }
    return out;
}
}  // namespace

int main() {
    check({{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}, {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}});  // sample 1
    check({{0, 0, 0}, {0, 1, 0}, {1, 1, 1}}, {{0, 0, 0}, {0, 1, 0}, {1, 2, 1}});  // sample 2

    // the separator for the single sweep: the only 0 is to the right of the 1, and both official
    // samples happen to put a 0 above or left of every 1, so they do not catch it.
    {
        Grid g{{1, 0}};
        check(g, {{1, 0}});
        Grid bad = SolutionOneSweepWRONG().updateMatrix(g);
        assert(bad[0][0] == 3);  // m + n sentinel, never relaxed
        Grid s1{{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}, s2{{0, 0, 0}, {0, 1, 0}, {1, 1, 1}};
        assert((SolutionOneSweepWRONG().updateMatrix(s1) == Grid{{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}));
        assert((SolutionOneSweepWRONG().updateMatrix(s2) == Grid{{0, 0, 0}, {0, 1, 0}, {1, 2, 1}}));
    }

    check({{0}}, {{0}});                    // the smallest grid
    check({{1, 1, 1, 0}}, {{3, 2, 1, 0}});  // single row, distances run right to left
    check({{1}, {1}, {0}}, {{2}, {1}, {0}});  // single column
    check({{0, 1, 1, 1, 1}}, {{0, 1, 2, 3, 4}});
    // a 0 in one corner only: the far corner is the full Manhattan span away
    check({{0, 1, 1}, {1, 1, 1}, {1, 1, 1}}, {{0, 1, 2}, {1, 2, 3}, {2, 3, 4}});
    // two sources pulling from opposite ends
    check({{0, 1, 1, 1, 0}}, {{0, 1, 2, 1, 0}});

    // randomised cross-check of both linear versions against the per-cell BFS reference
    {
        mt19937 rng(542);
        for (int t = 0; t < 300; ++t) {
            int m = 1 + (int)(rng() % 8), n = 1 + (int)(rng() % 8);
            Grid g(m, vector<int>(n, 1));
            int zeros = 0;
            for (int i = 0; i < m; ++i)
                for (int j = 0; j < n; ++j)
                    if (rng() % 4 == 0) { g[i][j] = 0; ++zeros; }
            if (!zeros) g[rng() % m][rng() % n] = 0;  // the statement guarantees at least one 0
            check(g, slowRef(g));
        }
    }

    // m * n at the stated limit, shaped as the two legal extremes. A per-cell BFS here is ~10^8
    // visits; both kept approaches are one pass.
    {
        Grid strip(1, vector<int>(10000, 1));
        strip[0][9999] = 0;
        Grid want(1, vector<int>(10000));
        for (int j = 0; j < 10000; ++j) want[0][j] = 9999 - j;
        check(strip, want);

        int m = 100, n = 100;
        Grid g(m, vector<int>(n, 1));
        g[0][0] = 0;  // one source, worst case for the frontier
        Grid w(m, vector<int>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) w[i][j] = i + j;
        check(g, w);
    }

    puts("01-matrix: ok");
}
#endif
