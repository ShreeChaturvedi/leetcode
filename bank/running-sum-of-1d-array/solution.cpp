// running-sum-of-1d-array | LC 1480 | Easy | https://leetcode.com/problems/running-sum-of-1d-array/
// Approaches: 1) in-place prefix sum O(n) time O(1) extra  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: prefix sum in place. Time O(n), Space O(1) beyond the output. PRIMARY.
// nums[i] += nums[i-1]. n <= 1000 and |nums[i]| <= 1e6, so the running sum fits in int
// (worst case 1000 * 1e6 = 1e9 < 2^31-1). Any larger n would need long long.
class Solution {
public:
    vector<int> runningSum(vector<int>& nums) {
        for (size_t i = 1; i < nums.size(); ++i) nums[i] += nums[i - 1];
        return nums;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{1,2,3,4};   assert((Solution().runningSum(a) == vector<int>{1,3,6,10})); }
    { vector<int> a{1,1,1,1,1}; assert((Solution().runningSum(a) == vector<int>{1,2,3,4,5})); }
    { vector<int> a{3,1,2,10,1};assert((Solution().runningSum(a) == vector<int>{3,4,6,16,17})); }
    // single element: loop never runs
    { vector<int> a{-7};        assert((Solution().runningSum(a) == vector<int>{-7})); }
    // negatives can drag the running sum below zero and back up
    { vector<int> a{-1000000,1000000,-5,5}; assert((Solution().runningSum(a) == vector<int>{-1000000,0,-5,0})); }
    // n and |value| at the stated limits: 1000 * 1e6 = 1e9, still inside int
    { vector<int> a(1000, 1000000);
      vector<int> got = Solution().runningSum(a);
      assert(got.front() == 1000000);
      assert(got.back() == 1000000000); }
    puts("running-sum-of-1d-array: ok");
}
#endif
