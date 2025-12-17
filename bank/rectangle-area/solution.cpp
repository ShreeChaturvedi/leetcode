// rectangle-area | LC 223 | Medium | https://leetcode.com/problems/rectangle-area/
// Approaches: 1) inclusion-exclusion with a clamped 1-D interval intersection per axis  <- primary
//             2) count unit cells over the covered grid, O(area). Oracle only.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: area(A) + area(B) - area(A n B). Time O(1), Space O(1). PRIMARY.
// The intersection of two axis-aligned rectangles is the product of the two 1-D interval intersections:
//   overlap on x = min(ax2,bx2) - max(ax1,bx1), overlap on y likewise.
// Both MUST be clamped to 0 before multiplying. That is the whole bug surface here. Two disjoint
// rectangles give two negative lengths whose product is positive, so skipping the clamp silently
// subtracts a phantom area: (0,0,1,1) and (5,5,6,6) would report 1 + 1 - 16 = -14 instead of 2.
// Arithmetic: coordinates are +/-10^4, so a side is <= 2*10^4, one area is <= 4*10^8, and the sum of
// two areas is <= 8*10^8. That fits in int32, but with under 3x headroom and nothing to gain from
// cutting it close. Everything below is long long and the cast happens once, at the return.
class Solution {
public:
    int computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
        long long areaA = (long long)(ax2 - ax1) * (ay2 - ay1);
        long long areaB = (long long)(bx2 - bx1) * (by2 - by1);
        long long ow = max(0LL, (long long)min(ax2, bx2) - max(ax1, bx1));
        long long oh = max(0LL, (long long)min(ay2, by2) - max(ay1, by1));
        return (int)(areaA + areaB - ow * oh);
    }
};

// ===== Approach 2: mark every unit cell covered by either rectangle. Time O(W*H), Space O(W*H).
// Oracle only, usable when the coordinates are small. It is the definition of "total area covered"
// with no geometry reasoning at all, which is exactly what makes it a trustworthy cross-check.
class SolutionBrute {
public:
    int computeArea(int ax1, int ay1, int ax2, int ay2, int bx1, int by1, int bx2, int by2) {
        int lox = min(ax1, bx1), hix = max(ax2, bx2);
        int loy = min(ay1, by1), hiy = max(ay2, by2);
        int covered = 0;
        for (int x = lox; x < hix; ++x)
            for (int y = loy; y < hiy; ++y) {
                bool inA = x >= ax1 && x < ax2 && y >= ay1 && y < ay2;
                bool inB = x >= bx1 && x < bx2 && y >= by1 && y < by2;
                covered += (inA || inB);
            }
        return covered;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto f = [](int a1, int b1, int a2, int b2, int c1, int d1, int c2, int d2) {
        return Solution().computeArea(a1, b1, a2, b2, c1, d1, c2, d2);
    };
    assert(f(-3, 0, 3, 4, 0, -1, 9, 2) == 45);       // sample 1: partial overlap, 24 + 27 - 6
    assert(f(-2, -2, 2, 2, -2, -2, 2, 2) == 16);     // sample 2: identical rectangles, count the area once
    assert(f(0, 0, 1, 1, 5, 5, 6, 6) == 2);          // fully disjoint: the negative-times-negative trap
    assert(f(0, 0, 1, 1, 5, 0, 6, 1) == 2);          // disjoint on x only, y intervals identical
    assert(f(0, 0, 1, 1, 0, 5, 1, 6) == 2);          // disjoint on y only
    assert(f(0, 0, 2, 2, 2, 0, 4, 2) == 8);          // edge-to-edge: overlap width is exactly 0
    assert(f(0, 0, 2, 2, 2, 2, 4, 4) == 8);          // corner-to-corner: both overlaps are 0
    assert(f(-2, -2, 2, 2, -1, -1, 1, 1) == 16);     // B strictly inside A: 16 + 4 - 4
    assert(f(-1, -1, 1, 1, -2, -2, 2, 2) == 16);     // same, arguments swapped
    assert(f(0, 0, 0, 5, -1, -1, 1, 1) == 4);        // degenerate A (ax1 == ax2 is allowed), zero area
    assert(f(0, 0, 0, 0, 0, 0, 0, 0) == 0);          // both degenerate to a point

    {   // coordinate bounds: the largest legal rectangle is the whole 2*10^4 square, area 4*10^8
        const int L = -10000, H = 10000;
        assert(f(L, L, H, H, L, L, H, H) == 400000000);
        assert(f(L, L, H, H, 0, 0, H, H) == 400000000);      // B swallowed by A
        assert(f(L, L, 0, 0, 0, 0, H, H) == 200000000);      // two quadrants meeting at the origin
        assert(f(L, L, 0, H, 0, L, H, H) == 400000000);      // left half plus right half, no overlap
    }
    {   // exhaustive-ish cross-check against the cell-counting oracle on small coordinates
        mt19937 rng(223);
        auto coord = [&](int lo, int hi) {
            int p = lo + (int)(rng() % (hi - lo + 1));
            int q = lo + (int)(rng() % (hi - lo + 1));
            return pair<int, int>(min(p, q), max(p, q));      // respects x1 <= x2
        };
        for (int trial = 0; trial < 5000; ++trial) {
            auto [ax1, ax2] = coord(-6, 6);
            auto [ay1, ay2] = coord(-6, 6);
            auto [bx1, bx2] = coord(-6, 6);
            auto [by1, by2] = coord(-6, 6);
            int want = SolutionBrute().computeArea(ax1, ay1, ax2, ay2, bx1, by1, bx2, by2);
            assert(Solution().computeArea(ax1, ay1, ax2, ay2, bx1, by1, bx2, by2) == want);
        }
    }
    puts("rectangle-area: ok");
}
#endif
