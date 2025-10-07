// partition-equal-subset-sum | LC 416 | Medium | https://leetcode.com/problems/partition-equal-subset-sum/
// Approaches: 1) 0/1 knapsack, 1-D reachable-sums DP O(n*sum)  <- primary  2) bitset shift, O(n*sum/64)
//             3) exhaustive subset search, O(2^n) (the thing the DP replaces)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: subset-sum DP over reachable totals. Time O(n * sum/2), Space O(sum/2). PRIMARY.
// "Two equal halves" reduces to "is sum/2 reachable by some subset", because the complement of any
// such subset sums to the other half automatically. Odd total is an instant no.
// dp[t] = t is reachable. The inner loop runs DOWNWARD: each item is 0/1, and ascending order would
// let dp[t - v] already include v and reuse it (that is the unbounded-knapsack recurrence).
// Bounds: n <= 200, nums[i] <= 100, so sum <= 20000 and half <= 10000. 200 * 10000 = 2e6 steps.
class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2) return false;                       // cannot split an odd total
        int half = total / 2;
        vector<char> dp(half + 1, 0);
        dp[0] = 1;                                         // the empty subset
        for (int v : nums) {
            for (int t = half; t >= v; --t)                // descending: use each item at most once
                if (dp[t - v]) dp[t] = 1;
            if (dp[half]) return true;                     // early exit, common on easy instances
        }
        return dp[half];
    }
};

// ===== Approach 2: the same DP as a bitset. Time O(n * sum/64), Space O(sum).
// bit t of the mask means "t is reachable". Adding an item is one shift and one OR, so the whole
// row of 10001 states updates in ~157 machine words. Same algorithm, 64x fewer operations, and it
// also removes the descending-loop trap because the shift reads the old mask, not a half-updated one.
// The bitset width must be a compile-time constant, hence the 20000/2 + 1 bound from the constraints.
class SolutionBitset {
public:
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2) return false;
        bitset<10001> reach;                               // sum <= 200*100 = 20000, half <= 10000
        reach[0] = 1;
        for (int v : nums) reach |= reach << v;
        return reach[total / 2];
    }
};

// ===== Approach 3: exhaustive search with memo-free pruning. Time O(2^n), Space O(n). The derivation.
// Pick or skip each item and see if the target hits 0. Correct, and hopeless past n ~ 30, which is
// exactly why the DP collapses "which items did I pick" down to "which totals are reachable".
class SolutionBrute {
public:
    bool canPartition(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total % 2) return false;
        sort(nums.rbegin(), nums.rend());                  // big items first prunes far sooner
        return go(nums, 0, total / 2);
    }

private:
    static bool go(const vector<int>& nums, size_t i, int need) {
        if (need == 0) return true;
        if (need < 0 || i == nums.size()) return false;
        return go(nums, i + 1, need - nums[i]) || go(nums, i + 1, need);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, bool want, bool brute = true) {
    auto a = nums, b = nums, c = nums;
    assert(Solution().canPartition(a) == want);
    assert(SolutionBitset().canPartition(b) == want);
    if (brute) assert(SolutionBrute().canPartition(c) == want);
}
int main() {
    check({1, 5, 11, 5}, true);                        // sample 1: [1,5,5] and [11]
    check({1, 2, 3, 5}, false);                        // sample 2: total 11 is odd
    check({1}, false);                                 // single element, total is odd
    check({2}, false);                                 // single element, even total, still no split
    check({1, 1}, true);                               // smallest yes
    check({100, 100}, true);                           // all same
    check({1, 2, 5}, false);                           // total 8 is even but 4 is unreachable. This
                                                       // is the ascending-inner-loop trap: running
                                                       // the loop up, dp[4] would reuse the 2 twice
                                                       // and wrongly report true
    check({2, 2, 3, 5}, false);                        // even total 12, 6 is unreachable
    check({1, 2, 3, 4, 5, 6, 7}, true);                // total 28, half 14 = 7+6+1
    check({3, 3, 3, 4, 5}, true);                      // total 18, half 9 = 3+3+3 or 4+5
    check({23, 13, 11, 7, 6, 5, 5}, true);             // total 70, half 35 = 23+7+5
    check({1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, false);   // 11 ones, odd total
    {                                                  // stress at the constraint limit: 200 * 100
        vector<int> a(200, 100);                       // total 20000, half 10000 = 100 items
        check(a, true, false);
    }
    {                                                  // stress: even total, genuinely not splittable
        vector<int> a(100, 3);                         // 100 threes plus a 2, total 302, half 151
        a.push_back(2);                                // 151 is not 3k and 151-2 = 149 is not 3k
        check(a, false, false);                        // exponential search would never finish
    }
    {                                                  // stress: half sits at the very top of the range
        vector<int> a(200, 100);
        a[0] = 99;                                     // total 19999 is odd
        check(a, false, false);
    }
    puts("partition-equal-subset-sum: ok");
}
#endif
