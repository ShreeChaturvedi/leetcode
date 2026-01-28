// beautiful-arrangement | LC 526 | Medium | https://leetcode.com/problems/beautiful-arrangement/
// Approaches: 1) backtracking over positions with a used-mask, prune per position  <- primary
//             2) bitmask DP over subsets, O(2^n * n)
//             3) enumerate all n! permutations (ground truth, only usable up to n ~ 8)
// n <= 15, so 2^n subsets is 32768 states and either fast approach is trivially in budget. What
// makes backtracking fast is that position i only ever tries the divisors/multiples of i, so the
// branching factor collapses long before n! is reached.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: backtracking. Fill positions 1..n in order; at position i try every unused
// value v with v % i == 0 or i % v == 0. Time O(k) where k is the number of partial arrangements
// (far below n!), Space O(n) recursion. PRIMARY.
class Solution {
public:
    int countArrangement(int n) {
        n_ = n;
        used_ = 0;
        return dfs(1);
    }

private:
    int n_ = 0;
    int used_ = 0;

    int dfs(int pos) {
        if (pos > n_) return 1;
        int total = 0;
        for (int v = 1; v <= n_; ++v) {
            if (used_ >> (v - 1) & 1) continue;
            if (v % pos && pos % v) continue;
            used_ ^= 1 << (v - 1);
            total += dfs(pos + 1);
            used_ ^= 1 << (v - 1);
        }
        return total;
    }
};

// ===== Approach 2: bitmask DP. dp[mask] = arrangements of the first popcount(mask) positions using
// exactly the values in mask. The position is implied by popcount, so no second dimension is
// needed. Time O(2^n * n), Space O(2^n).
class SolutionBitmaskDP {
public:
    int countArrangement(int n) {
        vector<int> dp(1 << n, 0);
        dp[0] = 1;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (!dp[mask]) continue;
            int pos = __builtin_popcount(mask) + 1;
            if (pos > n) continue;
            for (int v = 1; v <= n; ++v) {
                if (mask >> (v - 1) & 1) continue;
                if (v % pos && pos % v) continue;
                dp[mask | 1 << (v - 1)] += dp[mask];
            }
        }
        return dp[(1 << n) - 1];
    }
};

// ===== Approach 3: brute force over all n! permutations. Ground truth for the tests. Time O(n! * n).
class SolutionBrute {
public:
    int countArrangement(int n) {
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 1);
        int total = 0;
        do {
            bool ok = true;
            for (int i = 1; i <= n && ok; ++i)
                if (perm[i - 1] % i && i % perm[i - 1]) ok = false;
            total += ok;
        } while (next_permutation(perm.begin(), perm.end()));
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // samples
    assert(Solution().countArrangement(2) == 2);
    assert(Solution().countArrangement(1) == 1);
    assert(SolutionBitmaskDP().countArrangement(2) == 2);
    assert(SolutionBitmaskDP().countArrangement(1) == 1);

    // n = 1 is the stated lower bound and the only arrangement is [1]
    assert(SolutionBrute().countArrangement(1) == 1);

    // agree with exhaustive enumeration for every n it can reach
    for (int n = 1; n <= 8; ++n) {
        int want = SolutionBrute().countArrangement(n);
        assert(Solution().countArrangement(n) == want);
        assert(SolutionBitmaskDP().countArrangement(n) == want);
    }

    // the two fast approaches must agree all the way to the stated limit n = 15
    for (int n = 9; n <= 15; ++n)
        assert(Solution().countArrangement(n) == SolutionBitmaskDP().countArrangement(n));

    // n = 15, the stated upper bound, must actually terminate quickly
    assert(Solution().countArrangement(15) > 0);

    puts("beautiful-arrangement: ok");
}
#endif
