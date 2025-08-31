// minimum-size-subarray-sum | LC 209 | Medium | https://leetcode.com/problems/minimum-size-subarray-sum/
// Approaches: 1) sliding window O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sliding window. Time O(n), Space O(1). PRIMARY.
// All values are positive, so extending right only grows the sum and shrinking left only shrinks it.
// That monotonicity is what makes the window valid; with negatives allowed this approach breaks and
// the problem becomes the much harder LC 862.
// Each index enters and leaves the window once, so the nested while is still O(n) total.
class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int n = nums.size(), best = INT_MAX, l = 0;
        long long sum = 0;                                 // 1e5 * 1e4 = 1e9 fits int, but only just
        for (int r = 0; r < n; ++r) {
            sum += nums[r];
            while (sum >= target) {                        // shrink while still valid
                best = min(best, r - l + 1);
                sum -= nums[l++];
            }
        }
        return best == INT_MAX ? 0 : best;                 // 0 when no subarray reaches target
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{2,3,1,2,4,3}; assert(Solution().minSubArrayLen(7, a) == 2); }    // sample: [4,3]
    { vector<int> a{1,4,4};       assert(Solution().minSubArrayLen(4, a) == 1); }    // sample
    { vector<int> a{1,1,1,1,1,1,1,1}; assert(Solution().minSubArrayLen(11, a) == 0); }  // sample: impossible
    { vector<int> a{1};           assert(Solution().minSubArrayLen(1, a) == 1); }    // single element, exact
    { vector<int> a{1};           assert(Solution().minSubArrayLen(2, a) == 0); }    // single element, short
    { vector<int> a{5,1,1,1,5};   assert(Solution().minSubArrayLen(10, a) == 5); }   // answer is the whole array
    { vector<int> a{1,2,3,4,5};   assert(Solution().minSubArrayLen(15, a) == 5); }
    {   // n at the stated limit with a large target: 1e5 ones, target 1e9 is unreachable -> 0
        vector<int> a(100000, 1);
        assert(Solution().minSubArrayLen(1000000000, a) == 0);
        assert(Solution().minSubArrayLen(100000, a) == 100000);
        a[99999] = 10000;
        assert(Solution().minSubArrayLen(10000, a) == 1);
    }
    puts("minimum-size-subarray-sum: ok");
}
#endif
