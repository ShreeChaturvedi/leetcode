// left-and-right-sum-differences | LC 2574 | Easy | https://leetcode.com/problems/left-and-right-sum-differences/
// Approaches: 1) running left sum against total O(n) time O(1) extra  <- primary   2) two prefix arrays O(n)
// C++ only: it is one pass over an array, nothing changes between languages.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one pass. rightSum[i] = total - leftSum[i] - nums[i]. Time O(n), Space O(1) extra. PRIMARY.
// nums[i] <= 10^5 and n <= 1000, so total fits in int, but the sums are kept in long long anyway:
// the |left - right| difference is what LeetCode returns as int and it stays well inside range.
class Solution {
public:
    vector<int> leftRightDifference(vector<int>& nums) {
        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        long long left = 0;
        vector<int> ans;
        ans.reserve(nums.size());
        for (int x : nums) {
            long long right = total - left - x;
            ans.push_back((int)llabs(left - right));
            left += x;                              // add AFTER using it: leftSum excludes nums[i]
        }
        return ans;
    }
};

// ===== Approach 2: build both prefix arrays first. Time O(n), Space O(n). The literal reading of the statement.
class SolutionPrefix {
public:
    vector<int> leftRightDifference(vector<int>& nums) {
        int n = (int)nums.size();
        vector<long long> leftSum(n, 0), rightSum(n, 0);
        for (int i = 1; i < n; ++i) leftSum[i] = leftSum[i - 1] + nums[i - 1];
        for (int i = n - 2; i >= 0; --i) rightSum[i] = rightSum[i + 1] + nums[i + 1];
        vector<int> ans(n);
        for (int i = 0; i < n; ++i) ans[i] = (int)llabs(leftSum[i] - rightSum[i]);
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    assert(Solution().leftRightDifference(nums) == want);
    assert(SolutionPrefix().leftRightDifference(nums) == want);
}

int main() {
    check({10, 4, 8, 3}, {15, 1, 11, 22});          // sample 1
    check({1}, {0});                                // sample 2, n == 1: both sums are empty
    check({1, 1}, {1, 1});                          // n == 2, symmetric
    check({2, 2, 2}, {4, 0, 4});                    // the middle balances exactly
    {                                               // n and values at the stated limits: 1000 * 10^5
        vector<int> big(1000, 100000);
        auto got = Solution().leftRightDifference(big);
        assert(got == SolutionPrefix().leftRightDifference(big));
        assert(got.front() == 999 * 100000);        // leftSum 0 vs rightSum 999*10^5
        assert(got.back() == 999 * 100000);
        assert(got[499] == 100000);                 // 499 left, 500 right
    }
    puts("left-and-right-sum-differences: ok");
}
#endif
