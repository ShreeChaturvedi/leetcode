// house-robber | LC 198 | Medium | https://leetcode.com/problems/house-robber/
// Approaches: 1) dp array O(n) space  2) two rolling vars O(1) space  <- primary
// C++ only: same three lines in any language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: rolling vars. Time O(n), Space O(1). PRIMARY.
// best(i) = max(best(i-1), best(i-2) + nums[i]): at house i you either skip it and keep
// the best through i-1, or take it and add the best through i-2 (i-1 is off limits).
// Only the last two values ever matter, so the array collapses to two ints.
class Solution {
public:
    int rob(vector<int>& nums) {
        int skip = 0, take = 0;                   // best(i-2), best(i-1)
        for (int x : nums) {
            int cur = max(take, skip + x);
            skip = take;
            take = cur;
        }
        return take;
    }
};

// ===== Approach 1: explicit dp table. Time O(n), Space O(n). The recurrence written out.
class SolutionDP {
public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        vector<int> dp(n + 1, 0);                 // dp[i] = best using the first i houses
        dp[1] = nums[0];
        for (int i = 2; i <= n; ++i) dp[i] = max(dp[i - 1], dp[i - 2] + nums[i - 1]);
        return dp[n];
    }
};

#ifndef LEETCODE_SUBMIT
static int brute(const vector<int>& nums, int i) {   // exponential reference, small inputs only
    if (i >= (int)nums.size()) return 0;
    return max(brute(nums, i + 1), nums[i] + brute(nums, i + 2));
}
static void check(vector<int> nums, int want) {
    assert(Solution().rob(nums) == want);
    assert(SolutionDP().rob(nums) == want);
}
int main() {
    check({1, 2, 3, 1}, 4);                       // sample 1: houses 0 and 2
    check({2, 7, 9, 3, 1}, 12);                   // sample 2: houses 0, 2, 4
    check({5}, 5);                                // single house
    check({2, 1}, 2);                             // two houses: take the bigger
    check({0, 0, 0, 0}, 0);                       // all zeros, the stated lower bound
    check({2, 1, 1, 2}, 4);                       // greedy-by-largest-first would take 2,1 and lose
    {                                             // n and values at the stated limits
        vector<int> a(100, 400);
        check(a, 20000);
    }
    {                                             // randomized cross-check against brute force
        mt19937 rng(7);
        for (int t = 0; t < 300; ++t) {
            int n = rng() % 12 + 1;
            vector<int> a(n);
            for (int& x : a) x = rng() % 20;
            assert(Solution().rob(a) == brute(a, 0));
        }
    }
    puts("house-robber: ok");
}
#endif
