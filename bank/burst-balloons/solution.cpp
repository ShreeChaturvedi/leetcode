// burst-balloons | LC 312 | Hard | https://leetcode.com/problems/burst-balloons/
// Approaches: 1) interval DP bottom-up O(n^3)  <- primary  2) the same recurrence, top-down memo
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: interval DP over the LAST balloon burst. Time O(n^3), Space O(n^2). PRIMARY.
// The trick is the inversion. Choosing which balloon to burst FIRST leaves two halves whose
// neighbours depend on each other, so the subproblems are not independent. Choose the one burst
// LAST in an open interval (i, j) instead: when it goes, i and j are its neighbours by definition,
// so it scores nums[i]*nums[k]*nums[j] and the halves (i,k) and (k,j) are fully independent.
// Pad with 1s at both ends so the out-of-range neighbours are a plain multiply by 1.
class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        vector<int> a(n + 2, 1);
        for (int i = 0; i < n; ++i) a[i + 1] = nums[i];
        // dp[i][j] = best coins from bursting everything strictly between i and j
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));
        for (int len = 2; len <= n + 1; ++len)              // len = j - i, shortest interval first
            for (int i = 0; i + len <= n + 1; ++i) {
                int j = i + len;
                for (int k = i + 1; k < j; ++k)             // k is burst LAST inside (i, j)
                    dp[i][j] = max(dp[i][j], dp[i][k] + a[i] * a[k] * a[j] + dp[k][j]);
            }
        return dp[0][n + 1];
    }
};

// ===== Approach 2: top-down memo. Time O(n^3), Space O(n^2).
// Identical recurrence; the recursion makes the "burst k last" split easier to read, and it only
// touches the intervals it needs.
class SolutionMemo {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        vector<int> a(n + 2, 1);
        for (int i = 0; i < n; ++i) a[i + 1] = nums[i];
        vector<vector<int>> memo(n + 2, vector<int>(n + 2, -1));

        function<int(int, int)> solve = [&](int i, int j) {
            if (i + 1 >= j) return 0;                       // nothing strictly between
            int& m = memo[i][j];
            if (m >= 0) return m;
            m = 0;
            for (int k = i + 1; k < j; ++k)
                m = max(m, solve(i, k) + a[i] * a[k] * a[j] + solve(k, j));
            return m;
        };
        return solve(0, n + 1);
    }
};

// ===== Rejected: greedy (always burst the smallest, or always the largest). Both fail on
// {3,1,5,8}: the greedy order scores 152 at best, the answer is 167.

#ifndef LEETCODE_SUBMIT
// Ground truth for small n: try every burst order. O(n! * n), so n <= 8.
// Permutes INDICES, not values, so duplicates and positions stay honest.
static int bruteForce(const vector<int>& nums) {
    int n = nums.size(), best = 0;
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    do {
        vector<char> gone(n, 0);
        int coins = 0;
        for (int k : idx) {
            int l = 1, r = 1;
            for (int i = k - 1; i >= 0; --i) if (!gone[i]) { l = nums[i]; break; }
            for (int i = k + 1; i < n;  ++i) if (!gone[i]) { r = nums[i]; break; }
            coins += l * nums[k] * r;
            gone[k] = 1;
        }
        best = max(best, coins);
    } while (next_permutation(idx.begin(), idx.end()));
    return best;
}
static void check(vector<int> nums, int want) {
    assert(Solution().maxCoins(nums) == want);
    assert(SolutionMemo().maxCoins(nums) == want);
    if (nums.size() <= 8) assert(bruteForce(nums) == want);
}
int main() {
    check({3, 1, 5, 8}, 167);                                       // sample: 3*1*5 + 3*5*8 + 1*3*8 + 1*8*1
    check({1, 5}, 10);                                              // sample 2: 1*5 + 5 = 10
    check({5}, 5);                                                  // single balloon, both sides pad to 1
    check({0, 0}, 0);                                               // zeros are legal, nothing to win
    check({7, 0, 7}, 56);                                           // a zero between two big ones
    check({1, 1, 1, 1}, 4);                                         // all equal
    {                                                               // no structure: brute force decides
        vector<int> a{9, 76, 64, 21, 3, 47, 12};
        assert(Solution().maxCoins(a) == bruteForce(a));
        assert(SolutionMemo().maxCoins(a) == bruteForce(a));
    }
    {                                                               // n = 100, O(n^3) is ~1e6 transitions
        vector<int> a(100, 100);
        int got = Solution().maxCoins(a);
        assert(got == 100 * 100 * 100 * 98 + 100 * 100 + 100);      // 98 interior bursts, then 2 edges
    }
    puts("burst-balloons: ok");
}
#endif
