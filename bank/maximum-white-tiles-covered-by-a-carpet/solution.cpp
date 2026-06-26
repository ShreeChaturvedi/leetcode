// maximum-white-tiles-covered-by-a-carpet | LC 2271 | Medium | https://leetcode.com/problems/maximum-white-tiles-covered-by-a-carpet/
// Approaches: 1) sort + sliding window with a partial tail  <- primary  2) prefix sums + binary search  3) brute force over every start (tests only)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort by left edge, slide the carpet anchored at each tile's left. Time O(n log n), Space O(1) extra. PRIMARY.
// Two facts do all the work.
//   1. Only n placements matter. Slide any carpet left until its left edge hits a tile's left edge:
//      while the left edge sits strictly inside or to the right of a white run, moving left one unit
//      never loses a covered white tile before it gains one, so some optimal placement starts at some
//      tiles[i][0]. (Left edges are the anchors, not right edges; either family works, pick one.)
//   2. With the start fixed at tiles[i][0], the covered set is a contiguous run of tiles: everything
//      wholly inside [start, end], plus a partial slice of the one tile straddling `end`. That last
//      term is the whole trick, and it is what the two samples fail to test (see the WRONG class).
// The window pointer j only moves forward across the whole loop, so this is linear after the sort.
// li and carpetLen both reach 1e9, so start + carpetLen - 1 tops out just under 2e9, still inside
// int32; long long here is for clarity, not to dodge an overflow. The answer itself is bounded by
// carpetLen <= 1e9, so the int return type is safe.
class Solution {
public:
    int maximumWhiteTiles(vector<vector<int>>& tiles, int carpetLen) {
        sort(tiles.begin(), tiles.end());
        int n = (int)tiles.size();
        long long best = 0, covered = 0;                 // covered = white tiles in tiles[i..j-1]
        int j = 0;
        for (int i = 0; i < n; ++i) {
            long long end = (long long)tiles[i][0] + carpetLen - 1;
            while (j < n && tiles[j][1] <= end) { covered += tiles[j][1] - tiles[j][0] + 1; ++j; }
            long long partial = (j < n && tiles[j][0] <= end) ? end - tiles[j][0] + 1 : 0;
            best = max(best, covered + partial);
            if (j == i) ++j;                             // tile i alone is wider than the carpet:
                                                         // nothing was accumulated, so just skip it
            else covered -= tiles[i][1] - tiles[i][0] + 1;
        }
        return (int)best;
    }
};

// ===== Approach 2: prefix sums + binary search for the straddling tile. Time O(n log n), Space O(n).
// Same placements, looked up instead of slid. pre[i] = white tiles in tiles[0..i-1]; for a start at
// tiles[i][0], binary search the last tile whose left edge is <= end, then subtract whatever hangs
// past the carpet on that last tile. Easier to get right, marginally slower.
class SolutionBinarySearch {
public:
    int maximumWhiteTiles(vector<vector<int>>& tiles, int carpetLen) {
        sort(tiles.begin(), tiles.end());
        int n = (int)tiles.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + (tiles[i][1] - tiles[i][0] + 1);
        long long best = 0;
        for (int i = 0; i < n; ++i) {
            long long end = (long long)tiles[i][0] + carpetLen - 1;
            // last index k with tiles[k][0] <= end; k >= i always, since tiles[i][0] <= end
            int lo = i, hi = n - 1, k = i;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                if (tiles[mid][0] <= end) { k = mid; lo = mid + 1; } else hi = mid - 1;
            }
            long long total = pre[k + 1] - pre[i];
            long long overhang = max(0LL, (long long)tiles[k][1] - end);   // part of tile k past the carpet
            best = max(best, total - overhang);
        }
        return (int)best;
    }
};

// ===== WRONG on purpose: count only tiles the carpet covers end to end.
// It passes both official samples (asserted in main): in sample 1 the best placement (start 10) also
// happens to be the best whole-tile placement, and sample 2's carpet exactly covers [10,11].
// tiles = [[1,2],[4,10]], carpetLen = 5 breaks it: starting at 4 covers 4..8, five white tiles out of
// a run the carpet cannot finish, so whole-tile-only reports 2 instead of 5.
class SolutionWRONG {
public:
    int maximumWhiteTiles(vector<vector<int>>& tiles, int carpetLen) {
        sort(tiles.begin(), tiles.end());
        int n = (int)tiles.size();
        long long best = 0, covered = 0;
        int j = 0;
        for (int i = 0; i < n; ++i) {
            long long end = (long long)tiles[i][0] + carpetLen - 1;
            while (j < n && tiles[j][1] <= end) { covered += tiles[j][1] - tiles[j][0] + 1; ++j; }
            best = max(best, covered);
            if (j == i) ++j; else covered -= tiles[i][1] - tiles[i][0] + 1;
        }
        return (int)best;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference for small coordinates: try every start position and count covered white units directly.
static int bruteForce(vector<vector<int>> tiles, int carpetLen) {
    int lo = INT_MAX, hi = INT_MIN;
    for (auto& t : tiles) { lo = min(lo, t[0]); hi = max(hi, t[1]); }
    int best = 0;
    for (int s = lo - carpetLen; s <= hi + 1; ++s) {
        int e = s + carpetLen - 1, c = 0;
        for (auto& t : tiles) c += max(0, min(e, t[1]) - max(s, t[0]) + 1);
        best = max(best, c);
    }
    return best;
}

static void checkAll(vector<vector<int>> tiles, int carpetLen, int want) {
    vector<vector<int>> a = tiles, b = tiles;
    assert(Solution().maximumWhiteTiles(a, carpetLen) == want);
    assert(SolutionBinarySearch().maximumWhiteTiles(b, carpetLen) == want);
}

int main() {
    checkAll({{1, 5}, {10, 11}, {12, 18}, {20, 25}, {30, 32}}, 10, 9);  // sample 1
    checkAll({{10, 11}, {1, 1}}, 2, 2);                                 // sample 2, input not sorted
    checkAll({{1, 2}, {4, 10}}, 5, 5);                                  // separates SolutionWRONG (it says 2)
    checkAll({{1, 1}}, 1, 1);                                           // single unit tile, exact fit
    checkAll({{1, 1000000000}}, 1000000000, 1000000000);                // one tile spanning the range
    checkAll({{1, 5}}, 100, 5);                                         // carpet longer than everything
    checkAll({{1, 100}}, 3, 3);                                         // carpet strictly inside one tile
    // Coordinates at the ceiling: a carpet starting at 1 spans 1..1e9 inclusive, so it reaches the
    // far tile as well; start + carpetLen - 1 is the last covered position, not the first uncovered.
    checkAll({{1, 2}, {1000000000, 1000000000}}, 1000000000, 3);
    checkAll({{1, 2}, {1000000000, 1000000000}}, 999999999, 2);         // one shorter, the far tile drops out

    { vector<vector<int>> t{{1, 5}, {10, 11}, {12, 18}, {20, 25}, {30, 32}}; assert(SolutionWRONG().maximumWhiteTiles(t, 10) == 9); }
    { vector<vector<int>> t{{10, 11}, {1, 1}};                               assert(SolutionWRONG().maximumWhiteTiles(t, 2) == 2); }
    { vector<vector<int>> t{{1, 2}, {4, 10}};                                assert(SolutionWRONG().maximumWhiteTiles(t, 5) == 2); }  // != 5

    // Randomised cross-check against the brute force over small coordinates.
    {
        mt19937 rng(2271);
        for (int iter = 0; iter < 400; ++iter) {
            int n = 1 + (int)(rng() % 6);
            vector<vector<int>> tiles;
            int pos = 1 + (int)(rng() % 3);
            for (int i = 0; i < n; ++i) {
                int len = 1 + (int)(rng() % 5);
                tiles.push_back({pos, pos + len - 1});
                pos += len + (int)(rng() % 4);            // gap of 0 means adjacent, never overlapping
            }
            int L = 1 + (int)(rng() % 20);
            int want = bruteForce(tiles, L);
            shuffle(tiles.begin(), tiles.end(), rng);     // the input order is not guaranteed sorted
            checkAll(tiles, L, want);
        }
    }

    // n at the stated limit: 5e4 unit tiles spaced 2 apart, carpet 1e9 long covers all of them.
    {
        vector<vector<int>> big;
        big.reserve(50000);
        for (int i = 0; i < 50000; ++i) big.push_back({1 + 2 * i, 1 + 2 * i});
        checkAll(big, 1000000000, 50000);
    }
    puts("maximum-white-tiles-covered-by-a-carpet: ok");
}
#endif
