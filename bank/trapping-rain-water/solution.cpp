// trapping-rain-water | LC 42 | Hard | https://leetcode.com/problems/trapping-rain-water/
// Approaches: 1) prefix/suffix max arrays O(n) space  2) monotonic stack  3) two pointers O(1) space  <- primary
// Water above column i is min(maxLeft[i], maxRight[i]) - height[i]. Every approach is a way of
// getting those two maxima; the column-by-column view is what makes the problem tractable.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: two pointers. Time O(n), Space O(1). PRIMARY.
// Keep running maxima from both ends. Whichever side's running max is SMALLER is the binding
// constraint for its own pointer: the other side already has something at least that tall, so
// min(maxLeft, maxRight) equals that smaller max no matter what lies in between. That lets you
// settle a column without ever computing the true maximum on the far side.
class Solution {
public:
    int trap(vector<int>& height) {
        int l = 0, r = (int)height.size() - 1, maxL = 0, maxR = 0, water = 0;
        while (l < r) {
            if (height[l] < height[r]) {          // left side is the shorter wall, so it decides
                maxL = max(maxL, height[l]);
                water += maxL - height[l];        // never negative: maxL was just updated
                ++l;
            } else {
                maxR = max(maxR, height[r]);
                water += maxR - height[r];
                --r;
            }
        }
        return water;
    }
};

// ===== Approach 2: monotonic decreasing stack. Time O(n), Space O(n).
// Fills water in horizontal layers instead of vertical columns. A bar taller than the stack top
// closes a basin: pop the bottom, and the layer's height is min(left wall, right wall) minus the
// popped bottom, its width the gap between the two walls.
class SolutionStack {
public:
    int trap(vector<int>& height) {
        vector<int> st;                                       // indices, heights decreasing
        int water = 0;
        for (int i = 0; i < (int)height.size(); ++i) {
            while (!st.empty() && height[st.back()] < height[i]) {
                int bottom = st.back(); st.pop_back();
                if (st.empty()) break;                        // no left wall, water spills out
                int width = i - st.back() - 1;
                int depth = min(height[st.back()], height[i]) - height[bottom];
                water += width * depth;
            }
            st.push_back(i);
        }
        return water;
    }
};

// ===== Approach 1: precompute both maxima. Time O(n), Space O(n). The literal formula.
// Write this one first in an interview, then collapse the two arrays into the two pointers.
class SolutionPrefix {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        if (n == 0) return 0;
        vector<int> maxL(n), maxR(n);
        maxL[0] = height[0];
        for (int i = 1; i < n; ++i) maxL[i] = max(maxL[i - 1], height[i]);
        maxR[n - 1] = height[n - 1];
        for (int i = n - 2; i >= 0; --i) maxR[i] = max(maxR[i + 1], height[i]);
        int water = 0;
        for (int i = 0; i < n; ++i) water += min(maxL[i], maxR[i]) - height[i];
        return water;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> height, int want) {
    assert(Solution().trap(height) == want);
    assert(SolutionStack().trap(height) == want);
    assert(SolutionPrefix().trap(height) == want);
}
// O(n^2) reference: for each column take the true max on both sides.
static int brute(const vector<int>& h) {
    int water = 0;
    for (int i = 0; i < (int)h.size(); ++i) {
        int L = 0, R = 0;
        for (int j = 0; j <= i; ++j) L = max(L, h[j]);
        for (int j = i; j < (int)h.size(); ++j) R = max(R, h[j]);
        water += min(L, R) - h[i];
    }
    return water;
}
int main() {
    check({0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, 6);   // sample
    check({4, 2, 0, 3, 2, 5}, 9);                     // sample
    check({}, 0);                                     // empty
    check({5}, 0);                                    // single bar, nothing to trap
    check({2, 2}, 0);                                 // flat
    check({1, 2, 3, 4}, 0);                           // strictly increasing: no right wall
    check({4, 3, 2, 1}, 0);                           // strictly decreasing: no left wall
    check({3, 0, 3}, 3);                              // the minimal basin
    check({5, 0, 5, 0, 5}, 10);                       // two basins in a row
    check({2, 0, 2, 0, 2, 0, 2}, 6);                  // the stack's multi-layer case
    check({100000, 0, 100000}, 100000);               // value limit, no overflow in int

    mt19937 rng(11);                                  // agree with the O(n^2) reference
    for (int trial = 0; trial < 3000; ++trial) {
        vector<int> h(rng() % 12);
        for (int& v : h) v = rng() % 6;
        check(h, brute(h));
    }
    {                                                 // n = 20000, the limit. Saw-tooth: every
        vector<int> h(20000);                         // even index 0, every odd index 10^5, so
        for (int i = 0; i < 20000; ++i) h[i] = (i % 2) ? 100000 : 0;   // 9999 pits of depth 10^5
        check(h, 9999 * 100000);                      // ~10^9, still inside int
    }
    puts("trapping-rain-water: ok");
}
#endif
