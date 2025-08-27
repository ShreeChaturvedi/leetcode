// subarray-product-less-than-k | LC 713 | Medium | https://leetcode.com/problems/subarray-product-less-than-k/
// Approaches: 1) sliding window O(n)  <- primary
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

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{10, 5, 2, 6}; assert(Solution().numSubarrayProductLessThanK(a, 100) == 8); }   // sample
    { vector<int> a{1, 2, 3};     assert(Solution().numSubarrayProductLessThanK(a, 0) == 0); }     // sample: k = 0
    { vector<int> a{1, 2, 3};     assert(Solution().numSubarrayProductLessThanK(a, 1) == 0); }     // k = 1, nothing < 1
    { vector<int> a{1};           assert(Solution().numSubarrayProductLessThanK(a, 2) == 1); }     // single element
    { vector<int> a{1, 1, 1};     assert(Solution().numSubarrayProductLessThanK(a, 2) == 6); }     // all ones: n(n+1)/2
    { vector<int> a{1000, 1000};  assert(Solution().numSubarrayProductLessThanK(a, 1000000) == 2); }  // product == k, not <
    puts("subarray-product-less-than-k: ok");
}
#endif
