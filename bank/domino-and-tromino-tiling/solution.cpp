// domino-and-tromino-tiling | LC 790 | Medium | https://leetcode.com/problems/domino-and-tromino-tiling/
// Approaches: 1) closed recurrence f(n) = 2*f(n-1) + f(n-3), O(n) time O(1) space  <- primary
//             2) two-state DP over full and half-filled columns, O(n) time O(1) space
//
// The tromino is the whole difficulty. With dominoes alone the answer is Fibonacci, because a
// tiling either ends in one vertical piece or two stacked horizontals. Trominoes let a tiling
// end in a ragged column, so the frontier is not always flat and one state per column is not
// enough. Approach 2 tracks the ragged frontier explicitly; approach 1 is what that collapses
// to once you eliminate the second state.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: f(n) = 2*f(n-1) + f(n-3). Time O(n), Space O(1). PRIMARY.
// Derivation from approach 2: eliminating the half-filled state gives f(n) - f(n-1) =
// f(n-1) + f(n-2) + 2*p(n-1) - (f(n-2) + f(n-3) + 2*p(n-2)) and p(n-1) - p(n-2) = f(n-3),
// which telescopes to f(n) = 2*f(n-1) + f(n-3). Seeds f(0)=1 (empty board, one tiling),
// f(1)=1, f(2)=2. n >= 1 by the constraints, so f(0) is only ever a seed.
// Everything is kept mod 1e9+7; the multiply fits in int64 before reduction.
class Solution {
public:
    int numTilings(int n) {
        const long long MOD = 1'000'000'007LL;
        if (n <= 2) return n;                               // n=1 -> 1, n=2 -> 2
        long long a = 1, b = 1, c = 2;                      // f(n-3), f(n-2), f(n-1)
        for (int i = 3; i <= n; ++i) {
            long long cur = (2 * c + a) % MOD;
            a = b; b = c; c = cur;
        }
        return (int)c;
    }
};

// ===== Approach 2: two states, flat frontier and ragged frontier. Time O(n), Space O(1).
// f[k] = ways to tile columns 1..k exactly. p[k] = ways to tile columns 1..k plus exactly one
// cell of column k+1, counting only the variant where the top cell juts out; the bottom
// variant is its mirror, hence the factor 2 below.
//   f[k] = f[k-1]            place one vertical domino
//        + f[k-2]            place two stacked horizontal dominoes
//        + 2*p[k-1]          close a ragged frontier with a tromino, either mirror
//   p[k] = p[k-1]            extend the jutting cell with a horizontal domino
//        + f[k-2]            start a new ragged frontier with a tromino on a flat one
// Seeds f[1]=1, f[2]=2, p[2]=1 (the single tromino covering column 1 and one cell of column 2).
class SolutionTwoState {
public:
    int numTilings(int n) {
        const long long MOD = 1'000'000'007LL;
        if (n <= 2) return n;
        long long fPrev2 = 1, fPrev1 = 2, pPrev1 = 1;       // f[1], f[2], p[2]
        for (int k = 3; k <= n; ++k) {
            long long f = (fPrev1 + fPrev2 + 2 * pPrev1) % MOD;
            long long p = (pPrev1 + fPrev2) % MOD;
            fPrev2 = fPrev1; fPrev1 = f; pPrev1 = p;
        }
        return (int)fPrev1;
    }
};

#ifndef LEETCODE_SUBMIT
// Exhaustive tiling count for tiny n: repeatedly cover the first empty cell (column-major)
// with each of the six placements that can contain it, so every tiling is built exactly once.
static long long bruteCount(int n) {
    vector<array<char,2>> g(n, {0, 0});
    // Offsets are {dcol, drow} relative to the anchor cell. Two dominoes, four trominoes.
    const vector<vector<pair<int,int>>> shapes = {
        {{0,0},{0,1}},                  // vertical domino
        {{0,0},{1,0}},                  // horizontal domino
        {{0,0},{1,0},{0,1}},            // tromino, corner at top-left
        {{0,0},{1,0},{1,1}},            // tromino, corner at top-left, foot right-down
        {{0,0},{0,1},{1,1}},            // tromino, foot bottom-right
        {{0,0},{1,-1},{1,0}},           // the one anchored on the bottom row, top cell to its right
    };
    function<long long()> go = [&]() -> long long {
        int ac = -1, ar = -1;
        for (int c = 0; c < n && ac < 0; ++c)
            for (int r = 0; r < 2; ++r)
                if (!g[c][r]) { ac = c; ar = r; break; }
        if (ac < 0) return 1;
        long long total = 0;
        for (const auto& s : shapes) {
            bool ok = true;
            for (auto [dc, dr] : s) {
                int c = ac + dc, r = ar + dr;
                if (c < 0 || c >= n || r < 0 || r >= 2 || g[c][r]) { ok = false; break; }
            }
            if (!ok) continue;
            for (auto [dc, dr] : s) g[ac + dc][ar + dr] = 1;
            total += go();
            for (auto [dc, dr] : s) g[ac + dc][ar + dr] = 0;
        }
        return total;
    };
    return go();
}

int main() {
    // Samples from the statement.
    assert(Solution().numTilings(3) == 5);
    assert(Solution().numTilings(1) == 1);
    assert(SolutionTwoState().numTilings(3) == 5);
    assert(SolutionTwoState().numTilings(1) == 1);

    // n = 1 and n = 2 are the seeds and skip the loop entirely; n = 3 is the first real step.
    assert(Solution().numTilings(2) == 2 && SolutionTwoState().numTilings(2) == 2);

    // The recurrence checked against exhaustive enumeration, which is what justifies it.
    // Known prefix: 1, 2, 5, 11, 24, 53, 117, 258, 569, 1255.
    { const long long want[] = {0, 1, 2, 5, 11, 24, 53, 117, 258, 569, 1255};
      for (int n = 1; n <= 10; ++n) {
          assert(bruteCount(n) == want[n]);
          assert(Solution().numTilings(n) == (int)want[n]);
          assert(SolutionTwoState().numTilings(n) == (int)want[n]);
      } }
    for (int n = 11; n <= 13; ++n) assert(bruteCount(n) == Solution().numTilings(n));

    // The two approaches must agree everywhere up to the stated limit, including past the
    // point where the modulus starts to bite: the true f(28) = 1914332891 already exceeds
    // 1e9+7, and f(29) = 4222194104 exceeds 2^31, so an unreduced int version breaks by n=29.
    for (int n = 1; n <= 1000; ++n) assert(Solution().numTilings(n) == SolutionTwoState().numTilings(n));

    // Upper bound n = 1000: must return a reduced, non-negative value, not an overflowed one.
    { int a = Solution().numTilings(1000);
      assert(a >= 0 && a < 1'000'000'007);
      assert(a == SolutionTwoState().numTilings(1000)); }

    puts("domino-and-tromino-tiling: ok");
}
#endif
