// maximum-number-of-jumps-to-reach-the-last-index | LC 2770 | Medium | https://leetcode.com/problems/maximum-number-of-jumps-to-reach-the-last-index/
// Approaches: 1) forward O(n^2) DP over reachable indices  <- primary  2) memoized recursion, same bound
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: DP, dp[j] = most jumps to land on j. Time O(n^2), Space O(n). PRIMARY.
// n <= 1000, so the quadratic scan is the intended solution; there is nothing to prune because the
// jump condition |nums[j] - nums[i]| <= target is a band on values, not on indices.
// The one bug that matters: dp[j] must distinguish "unreachable" from "reachable in 0 jumps".
// Only index 0 starts at 0; everything else starts at -1 and an edge from an unreachable i must be
// ignored. Fold dp[j] = max(dp[j], dp[i] + 1) blindly with dp initialised to 0 and you invent paths
// that never touch index 0 (see SolutionWRONG below).
// nums[j] - nums[i] spans [-2e9, 2e9] and target reaches 2e9; both fit in int32 (< 2147483647), so
// there is no overflow here. long long below is for readability, not for correctness.
class Solution {
public:
    int maximumJumps(vector<int>& nums, int target) {
        int n = (int)nums.size();
        vector<int> dp(n, -1);
        dp[0] = 0;
        for (int j = 1; j < n; ++j)
            for (int i = 0; i < j; ++i) {
                if (dp[i] < 0) continue;                        // i itself is not reachable from 0
                long long d = (long long)nums[j] - nums[i];
                if (d >= -(long long)target && d <= (long long)target) dp[j] = max(dp[j], dp[i] + 1);
            }
        return dp[n - 1];
    }
};

// ===== Approach 2: top-down memo from index 0. Time O(n^2), Space O(n).
// best(i) = most jumps from i to n-1, or -1 if n-1 is not reachable from i. Same recurrence read
// backwards; the -1 sentinel does the same job of refusing to extend a dead branch.
class SolutionMemo {
public:
    int maximumJumps(vector<int>& nums, int target) {
        int n = (int)nums.size();
        vector<int> memo(n, -2);                                // -2 = not computed, -1 = dead end
        return best(0, nums, target, memo);
    }

private:
    int best(int i, const vector<int>& nums, int target, vector<int>& memo) {
        int n = (int)nums.size();
        if (i == n - 1) return 0;
        if (memo[i] != -2) return memo[i];
        int r = -1;
        for (int j = i + 1; j < n; ++j) {
            long long d = (long long)nums[j] - nums[i];
            if (d < -(long long)target || d > (long long)target) continue;
            int sub = best(j, nums, target, memo);
            if (sub >= 0) r = max(r, sub + 1);
        }
        return memo[i] = r;
    }
};

// ===== WRONG on purpose: dp initialised to 0 with no reachability check.
// It passes all three samples (verified in main), because in every sample the indices that are not
// reachable from 0 happen not to improve dp[n-1]. On [0,10,11] with target = 1 it reports 1: index 1
// is unreachable from index 0, but dp[1] = 0 makes it look like a legal starting point for the jump
// into index 2. Correct answer: -1.
class SolutionWRONG {
public:
    int maximumJumps(vector<int>& nums, int target) {
        int n = (int)nums.size();
        vector<int> dp(n, 0);
        for (int j = 1; j < n; ++j)
            for (int i = 0; i < j; ++i) {
                long long d = (long long)nums[j] - nums[i];
                if (d >= -(long long)target && d <= (long long)target) dp[j] = max(dp[j], dp[i] + 1);
            }
        return dp[n - 1] == 0 ? -1 : dp[n - 1];
    }
};

#ifndef LEETCODE_SUBMIT
static void checkAll(vector<int> nums, int target, int want) {
    assert(Solution().maximumJumps(nums, target) == want);
    assert(SolutionMemo().maximumJumps(nums, target) == want);
}

int main() {
    checkAll({1, 3, 6, 4, 1, 2}, 2, 3);                 // sample 1
    checkAll({1, 3, 6, 4, 1, 2}, 3, 5);                 // sample 2, every consecutive hop is legal
    checkAll({1, 3, 6, 4, 1, 2}, 0, -1);                // sample 3, target = 0 allows only equal values
    checkAll({0, 10, 11}, 1, -1);                       // separates SolutionWRONG: index 1 is unreachable
    checkAll({5, 5}, 0, 1);                             // n = 2 at the lower bound, target = 0 but values match
    checkAll({0, 7}, 3, -1);                            // n = 2, single hop too wide
    checkAll({-1000000000, 1000000000}, 2000000000, 1); // extreme values: the gap is exactly 2e9 == target
    checkAll({-1000000000, 1000000000}, 1999999999, -1);// one below the gap
    checkAll({1, 2, 3, 4, 5}, 1, 4);                    // strictly increasing, answer is n - 1

    // SolutionWRONG really does pass every official sample, and really does break on the extra case.
    { vector<int> a{1, 3, 6, 4, 1, 2}; assert(SolutionWRONG().maximumJumps(a, 2) == 3); }
    { vector<int> a{1, 3, 6, 4, 1, 2}; assert(SolutionWRONG().maximumJumps(a, 3) == 5); }
    { vector<int> a{1, 3, 6, 4, 1, 2}; assert(SolutionWRONG().maximumJumps(a, 0) == -1); }
    { vector<int> a{0, 10, 11};        assert(SolutionWRONG().maximumJumps(a, 1) == 1); }   // != -1

    // n at the stated limit with target large enough that every index chains: answer n - 1.
    {
        vector<int> big(1000);
        for (int i = 0; i < 1000; ++i) big[i] = i;
        checkAll(big, 1, 999);
    }
    puts("maximum-number-of-jumps-to-reach-the-last-index: ok");
}
#endif
