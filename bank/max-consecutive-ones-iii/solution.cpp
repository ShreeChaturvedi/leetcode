// max-consecutive-ones-iii | LC 1004 | Medium | https://leetcode.com/problems/max-consecutive-ones-iii/
// Approaches: 1) shrinking sliding window O(n)  <- primary  2) non-shrinking window O(n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sliding window with at most k zeros. Time O(n), Space O(1). PRIMARY.
// Reframe "flip at most k zeros" as "longest window containing at most k zeros". Both pointers
// only move forward, so each index is visited twice; there is nothing to binary search.
class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
        int left = 0, zeros = 0, best = 0;
        for (int right = 0; right < (int)nums.size(); ++right) {
            if (nums[right] == 0) ++zeros;
            while (zeros > k) {                     // shrink until the window is legal again
                if (nums[left] == 0) --zeros;
                ++left;
            }
            best = max(best, right - left + 1);
        }
        return best;
    }
};

// ===== Approach 2: window that never shrinks. Time O(n), Space O(1).
// The answer is monotone, so a window that is already the best length never needs to get smaller:
// on an illegal window slide BOTH ends by one. The width is the answer at the end, no max() at all.
class SolutionNoShrink {
public:
    int longestOnes(vector<int>& nums, int k) {
        int left = 0, right = 0, zeros = 0;
        for (; right < (int)nums.size(); ++right) {
            if (nums[right] == 0) ++zeros;
            if (zeros > k) {
                if (nums[left] == 0) --zeros;
                ++left;
            }
        }
        return right - left;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int k, int want) {
    assert(Solution().longestOnes(nums, k) == want);
    assert(SolutionNoShrink().longestOnes(nums, k) == want);
}
int main() {
    check({1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0}, 2, 6);                             // sample
    check({0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1}, 3, 10);    // sample 2
    check({0}, 0, 0);                                                            // k = 0, no ones
    check({1}, 0, 1);                                                            // k = 0, all ones
    check({0, 0, 0}, 3, 3);                                                      // k covers the whole array
    check({0, 0, 0}, 5, 3);                                                      // k larger than the zero count
    check({1, 1, 1, 1}, 2, 4);                                                   // no zeros to spend
    check({0, 1, 1, 1, 0}, 1, 4);                                                // best window is not at index 0
    {                                                                            // large: 1e5, O(n^2) would TLE
        vector<int> a(100000);
        for (int i = 0; i < 100000; ++i) a[i] = (i % 3 == 0) ? 0 : 1;
        // zeros sit at every third index; a window of 3003 would hold 1001 zeros, so 3002 is the cap
        assert(Solution().longestOnes(a, 1000) == 3002);
        assert(SolutionNoShrink().longestOnes(a, 1000) == 3002);
    }
    puts("max-consecutive-ones-iii: ok");
}
#endif
