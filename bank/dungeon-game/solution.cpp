// dungeon-game | LC 174 | Hard | https://leetcode.com/problems/dungeon-game/
// Approaches: 1) backward DP from the princess, rolling row  <- primary
//             2) binary search the starting health + forward "max health" feasibility DP
//             3) forward DP over "min health needed so far", which is WRONG and is the lesson
//
// The whole problem is that the forward direction has no valid subproblem. Two things describe a
// prefix path: the initial health it demands, and the health left when it arrives. Neither
// dominates: a prefix that needs 1 less health can also arrive with 3 less surplus, and which one
// wins depends entirely on the suffix you have not looked at yet. So there is no single number to
// memoize per cell going forward.
//
// Backward it collapses to one number. need[i][j] = the health you must have ON ENTERING (i,j) to
// survive to the end. The suffix is fully determined by where you stand, so:
//     need[i][j] = max(1, min(need[i+1][j], need[i][j+1]) - dungeon[i][j])
// The max(1, .) is the "drops to 0 and he dies" rule: you may never bank surplus below 1, which is
// also why you cannot just track path sums.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: backward DP, one rolling row. Time O(m*n), Space O(n). PRIMARY.
class Solution {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        const int INF = INT_MAX / 2;
        int m = dungeon.size(), n = dungeon[0].size();
        // need[j] holds row i+1 while we overwrite it with row i. The virtual row below the grid is
        // INF everywhere except under the princess, where "arriving with 1 hp" is enough.
        vector<int> need(n + 1, INF);
        need[n - 1] = 1;
        for (int i = m - 1; i >= 0; --i)
            for (int j = n - 1; j >= 0; --j)
                need[j] = max(1, min(need[j], need[j + 1]) - dungeon[i][j]);
        return need[0];
    }
};

// ===== Approach 2: binary search on the answer. Time O(m*n*log(maxHP)), Space O(n).
// Fixing the starting health DOES give a valid forward subproblem: with hp0 pinned, "the largest
// health reachable at (i,j) without ever hitting 0" is a single comparable number, and it is
// monotone in hp0. Slower, but it is the honest way to rescue a forward pass.
class SolutionBinarySearch {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int lo = 1, hi = 1;
        for (const auto& row : dungeon)
            for (int v : row)
                if (v < 0) hi -= v;   // surviving every negative room outright always works
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (feasible(dungeon, mid)) hi = mid; else lo = mid + 1;
        }
        return lo;
    }

private:
    bool feasible(const vector<vector<int>>& d, int hp0) {
        int m = d.size(), n = d[0].size();
        const int DEAD = -1;
        vector<int> best(n, DEAD);          // max health on arriving at (i,j), DEAD = unreachable
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                int from = (i == 0 && j == 0) ? hp0 : DEAD;
                if (i > 0) from = max(from, best[j]);
                if (j > 0) from = max(from, best[j - 1]);
                if (from == DEAD) { best[j] = DEAD; continue; }
                long long h = (long long)from + d[i][j];
                best[j] = h > 0 ? (int)h : DEAD;
            }
        return best[n - 1] != DEAD;
    }
};

// ===== Approach 3: forward DP over "min initial health needed to reach here". WRONG ON PURPOSE.
// Keeps (need, health-on-arrival) per cell and picks the predecessor with the smaller need, using
// the larger surviving health as a tie-break. It reproduces both official samples, so the samples
// do not expose it; see the separating grid in main().
class SolutionForwardWRONG {
public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        int m = dungeon.size(), n = dungeon[0].size();
        const long long INF = LLONG_MAX / 4;
        // state = {initial health this prefix demands, health left on arrival}
        vector<vector<pair<long long, long long>>> f(m, vector<pair<long long, long long>>(n, {INF, -INF}));
        auto enter = [](pair<long long, long long> p, int room) {
            long long need = p.first, hp = p.second + room;
            if (hp < 1) { need += 1 - hp; hp = 1; }   // top the starting health up just enough
            return make_pair(need, hp);
        };
        f[0][0] = enter({1, 1}, dungeon[0][0]);
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (i == 0 && j == 0) continue;
                pair<long long, long long> best{INF, -INF};
                auto relax = [&](pair<long long, long long> p) {
                    if (p.first == INF) return;
                    auto q = enter(p, dungeon[i][j]);
                    if (q.first < best.first || (q.first == best.first && q.second > best.second)) best = q;
                };
                if (i) relax(f[i - 1][j]);
                if (j) relax(f[i][j - 1]);
                f[i][j] = best;
            }
        return (int)f[m - 1][n - 1].first;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: enumerate every monotone path. Only usable for tiny grids.
static int bruteAllPaths(const vector<vector<int>>& d) {
    int m = d.size(), n = d[0].size(), steps = m + n - 2;
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << steps); ++mask) {
        if (__builtin_popcount(mask) != m - 1) continue;
        int i = 0, j = 0;
        long long sum = d[0][0], worst = min(0LL, (long long)d[0][0]);
        for (int s = 0; s < steps; ++s) {
            if (mask >> s & 1) ++i; else ++j;
            sum += d[i][j];
            worst = min(worst, sum);
        }
        best = min(best, max(1LL, 1 - worst));
    }
    return (int)best;
}

int main() {
    // Sample 1.
    { vector<vector<int>> g{{-2,-3,3},{-5,-10,1},{10,30,-5}};
      assert(Solution().calculateMinimumHP(g) == 7);
      assert(SolutionBinarySearch().calculateMinimumHP(g) == 7);
      assert(SolutionForwardWRONG().calculateMinimumHP(g) == 7); }   // sample does not expose it

    // Sample 2: the 1x1 grid. Health may never be 0, so the floor is 1, not 0.
    { vector<vector<int>> g{{0}};
      assert(Solution().calculateMinimumHP(g) == 1);
      assert(SolutionBinarySearch().calculateMinimumHP(g) == 1);
      assert(SolutionForwardWRONG().calculateMinimumHP(g) == 1); }   // nor does this one

    // The separating grid. Correct answer 5, the forward DP says 6. Found by exhaustive search
    // over 3x3 grids with entries in [-2,2]; no 2x3 or 3x2 grid separates them at all.
    { vector<vector<int>> g{{-2,-2,2},{-1,0,0},{-2,-2,-2}};
      assert(bruteAllPaths(g) == 5);
      assert(Solution().calculateMinimumHP(g) == 5);
      assert(SolutionBinarySearch().calculateMinimumHP(g) == 5);
      assert(SolutionForwardWRONG().calculateMinimumHP(g) == 6); }

    // A cell can be a power-up big enough that a later hit costs nothing, so the answer is 1.
    { vector<vector<int>> g{{100,-1,-1},{-1,-1,-1},{-1,-1,-1}};
      assert(Solution().calculateMinimumHP(g) == 1);
      assert(bruteAllPaths(g) == 1); }

    // Single row and single column: no choice at all, pure prefix-minimum.
    { vector<vector<int>> row{{-3,7,-10,2}};
      assert(Solution().calculateMinimumHP(row) == 7);          // worst prefix is -6
      assert(SolutionBinarySearch().calculateMinimumHP(row) == 7);
      vector<vector<int>> col{{-3},{7},{-10},{2}};
      assert(Solution().calculateMinimumHP(col) == 7); }

    // Randomised cross-check of both correct solutions against the path enumeration.
    { mt19937 rng(20260727);
      for (int t = 0; t < 3000; ++t) {
          int m = 1 + (int)(rng() % 4), n = 1 + (int)(rng() % 4);
          vector<vector<int>> g(m, vector<int>(n));
          for (auto& r : g) for (int& x : r) x = (int)(rng() % 21) - 10;
          int want = bruteAllPaths(g);
          assert(Solution().calculateMinimumHP(g) == want);
          assert(SolutionBinarySearch().calculateMinimumHP(g) == want);
      } }

    // Boundary sizing: 200x200 of -1000, the stated worst case. 399 rooms on a path, so the
    // answer is 399*1000 + 1 = 399001, comfortably inside int but well past a short.
    { vector<vector<int>> g(200, vector<int>(200, -1000));
      assert(Solution().calculateMinimumHP(g) == 399 * 1000 + 1);
      assert(SolutionBinarySearch().calculateMinimumHP(g) == 399 * 1000 + 1); }

    // Same size, all power-ups: answer is 1 and the search must not run away.
    { vector<vector<int>> g(200, vector<int>(200, 1000));
      assert(Solution().calculateMinimumHP(g) == 1);
      assert(SolutionBinarySearch().calculateMinimumHP(g) == 1); }

    puts("dungeon-game: ok");
}
#endif
