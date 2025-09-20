// subarray-product-less-than-k | LC 713 | Medium | https://leetcode.com/problems/subarray-product-less-than-k/
// Approaches: 1) sliding window O(n)  <- primary  2) brute force over every subarray O(n^2)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sliding window. Time O(n), Space O(1). PRIMARY.
// nums[i] >= 1, so the product is monotone in the window width: growing the window can only raise it.
// For each right end, shrink from the left until prod < k; every window ending at r that starts at
// l..r then qualifies, which is r - l + 1 new subarrays.
// k <= 1 is the trap: no product of positive ints is < 1, and the shrink loop would run l past r.
class Solution {
public:
    int numSubarrayProductLessThanK(vector<int>& nums, int k) {
        if (k <= 1) return 0;
        int n = nums.size(), ans = 0, l = 0;
        long long prod = 1;                                  // 1000^n overflows int fast
        for (int r = 0; r < n; ++r) {
            prod *= nums[r];
            while (prod >= k) prod /= nums[l++];
            ans += r - l + 1;
        }
        return ans;
    }
};

// ===== Approach 2: extend every start until the product hits k. Time O(n^2), Space O(1).
// Kept for the derivation: the inner loop already breaks early, and noticing that the break point is
// non-decreasing as the start moves right is exactly the step that collapses it into one window.
class SolutionBrute {
public:
    int numSubarrayProductLessThanK(vector<int>& nums, int k) {
        int n = nums.size(), ans = 0;
        for (int i = 0; i < n; ++i) {
            long long prod = 1;
            for (int j = i; j < n; ++j) {
                prod *= nums[j];
                if (prod >= k) break;
                ++ans;
            }
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{10, 5, 2, 6}; assert(Solution().numSubarrayProductLessThanK(a, 100) == 8); }   // sample
    { vector<int> a{10, 5, 2, 6}; assert(SolutionBrute().numSubarrayProductLessThanK(a, 100) == 8); }
    { vector<int> a{1, 2, 3};     assert(Solution().numSubarrayProductLessThanK(a, 0) == 0); }     // sample: k = 0
    { vector<int> a{1, 2, 3};     assert(Solution().numSubarrayProductLessThanK(a, 1) == 0); }     // k = 1, nothing < 1
    { vector<int> a{1};           assert(Solution().numSubarrayProductLessThanK(a, 2) == 1); }     // single element
    { vector<int> a{1, 1, 1};     assert(Solution().numSubarrayProductLessThanK(a, 2) == 6); }     // all ones: n(n+1)/2
    { vector<int> a{1000, 1000};  assert(Solution().numSubarrayProductLessThanK(a, 1000000) == 2); }  // product == k, not <
    {   // randomized: the window must match the definition, brute force
        mt19937 rng(5);
        for (int t = 0; t < 200; ++t) {
            int n = 1 + rng() % 40;
            vector<int> a(n);
            for (int& x : a) x = 1 + rng() % 12;           // 1s matter: they never shrink the window
            int k = rng() % 5000;
            assert(Solution().numSubarrayProductLessThanK(a, k) ==
                   SolutionBrute().numSubarrayProductLessThanK(a, k));
        }
    }
    {   // n at the stated limit, all ones and k > 1: every one of the n(n+1)/2 subarrays counts
        vector<int> a(30000, 1);
        assert(Solution().numSubarrayProductLessThanK(a, 2) == 30000 * 30001 / 2);
    }
    puts("subarray-product-less-than-k: ok");
}
#endif
