// target-sum | LC 494 | Medium | https://leetcode.com/problems/target-sum/
// Approaches: 1) reduce to subset-sum, 1D counting DP. O(n*S) time, O(S) space  <- primary
//             2) rolling DP over every reachable running sum. O(n*S) time, O(S) space
//             3) enumerate all 2^n sign assignments. O(2^n), the definition and the oracle
//
// The reduction: let P be the numbers given '+' and N those given '-'. Then P - N = target and
// P + N = S, so P = (S + target) / 2. Counting sign assignments becomes counting subsets that
// sum to P, which is one 1D array instead of a table over signed sums. The guards matter as
// much as the DP: S + target must be non-negative and even, or no assignment exists at all.
//
// ZEROS. nums[i] may be 0, and "+0" and "-0" are two different expressions, so every zero
// doubles the count. The subset DP gets this for free: processing a 0 runs dp[j] += dp[j - 0],
// which doubles every entry. Any code that special-cases or skips zeros loses those.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: subset-sum count. Time O(n*S), Space O(S). PRIMARY.
// S <= 1000 by the constraints, so the array is at most 1001 wide and the answer is at most
// 2^20 = 1048576, both comfortably inside int.
class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int S = accumulate(nums.begin(), nums.end(), 0);
        // target beyond +-S is unreachable, and an odd S+target cannot be split into P and N.
        if (target > S || target < -S || ((S + target) & 1)) return 0;
        int P = (S + target) / 2;
        vector<int> dp(P + 1, 0);
        dp[0] = 1;                                          // the empty subset sums to 0
        for (int v : nums)
            for (int j = P; j >= v; --j)                    // descending: each number used once
                dp[j] += dp[j - v];                         // v == 0 makes this dp[j] += dp[j]
        return dp[P];
    }
};

// ===== Approach 2: DP over signed running sums, no reduction. Time O(n*S), Space O(S).
// ways[s + S] = number of prefixes evaluating to s. Kept because it is the version you write
// before spotting the subset-sum identity, and because it needs no parity or range guard: an
// impossible target simply lands on a zero cell.
class SolutionRunningSum {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int S = accumulate(nums.begin(), nums.end(), 0);
        if (target > S || target < -S) return 0;            // would index out of the array
        vector<int> ways(2 * S + 1, 0);
        ways[S] = 1;                                        // running sum 0, offset by S
        for (int v : nums) {
            vector<int> next(2 * S + 1, 0);
            for (int i = 0; i <= 2 * S; ++i) {
                if (!ways[i]) continue;
                next[i + v] += ways[i];                     // i+v <= 2S since v <= S - |i-S|
                next[i - v] += ways[i];
            }
            ways.swap(next);
        }
        return ways[target + S];
    }
};

// ===== Approach 3: enumerate all 2^n sign assignments. Time O(n * 2^n), Space O(1).
// n <= 20 so this is at most 20 million operations and would actually pass. Used here as the
// oracle the two DPs are checked against.
class SolutionBrute {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = (int)nums.size(), count = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int s = 0;
            for (int i = 0; i < n; ++i) s += (mask >> i & 1) ? nums[i] : -nums[i];
            if (s == target) ++count;
        }
        return count;
    }
};

#ifndef LEETCODE_SUBMIT
static void all3(vector<int> nums, int target, int want) {
    assert(Solution().findTargetSumWays(nums, target) == want);
    assert(SolutionRunningSum().findTargetSumWays(nums, target) == want);
    assert(SolutionBrute().findTargetSumWays(nums, target) == want);
}

int main() {
    // Samples.
    all3({1, 1, 1, 1, 1}, 3, 5);
    all3({1}, 1, 1);

    // Single element, both signs and an unreachable target.
    all3({1}, -1, 1);
    all3({1}, 2, 0);
    all3({1}, 0, 0);                                        // S+target = 1, odd
    // n = 1 with the largest allowed value.
    all3({1000}, 1000, 1);
    all3({1000}, -1000, 1);

    // Zeros. A lone zero has two expressions, +0 and -0. The classic LeetCode case with eight
    // zeros multiplies the single way to make 1 by 2^8 = 256.
    all3({0}, 0, 2);
    all3({0, 0}, 0, 4);
    all3({0, 0, 0, 0, 0, 0, 0, 0, 1}, 1, 256);
    all3({0, 0, 1, 1}, 0, 8);                               // 2 sign choices * 4 zero choices
    all3({0}, 1, 0);
    // All zeros: every one of the 2^20 assignments hits 0, and nothing else is reachable.
    { vector<int> z(20, 0);
      assert(Solution().findTargetSumWays(z, 0) == 1048576);
      assert(SolutionRunningSum().findTargetSumWays(z, 0) == 1048576);
      assert(Solution().findTargetSumWays(z, 1) == 0);
      assert(SolutionRunningSum().findTargetSumWays(z, 1) == 0); }

    // Parity: S = 3 and target = 0 makes S+target odd, so the answer is 0 without any DP work.
    all3({1, 2}, 0, 0);
    all3({1, 2}, 1, 1);
    all3({1, 2}, 3, 1);
    // Negative target beyond -S, and positive beyond S.
    all3({100}, -200, 0);
    all3({1, 2, 3}, -1000, 0);
    all3({1, 2, 3}, 1000, 0);

    // Randomized cross-check against exhaustive enumeration, including arrays seeded with
    // zeros and duplicates.
    { mt19937 rng(494);
      for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 12;
        vector<int> a(n);
        int budget = 60;
        for (int& x : a) { x = (rng() % 4 == 0) ? 0 : (int)(rng() % (budget / n + 2)); }
        int S = accumulate(a.begin(), a.end(), 0);
        int target = (int)(rng() % (2 * S + 3)) - S - 1;
        int want = SolutionBrute().findTargetSumWays(a, target);
        assert(Solution().findTargetSumWays(a, target) == want);
        assert(SolutionRunningSum().findTargetSumWays(a, target) == want);
      } }

    // Stated limits: n = 20 with sum exactly 1000. target = 0 means picking 10 of the 20 fifties
    // for '+', so the answer is C(20,10) = 184756. target = +-1000 pins the single all-one-sign
    // assignment at the extreme of the DP range.
    { vector<int> a(20, 50);
      all3(a, 0, 184756);
      all3(a, 1000, 1);
      all3(a, -1000, 1);
      all3(a, 100, 167960);                                 // C(20,11)
      all3(a, 25, 0); }                                     // not a multiple of 50

    // Lopsided at the limit: one big number and nineteen small ones, sum still 1000.
    { vector<int> a(20, 1);
      a[0] = 981;
      all3(a, 981 - 19, 1);
      all3(a, 1000, 1);
      assert(Solution().findTargetSumWays(a, 0) == SolutionBrute().findTargetSumWays(a, 0)); }

    puts("target-sum: ok");
}
#endif
