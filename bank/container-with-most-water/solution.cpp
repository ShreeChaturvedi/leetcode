// container-with-most-water | LC 11 | Medium | https://leetcode.com/problems/container-with-most-water/
// Approaches: 1) two-pointer greedy O(n)  <- primary  2) brute force O(n^2)
// n is 2..1e5, height[i] in [0, 1e4]. Area = min(h[l], h[r]) * (r - l); max area < 1e4 * 1e5 = 1e9 < INT_MAX.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers from the ends, always move the SHORTER wall. Time O(n), Space O(1). PRIMARY.
// Why moving the shorter wall loses nothing: for the current pair (l, r), every other pair using the
// shorter wall has width < r - l and height <= that same shorter wall, so all of them are <= the area
// just recorded. The shorter wall can therefore be discarded, never the taller one.
class Solution {
public:
    int maxArea(vector<int>& height) {
        int lo = 0, hi = (int)height.size() - 1, best = 0;
        while (lo < hi) {
            best = max(best, min(height[lo], height[hi]) * (hi - lo));
            if (height[lo] < height[hi]) ++lo;
            else --hi;                       // ties: moving either is safe, both are exhausted anyway
        }
        return best;
    }
};

// ===== Approach 2: every pair. Time O(n^2), Space O(1). The baseline the greedy replaces.
class SolutionBrute {
public:
    int maxArea(vector<int>& height) {
        int n = height.size(), best = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                best = max(best, min(height[i], height[j]) * (j - i));
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> h, int want) {
    assert(Solution().maxArea(h) == want);
    assert(SolutionBrute().maxArea(h) == want);
}
int main() {
    check({1, 8, 6, 2, 5, 4, 8, 3, 7}, 49);      // sample 1: walls 8 and 7, width 7
    check({1, 1}, 1);                            // sample 2: the minimum n
    check({0, 0}, 0);                            // zero heights
    check({1, 2, 4, 3}, 4);                      // best is NOT the widest pair
    check({2, 3, 4, 5, 18, 17, 6}, 17);          // tall pair in the middle beats the wide one
    check({10000, 0, 0, 0, 10000}, 40000);       // tall ends, empty middle
    check({1, 2, 3, 4, 5, 6}, 9);                // strictly increasing: answer pairs 3 and 6
    check({6, 5, 4, 3, 2, 1}, 9);                // mirrored
    {   // the greedy must not stop at the first local best: a taller wall hides far to the right
        vector<int> h{2, 1, 1, 1, 1, 1, 1, 1, 1, 3};
        check(h, 18);
    }
    {   // stress: n = 1e5 (the stated limit). O(n^2) would be 1e10 ops, so only the greedy runs.
        vector<int> h(100000, 1);
        h[0] = h.back() = 10000;
        assert(Solution().maxArea(h) == 10000 * 99999);   // 999990000, still under INT_MAX
        vector<int> ramp(100000);
        iota(ramp.begin(), ramp.end(), 1);                // 1..1e5, but heights cap at 1e4 on the judge
        for (int& v : ramp) v = min(v, 10000);
        assert(Solution().maxArea(ramp) > 0);
    }
    puts("container-with-most-water: ok");
}
#endif
