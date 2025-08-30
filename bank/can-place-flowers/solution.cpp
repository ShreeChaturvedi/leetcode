// can-place-flowers | LC 605 | Easy | https://leetcode.com/problems/can-place-flowers/
// Approaches: 1) greedy left-to-right, plant the moment it is legal  <- primary
//             2) count maximal zero runs, each run of length z (after padding both ends with a 0)
//                holds (z-1)/2 flowers
// C++ only: same two loops in any language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: greedy scan. Time O(n), Space O(1). PRIMARY. Mutates flowerbed.
// Greedy is safe because planting at the earliest legal plot never blocks a plot that a later
// choice would have kept: it only ever frees space to the right. The edges are the whole trick,
// treat "off the end" as empty rather than special-casing i == 0 and i == n-1 separately.
class Solution {
public:
    bool canPlaceFlowers(vector<int>& flowerbed, int n) {
        int len = flowerbed.size();
        for (int i = 0; i < len && n > 0; ++i) {
            if (flowerbed[i]) continue;
            bool leftFree  = (i == 0)       || flowerbed[i - 1] == 0;
            bool rightFree = (i == len - 1) || flowerbed[i + 1] == 0;
            if (leftFree && rightFree) {
                flowerbed[i] = 1;                       // plant, so the next plot sees it occupied
                --n;
            }
        }
        return n <= 0;                                  // n == 0 up front is already true
    }
};

// ===== Approach 2: zero-run arithmetic. Time O(n), Space O(1). Does not touch the input.
// A run of z zeros walled in by flowers on both sides fits (z-1)/2. Padding a virtual 0 onto each
// end makes the edge runs obey the same formula instead of needing their own case.
class SolutionRuns {
public:
    bool canPlaceFlowers(vector<int>& flowerbed, int n) {
        int len = flowerbed.size(), run = 1, capacity = 0;   // run starts at 1 for the left pad
        for (int i = 0; i < len; ++i) {
            if (flowerbed[i] == 0) {
                ++run;
            } else {
                capacity += (run - 1) / 2;
                run = 0;
            }
        }
        capacity += run / 2;                                  // right pad: (run + 1 - 1) / 2
        return capacity >= n;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> bed, int n, bool want) {
    vector<int> a = bed, b = bed;                             // approach 1 mutates its input
    assert(Solution().canPlaceFlowers(a, n) == want);
    assert(SolutionRuns().canPlaceFlowers(b, n) == want);
}
int main() {
    check({1, 0, 0, 0, 1}, 1, true);                          // sample 1
    check({1, 0, 0, 0, 1}, 2, false);                         // sample 2: the gap only holds one
    check({0}, 1, true);                                      // single empty plot, both edges free
    check({0}, 2, false);
    check({1}, 0, true);                                      // n = 0 is always true, nothing to plant
    check({0, 0, 0, 0}, 2, true);                             // edges let you use plots 0 and 2
    check({0, 0, 0, 0}, 3, false);
    check({1, 0, 0, 0, 0, 1}, 1, true);                       // even gap between flowers
    check({1, 0, 0, 0, 0, 1}, 2, false);
    check({0, 0, 1, 0, 0}, 2, true);                          // one on each side of the flower
    check({0, 0, 1, 0, 0}, 3, false);
    check({1, 0, 1, 0, 1}, 1, false);                         // fully blocked
    {                                                          // stress: 2*10^4 empty plots
        vector<int> big(20000, 0);
        check(big, 10000, true);
        check(big, 10001, false);
    }
    puts("can-place-flowers: ok");
}
#endif
