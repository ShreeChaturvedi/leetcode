// length-of-longest-v-shaped-diagonal-segment | LC 3459 | Hard | https://leetcode.com/problems/length-of-longest-v-shaped-diagonal-segment/
// Approaches: 1) memoised DFS on (row, col, direction, turn still available)  <- primary
//             2) the same recurrence bottom-up as eight directed sweeps
//             3) the same DFS allowing either 90-degree turn: WRONG, and no sample catches it
//
// The value sequence is 1, then 2, 0, 2, 0, ... forever, so the expected next value is a function
// of the current cell alone: after a 1 or a 0 comes 2, after a 2 comes 0. That is why the state
// does not need to carry a position within the sequence.
//
// State: (i, j, d, canTurn) = the longest segment that starts at (i, j) counting that cell, heads
// in diagonal direction d, and may still spend its one turn. Transitions are "keep going" and, if
// canTurn, "turn here and continue with the turn spent". The turn cell is counted once, not twice.
// No state can repeat: d is fixed until the turn, and the turn flips canTurn one way only, so the
// graph is acyclic and memoisation is sound. 500*500*4*2 = 2e6 states, O(1) each.
//
// The turn must be CLOCKWISE. With directions listed as (+1,+1), (+1,-1), (-1,-1), (-1,+1) -- and
// remembering rows grow downward, so this really is clockwise on screen -- the turn is just
// d -> (d+1)%4. Allowing the other rotation as well is the natural mistake and all four official
// examples still come out right; grid {{1,1},{2,0},{2,0}} separates them (2 vs 3).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: memoised DFS. Time O(n*m) states, Space O(n*m). PRIMARY.
class Solution {
public:
    int lenOfVDiagonal(vector<vector<int>>& grid) {
        g = &grid;
        n = grid.size();
        m = grid[0].size();
        memo.assign(n * m * 8, -1);
        int best = 0;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                if (grid[i][j] == 1)
                    for (int d = 0; d < 4; ++d) best = max(best, dfs(i, j, d, true));
        return best;
    }

private:
    // clockwise order: down-right, down-left, up-left, up-right
    static constexpr int DR[4] = {1, 1, -1, -1};
    static constexpr int DC[4] = {1, -1, -1, 1};

    vector<vector<int>>* g = nullptr;
    int n = 0, m = 0;
    vector<int> memo;

    static int nextValue(int v) { return v == 2 ? 0 : 2; }   // 1 -> 2, 0 -> 2, 2 -> 0

    int dfs(int i, int j, int d, bool canTurn) {
        int key = ((i * m + j) * 4 + d) * 2 + canTurn;
        if (memo[key] >= 0) return memo[key];
        int want = nextValue((*g)[i][j]);
        int best = 1;                                   // this cell alone
        int si = i + DR[d], sj = j + DC[d];
        if (ok(si, sj, want)) best = max(best, 1 + dfs(si, sj, d, canTurn));
        if (canTurn) {
            int t = (d + 1) % 4;                        // the single clockwise rotation
            int ti = i + DR[t], tj = j + DC[t];
            if (ok(ti, tj, want)) best = max(best, 1 + dfs(ti, tj, t, false));
        }
        return memo[key] = best;
    }

    bool ok(int i, int j, int want) const {
        return i >= 0 && i < n && j >= 0 && j < m && (*g)[i][j] == want;
    }
};

// ===== Approach 2: the same recurrence bottom-up. Time O(n*m), Space O(n*m).
// Every transition moves one step along d, so a sweep that visits (i,j) after (i+DR, j+DC) settles
// a whole layer with no recursion: for DR = +1 walk rows upward, for DC = +1 walk columns leftward.
// All four "turn already spent" layers must be finished before the "turn available" ones, since a
// turn drops into the spent layer of a different direction.
class SolutionIterative {
public:
    int lenOfVDiagonal(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        static constexpr int DR[4] = {1, 1, -1, -1};
        static constexpr int DC[4] = {1, -1, -1, 1};
        auto nextValue = [](int v) { return v == 2 ? 0 : 2; };
        auto at = [&](vector<int>& v, int d, int i, int j) -> int& { return v[(d * n + i) * m + j]; };

        vector<int> spent(4 * n * m, 0), open(4 * n * m, 0);
        for (int pass = 0; pass < 2; ++pass) {
            vector<int>& cur = pass == 0 ? spent : open;
            for (int d = 0; d < 4; ++d) {
                int i0 = DR[d] > 0 ? n - 1 : 0, iStep = DR[d] > 0 ? -1 : 1;
                int j0 = DC[d] > 0 ? m - 1 : 0, jStep = DC[d] > 0 ? -1 : 1;
                for (int c = 0; c < n; ++c) {
                    int i = i0 + c * iStep;
                    for (int r = 0; r < m; ++r) {
                        int j = j0 + r * jStep;
                        int want = nextValue(grid[i][j]);
                        int best = 1;
                        int si = i + DR[d], sj = j + DC[d];
                        if (si >= 0 && si < n && sj >= 0 && sj < m && grid[si][sj] == want)
                            best = max(best, 1 + at(cur, d, si, sj));
                        if (pass == 1) {
                            int t = (d + 1) % 4;
                            int ti = i + DR[t], tj = j + DC[t];
                            if (ti >= 0 && ti < n && tj >= 0 && tj < m && grid[ti][tj] == want)
                                best = max(best, 1 + at(spent, t, ti, tj));
                        }
                        at(cur, d, i, j) = best;
                    }
                }
            }
        }

        int best = 0;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                if (grid[i][j] == 1)
                    for (int d = 0; d < 4; ++d) best = max(best, at(open, d, i, j));
        return best;
    }
};

// ===== Approach 3: turns allowed in both rotations. WRONG ON PURPOSE.
// Identical to approach 1 except the turn tries (d+1)%4 and (d+3)%4. It agrees with all four
// official examples; see the separating grid in main().
class SolutionAnyTurnWRONG {
public:
    int lenOfVDiagonal(vector<vector<int>>& grid) {
        g = &grid;
        n = grid.size();
        m = grid[0].size();
        memo.assign(n * m * 8, -1);
        int best = 0;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                if (grid[i][j] == 1)
                    for (int d = 0; d < 4; ++d) best = max(best, dfs(i, j, d, true));
        return best;
    }

private:
    static constexpr int DR[4] = {1, 1, -1, -1};
    static constexpr int DC[4] = {1, -1, -1, 1};
    vector<vector<int>>* g = nullptr;
    int n = 0, m = 0;
    vector<int> memo;

    int dfs(int i, int j, int d, bool canTurn) {
        int key = ((i * m + j) * 4 + d) * 2 + canTurn;
        if (memo[key] >= 0) return memo[key];
        int want = (*g)[i][j] == 2 ? 0 : 2;
        int best = 1;
        auto ok = [&](int a, int b) { return a >= 0 && a < n && b >= 0 && b < m && (*g)[a][b] == want; };
        int si = i + DR[d], sj = j + DC[d];
        if (ok(si, sj)) best = max(best, 1 + dfs(si, sj, d, canTurn));
        if (canTurn)
            for (int t : {(d + 1) % 4, (d + 3) % 4}) {   // <-- counter-clockwise is not allowed
                int ti = i + DR[t], tj = j + DC[t];
                if (ok(ti, tj)) best = max(best, 1 + dfs(ti, tj, t, false));
            }
        return memo[key] = best;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference with no DP at all: for every 1 and every direction, walk the straight run, then try
// turning at each cell of that run and walk the second arm greedily. After the turn there are no
// choices left, so walking as far as possible is optimal. O(cells * arm^2), tiny grids only.
static int bruteWalk(const vector<vector<int>>& g) {
    static constexpr int DR[4] = {1, 1, -1, -1};
    static constexpr int DC[4] = {1, -1, -1, 1};
    int n = g.size(), m = g[0].size(), best = 0;
    auto nextValue = [](int v) { return v == 2 ? 0 : 2; };
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) {
            if (g[i][j] != 1) continue;
            for (int d = 0; d < 4; ++d) {
                vector<pair<int, int>> arm{{i, j}};
                int ci = i, cj = j;
                while (true) {
                    int ni = ci + DR[d], nj = cj + DC[d];
                    if (ni < 0 || ni >= n || nj < 0 || nj >= m) break;
                    if (g[ni][nj] != nextValue(g[ci][cj])) break;
                    arm.push_back({ni, nj});
                    ci = ni; cj = nj;
                }
                best = max(best, (int)arm.size());
                for (int p = 1; p <= (int)arm.size(); ++p) {
                    auto [ti, tj] = arm[p - 1];
                    int t = (d + 1) % 4, len = p, ai = ti, aj = tj;
                    while (true) {
                        int ni = ai + DR[t], nj = aj + DC[t];
                        if (ni < 0 || ni >= n || nj < 0 || nj >= m) break;
                        if (g[ni][nj] != nextValue(g[ai][aj])) break;
                        ++len; ai = ni; aj = nj;
                    }
                    best = max(best, len);
                }
            }
        }
    return best;
}

static int both(vector<vector<int>> grid) {
    int a = Solution().lenOfVDiagonal(grid);
    int b = SolutionIterative().lenOfVDiagonal(grid);
    assert(a == b);
    return a;
}

int main() {
    // The four official examples. The wrong-turn variant matches every one of them.
    { vector<vector<int>> g{{2,2,1,2,2},{2,0,2,2,0},{2,0,1,1,0},{1,0,2,2,2},{2,0,0,2,2}};
      assert(both(g) == 5);
      assert(bruteWalk(g) == 5);
      assert(SolutionAnyTurnWRONG().lenOfVDiagonal(g) == 5); }
    { vector<vector<int>> g{{2,2,2,2,2},{2,0,2,2,0},{2,0,1,1,0},{1,0,2,2,2},{2,0,0,2,2}};
      assert(both(g) == 4);
      assert(SolutionAnyTurnWRONG().lenOfVDiagonal(g) == 4); }
    { vector<vector<int>> g{{1,2,2,2,2},{2,2,2,2,0},{2,0,0,0,0},{0,0,2,2,2},{2,0,0,2,0}};
      assert(both(g) == 5);
      assert(SolutionAnyTurnWRONG().lenOfVDiagonal(g) == 5); }
    { vector<vector<int>> g{{1}};
      assert(both(g) == 1);
      assert(SolutionAnyTurnWRONG().lenOfVDiagonal(g) == 1); }

    // The separator, smallest found by exhaustive random search over grids up to 4x4. Starting at
    // (0,1) and running down-left to (1,0) gives 2; the only legal continuation from there is a
    // counter-clockwise turn to (2,1), which is not a legal move.
    { vector<vector<int>> g{{1,1},{2,0},{2,0}};
      assert(bruteWalk(g) == 2);
      assert(both(g) == 2);
      assert(SolutionAnyTurnWRONG().lenOfVDiagonal(g) == 3); }

    // No 1 anywhere: the segment must start with 1, so the answer is 0, not 1.
    { vector<vector<int>> g{{2,0,2},{0,2,0},{2,0,2}};
      assert(both(g) == 0); }
    { vector<vector<int>> g{{0,0},{0,0}};
      assert(both(g) == 0); }

    // A single row or column: no diagonal step is ever in bounds, so any 1 stands alone.
    { vector<vector<int>> g{{2,0,1,2,0}};
      assert(both(g) == 1); }
    { vector<vector<int>> g{{2},{1},{0}};
      assert(both(g) == 1); }

    // 1 -> 2 is fine, then the segment needs a 0 and the board runs out: length 2.
    { vector<vector<int>> g{{1,0},{0,2}};
      assert(bruteWalk(g) == 2);
      assert(both(g) == 2); }

    // Same start, but now the clockwise turn at the 2 finds its 0 and the answer is 3. Worth
    // pinning down: the turn is what rescues this one, not the straight continuation.
    { vector<vector<int>> g{{1,0,0},{0,2,0},{0,0,2}};
      assert(bruteWalk(g) == 3);
      assert(both(g) == 3); }        // (0,0) -> (1,1), turn down-left to (2,0)

    // Randomised cross-check of both correct implementations against the walking reference.
    { mt19937 rng(20260727);
      for (int trial = 0; trial < 20000; ++trial) {
          int n = 1 + (int)(rng() % 5), m = 1 + (int)(rng() % 5);
          vector<vector<int>> g(n, vector<int>(m));
          for (auto& row : g) for (int& x : row) x = (int)(rng() % 3);
          int want = bruteWalk(g);
          assert(Solution().lenOfVDiagonal(g) == want);
          assert(SolutionIterative().lenOfVDiagonal(g) == want);
      } }

    // n and m at the stated limit with a segment that spans the whole grid: row 0 holds the start,
    // odd rows are 2 and even rows are 0, so a down-right walk sees 1,2,0,2,0,... to the last row.
    // Both diagonal directions that a clockwise turn can use also increase the row, so no path can
    // exceed 500 cells and the answer is exactly 500.
    { const int N = 500;
      vector<vector<int>> g(N, vector<int>(N));
      for (int i = 0; i < N; ++i)
          for (int j = 0; j < N; ++j) g[i][j] = (i % 2) ? 2 : 0;
      g[0][0] = 1;
      assert(both(g) == N); }

    // Same size, dense with starting cells, as a timing check: a third of 250000 cells are 1s.
    { const int N = 500;
      mt19937 rng(99);
      vector<vector<int>> g(N, vector<int>(N));
      for (auto& row : g) for (int& x : row) x = (int)(rng() % 3);
      int a = Solution().lenOfVDiagonal(g);
      int b = SolutionIterative().lenOfVDiagonal(g);
      assert(a == b);
      assert(a >= 1); }

    puts("length-of-longest-v-shaped-diagonal-segment: ok");
}
#endif
