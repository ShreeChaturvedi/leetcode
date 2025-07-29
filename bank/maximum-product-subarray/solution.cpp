// maximum-product-subarray | LC 152 | Medium | https://leetcode.com/problems/maximum-product-subarray/
// Approaches: 1) brute O(n^2)  2) prefix/suffix sweep  3) track running max AND min  <- primary
// C++ only: nothing language-specific here.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: carry the running max and min. Time O(n), Space O(1). PRIMARY.
// Kadane fails because a negative flips the ranking: the most negative product so far becomes
// the best the moment another negative arrives. So keep both extremes ending at i. A zero
// resets both to nums[i], which is exactly the "start a fresh subarray" case.
// The stated guarantee only covers prefix and suffix products, and a subarray fenced by zeros
// on both sides is bounded by neither, so the running values use long long.
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        long long curMax = nums[0], curMin = nums[0], best = nums[0];
        for (size_t i = 1; i < nums.size(); ++i) {
            long long x = nums[i];
            if (x < 0) swap(curMax, curMin);      // negative swaps which extreme is which
            curMax = max(x, curMax * x);          // max(start fresh, extend)
            curMin = min(x, curMin * x);
            best = max(best, curMax);
        }
        return (int)best;
    }
};

// ===== Approach 2: prefix and suffix sweep. Time O(n), Space O(1).
// The optimal subarray always runs to a zero or to an end of the array, so sweeping the running
// product left to right and right to left (resetting on zero) sees it. No case analysis on signs.
class SolutionPrefixSuffix {
public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size();
        long long best = LLONG_MIN, pre = 1, suf = 1;
        for (int i = 0; i < n; ++i) {
            pre = (pre == 0 ? nums[i] : pre * nums[i]);
            suf = (suf == 0 ? nums[n - 1 - i] : suf * nums[n - 1 - i]);
            best = max({best, pre, suf});
        }
        return (int)best;
    }
};

// ===== Approach 1: every subarray. Time O(n^2), Space O(1). The starting point.
class SolutionBrute {
public:
    int maxProduct(vector<int>& nums) {
        long long best = LLONG_MIN;
        for (size_t i = 0; i < nums.size(); ++i) {
            long long p = 1;
            for (size_t j = i; j < nums.size(); ++j) {
                p *= nums[j];
                best = max(best, p);
            }
        }
        return (int)best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().maxProduct(nums) == want);
    assert(SolutionPrefixSuffix().maxProduct(nums) == want);
    assert(SolutionBrute().maxProduct(nums) == want);
}
int main() {
    check({2, 3, -2, 4}, 6);                      // sample 1
    check({-2, 0, -1}, 0);                        // sample 2: the answer is the zero itself
    check({-2}, -2);                              // single negative: answer must be negative
    check({0}, 0);
    check({-2, 3, -4}, 24);                       // two negatives multiply back to positive
    check({2, -5, -2, -4, 3}, 24);                // best window is -5,-2,-4,3 -> not a suffix of signs
    check({-1, -2, -9, -6}, 108);                 // odd count of negatives: drop one end
    check({0, 2, 0, -3, 0}, 2);                   // zeros fence the candidates
    check({-2, 0, -1, 0, -3, -4}, 12);            // best sits between two zeros
    {                                             // n at the stated limit, O(n^2) would time out
        vector<int> a(20000, 1);
        for (int i = 1; i < 20000; i += 2) a[i] = -1;
        a[12345] = 2;
        assert(Solution().maxProduct(a) == 2);
        assert(SolutionPrefixSuffix().maxProduct(a) == 2);
    }
    {                                             // randomized cross-check against brute force
        mt19937 rng(3);
        for (int t = 0; t < 500; ++t) {
            int n = rng() % 9 + 1;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 7) - 3;   // -3..3, includes zeros
            int want = SolutionBrute().maxProduct(a);
            assert(Solution().maxProduct(a) == want);
            assert(SolutionPrefixSuffix().maxProduct(a) == want);
        }
    }
    puts("maximum-product-subarray: ok");
}
#endif
