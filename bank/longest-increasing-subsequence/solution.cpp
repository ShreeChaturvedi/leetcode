// longest-increasing-subsequence | LC 300 | Medium | https://leetcode.com/problems/longest-increasing-subsequence/
// Approaches: 1) O(n^2) dp  2) patience piles + binary search O(n log n)  <- primary
// C++ only: lower_bound and bisect_left are the same call.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: patience sorting. Time O(n log n), Space O(n). PRIMARY.
// tails[k] = the smallest possible tail of an increasing subsequence of length k+1. That array
// is sorted, so binary search finds where x belongs. lower_bound (not upper_bound) because the
// subsequence must be STRICTLY increasing: an equal value replaces rather than extends.
// tails is NOT itself a valid subsequence, only its LENGTH is the answer.
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> tails;
        for (int x : nums) {
            auto it = lower_bound(tails.begin(), tails.end(), x);
            if (it == tails.end()) tails.push_back(x);   // x beats every tail: new longest
            else *it = x;                                // x is a smaller tail for that length
        }
        return tails.size();
    }
};

// ===== Approach 1: dp over endings. Time O(n^2), Space O(n). The derivation.
// dp[i] = LIS length ending exactly at i. Fine at the stated n <= 2500, dies at n = 10^5.
class SolutionDP {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        vector<int> dp(n, 1);
        int best = 1;
        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < i; ++j)
                if (nums[j] < nums[i]) dp[i] = max(dp[i], dp[j] + 1);
            best = max(best, dp[i]);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().lengthOfLIS(nums) == want);
    assert(SolutionDP().lengthOfLIS(nums) == want);
}
int main() {
    check({10, 9, 2, 5, 3, 7, 101, 18}, 4);       // sample 1: 2,3,7,18 (or 2,3,7,101)
    check({0, 1, 0, 3, 2, 3}, 4);                 // sample 2: 0,1,2,3
    check({7, 7, 7, 7, 7, 7, 7}, 1);              // sample 3: strict, so equals do not extend
    check({1}, 1);                                // single element
    check({5, 4, 3, 2, 1}, 1);                    // strictly decreasing
    check({1, 3, 6, 7, 9, 4, 10, 5, 6}, 6);       // 1,3,6,7,9,10
    check({-10000, 10000, -1, 0}, 3);             // values at the stated bounds, negatives
    {                                             // n at the stated limit, increasing
        vector<int> a(2500);
        iota(a.begin(), a.end(), -10000);
        check(a, 2500);
    }
    {                                             // 10^5 elements: O(n^2) would time out
        vector<int> a(100000);
        mt19937 rng(5);
        for (int& x : a) x = (int)(rng() % 1000000);
        assert(Solution().lengthOfLIS(a) > 0);
        vector<int> desc(100000);
        for (int i = 0; i < 100000; ++i) desc[i] = 100000 - i;
        assert(Solution().lengthOfLIS(desc) == 1);
    }
    {                                             // randomized cross-check of the two approaches
        mt19937 rng(13);
        for (int t = 0; t < 300; ++t) {
            int n = rng() % 40 + 1;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 15) - 7;
            assert(Solution().lengthOfLIS(a) == SolutionDP().lengthOfLIS(a));
        }
    }
    puts("longest-increasing-subsequence: ok");
}
#endif
