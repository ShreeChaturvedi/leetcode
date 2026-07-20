// minimum-number-of-taps-to-open-to-water-a-garden | LC 1326 | Hard | https://leetcode.com/problems/minimum-number-of-taps-to-open-to-water-a-garden/
// Approaches: 1) reduce to jump-game-ii and run the level greedy O(n) <- primary
//             2) interval DP over positions O(sum of interval lengths), kept as the test oracle
// Constraints: 1 <= n <= 1e4, ranges.length == n+1, 0 <= ranges[i] <= 100. The garden is the SEGMENT
// [0, n], not the integer points, so a tap with range 0 covers [i, i] and waters nothing.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: jump-game-ii on the interval array. Time O(n), Space O(n). PRIMARY.
// The reduction, spelled out because it is the whole problem:
//   tap i covers [max(0, i - ranges[i]), min(n, i + ranges[i])]. Clamping matters: the left end can go
//   negative (sample 1 has ranges[0] = 3) and indexing with it is out of bounds.
//   Collapse the taps into reach[l] = the furthest right end among intervals starting at l. Several taps
//   can start at the same l after clamping, and only the longest one is ever useful.
//   Now standing at position p with everything in [0, p] already wet, opening a tap whose interval
//   starts at some l <= p extends the wet region to reach[l]. That is exactly jump-game-ii's
//   "from index i you may move to any index in [i+1, i+nums[i]]" with nums[i] = reach[i] - i, asking for
//   the fewest jumps from 0 to n. Same code as bank/jump-game-ii/solution.cpp: farthest is the best
//   endpoint the current level can see, curEnd closes the level and costs one tap.
// The one thing jump-game-ii does not have: it is promised the end is reachable, and here it may not be.
// The level is stuck exactly when farthest never got past curEnd, which is the -1 case (sample 2).
// Note the loop stops at n-1. Position n is the right edge of the garden and needs no tap of its own.
class Solution {
public:
    int minTaps(int n, vector<int>& ranges) {
        vector<int> reach(n + 1, 0);
        for (int i = 0; i <= n; ++i) {
            int l = max(0, i - ranges[i]), r = min(n, i + ranges[i]);
            reach[l] = max(reach[l], r);
        }
        int taps = 0, curEnd = 0, farthest = 0;
        for (int i = 0; i < n; ++i) {
            farthest = max(farthest, reach[i]);
            if (i == curEnd) {
                if (farthest == curEnd) return -1;   // nothing starting in [0, i] gets past i: a dry gap
                ++taps;
                curEnd = farthest;
            }
        }
        return taps;
    }
};

// ===== Approach 2: DP over positions. Time O(n * maxRange), Space O(n). The oracle.
// dp[x] = fewest taps to wet [0, x]. A tap covering [l, r] lets dp[j] = dp[l] + 1 for EVERY j in (l, r],
// not just j = r: the chain frequently continues from a point in the middle of an interval that is
// nobody's right endpoint. Relaxing only the endpoint is the trap asserted below. With ranges[i] <= 100
// each interval is at most 201 long, so this is about 2e6 steps, fast enough to be a real oracle.
class SolutionDP {
public:
    int minTaps(int n, vector<int>& ranges) {
        const int INF = INT_MAX / 2;
        vector<int> reach(n + 1, 0);
        for (int i = 0; i <= n; ++i)
            reach[max(0, i - ranges[i])] = max(reach[max(0, i - ranges[i])], min(n, i + ranges[i]));
        vector<int> dp(n + 1, INF);
        dp[0] = 0;
        for (int l = 0; l <= n; ++l) {                // ascending l, so dp[l] is settled when read
            if (dp[l] == INF) continue;
            for (int j = l + 1; j <= reach[l]; ++j) dp[j] = min(dp[j], dp[l] + 1);
        }
        return dp[n] >= INF ? -1 : dp[n];
    }
};

// ===== WRONG on purpose: the same DP relaxing only the right endpoint, dp[r] = dp[l] + 1.
// Plausible because "an interval takes you from l to r" is how the greedy is usually described, and the
// intermediate points look redundant. It passes both official samples (1 and -1). It breaks whenever the
// optimal chain has to hand off in the middle of an interval: with n = 7 and
// ranges = [0,0,3,0,0,2,0,0] the taps [0,5] and [3,7] cover the garden with 2, but no interval ends at
// 3, so dp[3] stays infinite and this returns -1.
class SolutionEndpointDPWRONG {
public:
    int minTaps(int n, vector<int>& ranges) {
        const int INF = INT_MAX / 2;
        vector<int> reach(n + 1, 0);
        for (int i = 0; i <= n; ++i)
            reach[max(0, i - ranges[i])] = max(reach[max(0, i - ranges[i])], min(n, i + ranges[i]));
        vector<int> dp(n + 1, INF);
        dp[0] = 0;
        for (int l = 0; l <= n; ++l)
            if (dp[l] != INF) dp[reach[l]] = min(dp[reach[l]], dp[l] + 1);   // endpoint only: the bug
        return dp[n] >= INF ? -1 : dp[n];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, vector<int> ranges, int want) {
    assert(Solution().minTaps(n, ranges) == want);
    assert(SolutionDP().minTaps(n, ranges) == want);
}
int main() {
    check(5, {3, 4, 1, 1, 0, 0}, 1);          // sample 1: tap 1 covers [-3,5], clamped to [0,5]
    check(3, {0, 0, 0, 0}, -1);               // sample 2: every interval is a point, nothing is watered
    check(1, {0, 0}, -1);                     // smallest n, impossible
    check(1, {1, 0}, 1);                      // smallest n, one tap is enough
    check(1, {0, 1}, 1);                      // the only useful tap is the last one, reaching left
    check(7, {1, 2, 1, 0, 2, 1, 0, 1}, 3);    // needs a real chain
    check(8, {0, 0, 2, 0, 0, 0, 2, 0, 0}, 2); // two taps meeting exactly at 4, neither covers alone
    check(2, {1, 0, 1}, 2);                   // taps meet exactly at 1, touching is enough
    check(5, {0, 0, 1, 0, 0, 0}, -1);         // one useful tap in the middle, gaps on both sides
    check(3, {5, 0, 0, 0}, 1);                // range far past both ends, clamping on both sides

    // relaxing only the right endpoint passes both official samples, then fails the mid-interval handoff
    {
        vector<int> a{3, 4, 1, 1, 0, 0}, b{0, 0, 0, 0}, c{0, 0, 3, 0, 0, 2, 0, 0};
        assert(SolutionEndpointDPWRONG().minTaps(5, a) == 1);
        assert(SolutionEndpointDPWRONG().minTaps(3, b) == -1);
        check(7, c, 2);
        assert(SolutionEndpointDPWRONG().minTaps(7, c) == -1);   // wrong, the answer is 2
    }

    {   // randomized agreement between the greedy and the DP, including many impossible gardens
        mt19937 rng(20260727);
        for (int t = 0; t < 600; ++t) {
            int n = 1 + (int)(rng() % 25);
            vector<int> ranges(n + 1);
            for (int& r : ranges) r = (int)(rng() % 4);          // small ranges make -1 common
            check(n, ranges, SolutionDP().minTaps(n, ranges));
        }
    }
    {   // n = 1e4 with every range at the 100 ceiling: ceil(n / 200) taps
        int n = 10000;
        vector<int> ranges(n + 1, 100);
        check(n, ranges, (n + 199) / 200);
    }
    {   // n = 1e4, every tap covers exactly [i-1, i+1]: one tap per two units
        int n = 10000;
        vector<int> ranges(n + 1, 1);
        check(n, ranges, (n + 1) / 2);
    }
    {   // n = 1e4 with a single dry unit in the middle: -1, and the greedy must detect it mid-scan
        int n = 10000;
        vector<int> ranges(n + 1, 100);
        for (int i = 4900; i <= 5100; ++i) ranges[i] = 0;        // nothing can span 4999..5001
        check(n, ranges, -1);
    }
    puts("minimum-number-of-taps-to-open-to-water-a-garden: ok");
}
#endif
