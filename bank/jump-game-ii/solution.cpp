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
