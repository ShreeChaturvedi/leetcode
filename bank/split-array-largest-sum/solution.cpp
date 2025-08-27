// split-array-largest-sum | LC 410 | Hard | https://leetcode.com/problems/split-array-largest-sum/
// Approaches: 1) DP over (prefix, parts) O(n^2*k)  2) binary search the answer O(n log sum)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: binary search on the answer. Time O(n log(sum)), Space O(1). PRIMARY.
// The answer lives in [max(nums), sum(nums)]. For a candidate cap, the minimum number of subarrays
// you need is fixed and greedy: extend the current piece while it fits, cut when it does not.
// pieces(cap) is non-increasing in cap, so "pieces(cap) <= k" is a monotone predicate. Find its
// first true. Greedy is safe because cutting later can never reduce the piece count.
class Solution {
public:
    int splitArray(vector<int>& nums, int k) {
        long long lo = 0, hi = 0;
        for (int v : nums) { lo = max(lo, (long long)v); hi += v; }
        while (lo < hi) {                                  // first cap that works
            long long mid = lo + (hi - lo) / 2;
            if (pieces(nums, mid) <= k) hi = mid;
            else lo = mid + 1;
        }
        return (int)lo;
    }

private:
    // Fewest subarrays with every sum <= cap. cap >= max(nums) is guaranteed by the search range.
    static int pieces(const vector<int>& nums, long long cap) {
        int cnt = 1;
        long long cur = 0;
        for (int v : nums) {
            if (cur + v > cap) { ++cnt; cur = v; }
            else cur += v;
        }
        return cnt;
    }
};

// ===== Approach 1: DP. Time O(n^2*k), Space O(n*k). Kept for the derivation.
// dp[j][i] = min largest-sum splitting nums[0..i) into j parts. Last part is nums[t..i), so
// dp[j][i] = min over t of max(dp[j-1][t], sum(t..i)). Correct, but 1000^2*50 = 5e7 states*work
// with a much worse constant than the binary search, which does 1000 * 30 element visits.
class SolutionDP {
public:
    int splitArray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + nums[i];
        const long long INF = LLONG_MAX / 4;
        vector<vector<long long>> dp(k + 1, vector<long long>(n + 1, INF));
        dp[0][0] = 0;
        for (int j = 1; j <= k; ++j)
            for (int i = j; i <= n; ++i)
                for (int t = j - 1; t < i; ++t)
                    if (dp[j - 1][t] < INF)
                        dp[j][i] = min(dp[j][i], max(dp[j - 1][t], pre[i] - pre[t]));
        return (int)dp[k][n];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int k, int want, bool dp = true) {
    assert(Solution().splitArray(nums, k) == want);
    if (dp) assert(SolutionDP().splitArray(nums, k) == want);
}
int main() {
    check({7, 2, 5, 10, 8}, 2, 18);                   // sample 1: [7,2,5] | [10,8]
    check({1, 2, 3, 4, 5}, 2, 9);                     // sample 2: [1,2,3,4] | [5]
    check({1, 4, 4}, 3, 4);                           // k == n, answer is max(nums)
    check({10}, 1, 10);                               // single element
    check({0, 0, 0, 0}, 2, 0);                        // all zeros, lower bound is 0 not 1
    check({5, 5, 5, 5}, 2, 10);                       // all same
    check({2, 3, 1, 1, 1, 1, 1}, 5, 3);               // greedy-from-the-left cut count matters
    check({1000000, 1000000}, 1, 2000000);            // one part, answer is the whole sum
    {                                                 // stress: n at the limit, values at the limit
        vector<int> a(1000, 1000000);                 // 50 parts of 20 elements each
        assert(Solution().splitArray(a, 50) == 20000000);
        assert(Solution().splitArray(a, 1) == 1000000000);   // sum fits in int, but only just
    }
    puts("split-array-largest-sum: ok");
}
#endif
