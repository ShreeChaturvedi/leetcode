// jump-game-ii | LC 45 | Medium | https://leetcode.com/problems/jump-game-ii/
// Approaches: 1) DP over reachable positions O(n^2)  2) greedy BFS by levels O(n) <- primary
// Constraints: 1 <= n <= 10^4, 0 <= nums[i] <= 1000, and the test data guarantees index n-1 is reachable.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: greedy, implicit BFS by levels. Time O(n), Space O(1). PRIMARY.
// This is BFS on the graph i -> i+1..i+nums[i] with the queue collapsed into an interval. curEnd is the
// last index of the current level, farthest is the furthest index the current level can reach. Hitting
// curEnd means the level is exhausted, so pay one jump and the next level becomes [curEnd+1, farthest].
// The loop stops at n-2: arriving at the last index costs nothing more.
class Solution {
public:
    int jump(vector<int>& nums) {
        int n = nums.size(), jumps = 0, curEnd = 0, farthest = 0;
        for (int i = 0; i + 1 < n; ++i) {
            farthest = max(farthest, i + nums[i]);
            if (i == curEnd) { ++jumps; curEnd = farthest; }
        }
        return jumps;
    }
};

// ===== Approach 1: DP, dp[i] = fewest jumps to reach i. Time O(n^2), Space O(n). The derivation.
// Pushing forward from each i (rather than pulling) makes the greedy structure visible: dp is
// non-decreasing, so the first i that reaches j always gives the optimum, which is what the level
// argument above exploits.
class SolutionDP {
public:
    int jump(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, INT_MAX);
        dp[0] = 0;
        for (int i = 0; i < n; ++i) {
            if (dp[i] == INT_MAX) continue;
            for (int step = 1; step <= nums[i] && i + step < n; ++step)
                dp[i + step] = min(dp[i + step], dp[i] + 1);
        }
        return dp[n - 1];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().jump(nums) == want);
    assert(SolutionDP().jump(nums) == want);
}
int main() {
    check({2, 3, 1, 1, 4}, 2);            // sample 1
    check({2, 3, 0, 1, 4}, 2);            // sample 2: the greedy must look past index 2, which is a dead end
    check({0}, 0);                        // n = 1, already at the end, and nums[0] == 0 must not matter
    check({1}, 0);
    check({1, 1, 1, 1}, 3);               // forced single steps
    check({5, 1, 1, 1, 1}, 1);            // one jump clears everything
    check({2, 1}, 1);                     // overshooting the end is fine
    check({1, 2, 1, 1, 1}, 3);            // taking the big jump early is not optimal from index 0
    check({3, 2, 1, 1, 4, 4}, 3);         // the furthest first jump lands on a 1; the level view still works
    {   // 10^4 all ones, the stated limit: worst case, n-1 jumps
        int n = 10000;
        vector<int> a(n, 1);
        assert(Solution().jump(a) == n - 1);
    }
    {   // 10^4 with the max step 1000: ceil((n-1)/1000) jumps. Greedy only; the O(n^2) dp would be 10^8.
        int n = 10000;
        vector<int> a(n, 1000);
        assert(Solution().jump(a) == (n - 1 + 999) / 1000);
    }
    {   // dp and greedy must agree on random inputs, at a size the dp can still handle
        mt19937 rng(12345);
        for (int trial = 0; trial < 200; ++trial) {
            int n = 1 + (int)(rng() % 60);
            vector<int> a(n);
            for (int i = 0; i < n; ++i) a[i] = 1 + (int)(rng() % 4);   // >= 1 keeps the end reachable
            check(a, Solution().jump(a));
        }
    }
    puts("jump-game-ii: ok");
}
#endif
