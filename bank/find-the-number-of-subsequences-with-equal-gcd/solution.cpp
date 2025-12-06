// find-the-number-of-subsequences-with-equal-gcd | LC 3336 | Hard | https://leetcode.com/problems/find-the-number-of-subsequences-with-equal-gcd/
// Approaches: 1) enumerate all 3^n assignments (reference)  2) DP over the pair of running gcds <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: DP on (gcd of seq1, gcd of seq2). Time O(n * V^2), Space O(V^2) with
// V = 200 = max value. PRIMARY.
// Each index has exactly three fates: unused, in seq1, or in seq2, which is where 3^n comes from.
// The only thing the future cares about is the pair of running gcds, and a gcd of a subset of
// nums is always <= 200, so the state space collapses from 3^n to 201*201.
// dp[a][b] = number of assignments of the prefix giving gcd(seq1) = a and gcd(seq2) = b, with 0
// standing for "still empty" (gcd(0, x) = x makes the empty case fall out of the same formula, no
// special branch). Answer: sum of dp[g][g] for g >= 1, which excludes the empty subsequences that
// g = 0 would let in. Pairs are ordered: nums = [1,1,1,1] gives 50, and (seq1, seq2) swapped counts
// twice, which is exactly what the samples show.
// 201*201 gcds are precomputed once; recomputing them inside the loop is 8*10^6 Euclid runs.
class Solution {
public:
    int subsequencePairCount(vector<int>& nums) {
        const int MOD = 1'000'000'007;
        int V = 0;
        for (int x : nums) V = max(V, x);
        const int M = V + 1;                              // states 0..V

        vector<vector<int>> g(M, vector<int>(M));
        for (int a = 0; a < M; ++a)
            for (int b = 0; b < M; ++b) g[a][b] = (int)std::gcd(a, b);

        vector<vector<int>> dp(M, vector<int>(M, 0));
        dp[0][0] = 1;                                     // both subsequences empty
        for (int x : nums) {
            vector<vector<int>> nxt = dp;                 // fate 1: index unused
            for (int a = 0; a < M; ++a) {
                const auto& row = dp[a];
                for (int b = 0; b < M; ++b) {
                    int v = row[b];
                    if (!v) continue;
                    int& s1 = nxt[g[a][x]][b];            // fate 2: goes into seq1
                    s1 = (s1 + v) % MOD;
                    int& s2 = nxt[a][g[b][x]];            // fate 3: goes into seq2
                    s2 = (s2 + v) % MOD;
                }
            }
            dp = std::move(nxt);
        }
        long long ans = 0;
        for (int t = 1; t < M; ++t) ans += dp[t][t];      // both non-empty and equal
        return (int)(ans % MOD);
    }
};

// ===== Approach 1: try all 3^n assignments. Time O(3^n * n). Only for n <= 12, kept as the
// definition of the answer and used as the reference the DP is checked against.
class SolutionBrute {
public:
    int subsequencePairCount(vector<int>& nums) {
        const int MOD = 1'000'000'007;
        int n = nums.size();
        long long total = 1;
        for (int i = 0; i < n; ++i) total *= 3;
        long long cnt = 0;
        for (long long mask = 0; mask < total; ++mask) {
            long long m = mask;
            int g1 = 0, g2 = 0;
            for (int i = 0; i < n; ++i, m /= 3) {
                int t = m % 3;
                if (t == 1) g1 = (int)std::gcd(g1, nums[i]);
                else if (t == 2) g2 = (int)std::gcd(g2, nums[i]);
            }
            if (g1 && g1 == g2) ++cnt;
        }
        return (int)(cnt % MOD);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().subsequencePairCount(nums) == want);
    assert(SolutionBrute().subsequencePairCount(nums) == want);
}
int main() {
    check({1, 2, 3, 4}, 10);                              // sample 1
    check({10, 20, 30}, 2);                               // sample 2: the shared gcd is 10, not 1
    check({1, 1, 1, 1}, 50);                              // sample 3: ordered pairs, counted twice
    check({5}, 0);                                        // one element cannot fill two subsequences
    check({7, 7}, 2);                                     // ([7],[7]) in both orders
    check({2, 3}, 0);                                     // coprime pair, no equal gcd possible
    check({200, 200, 200}, 12);                           // values at the stated maximum
    {                                                     // random cross-check against 3^n
        mt19937 rng(3336);
        for (int t = 0; t < 60; ++t) {
            int n = 1 + rng() % 8;
            vector<int> a(n);
            for (int& x : a) x = 1 + rng() % 12;          // small values -> many shared divisors
            assert(Solution().subsequencePairCount(a) == SolutionBrute().subsequencePairCount(a));
        }
        for (int t = 0; t < 20; ++t) {                    // larger values, sparser gcd structure
            int n = 1 + rng() % 7;
            vector<int> a(n);
            for (int& x : a) x = 1 + rng() % 200;
            assert(Solution().subsequencePairCount(a) == SolutionBrute().subsequencePairCount(a));
        }
    }
    {                                                     // n and values both at the limit
        vector<int> a(200);
        mt19937 rng(11);
        for (int& x : a) x = 1 + rng() % 200;
        int got = Solution().subsequencePairCount(a);
        assert(got >= 0 && got < 1000000007);             // mostly a timing check: must not blow up
    }
    {                                                     // 200 copies of 1: answer is (3^200 - 2^201 + 1) mod p
        vector<int> a(200, 1);
        const long long MOD = 1000000007;
        auto pw = [&](long long b, long long e) {
            long long r = 1;
            for (; e; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD;
            return r;
        };
        // every assignment works except those leaving seq1 or seq2 empty (inclusion-exclusion)
        long long want = ((pw(3, 200) - 2 * pw(2, 200) % MOD + 1) % MOD + MOD) % MOD;
        assert(Solution().subsequencePairCount(a) == (int)want);
    }
    puts("find-the-number-of-subsequences-with-equal-gcd: ok");
}
#endif
