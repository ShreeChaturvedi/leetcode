// sum-of-total-strength-of-wizards | LC 2281 | Hard |
// https://leetcode.com/problems/sum-of-total-strength-of-wizards/
// Approaches: 1) monotonic stack for each element's min-range + prefix-of-prefix sums, O(n)  <- primary
//             2) brute over all O(n^2) subarrays with a running min and sum, the oracle
// 1 <= n <= 1e5, strength[i] in [1, 1e9], answer modulo 1e9+7. n is never 0.
//
// Derivation. Attribute every subarray to the element that is its minimum, so the answer splits as
// sum over i of strength[i] * (sum of subarray-sums over all subarrays whose min is strength[i]).
// Ties would double count, so break them asymmetrically: element i owns subarrays whose left
// neighbours are all STRICTLY GREATER and whose right neighbours are all greater-or-equal-free, i.e.
//   L = 1 + (last j < i with strength[j] <  strength[i]),   R = -1 + (first j > i with strength[j] <= strength[i]).
// Each subarray then has exactly one owner (the last occurrence of its minimum).
//
// With P[t] = strength[0..t) summed (P[0] = 0), the subarray [j..k] sums to P[k+1] - P[j], so
//   sum over L<=j<=i<=k<=R of (P[k+1] - P[j])
//     = (i - L + 1) * sum_{u=i+1}^{R+1} P[u]  -  (R - i + 1) * sum_{u=L}^{i} P[u].
// Both inner sums are ranges of P, so keep SP[t] = P[0] + ... + P[t-1], a prefix sum OF the prefix
// sums, and each is one subtraction. SP needs n+2 entries because the first range reaches P[R+1]
// with R = n-1, i.e. SP[n+1].
//
// Everything is done mod 1e9+7 and the subtraction of two residues can go negative, so every
// difference is renormalised with +MOD before use. Products stay under 1e18: (n * MOD) ~ 1e14 for
// the count-times-sum terms, and strength[i] * term ~ 1e9 * 1e9 = 1e18, both inside int64.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: monotonic stacks + prefix-of-prefix sums. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    int totalStrength(vector<int>& strength) {
        const long long MOD = 1000000007LL;
        int n = (int)strength.size();

        vector<long long> P(n + 1, 0), SP(n + 2, 0);
        for (int i = 0; i < n; ++i) P[i + 1] = (P[i] + strength[i]) % MOD;
        for (int t = 0; t <= n; ++t) SP[t + 1] = (SP[t] + P[t]) % MOD;

        vector<int> L(n), R(n);
        vector<int> st;
        st.reserve(n);
        for (int i = 0; i < n; ++i) {                       // previous STRICTLY smaller
            while (!st.empty() && strength[st.back()] >= strength[i]) st.pop_back();
            L[i] = st.empty() ? 0 : st.back() + 1;
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; --i) {                  // next smaller OR EQUAL
            while (!st.empty() && strength[st.back()] > strength[i]) st.pop_back();
            R[i] = st.empty() ? n - 1 : st.back() - 1;
            st.push_back(i);
        }

        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            long long rightSum = ((SP[R[i] + 2] - SP[i + 1]) % MOD + MOD) % MOD;  // P[i+1..R+1]
            long long leftSum  = ((SP[i + 1] - SP[L[i]])     % MOD + MOD) % MOD;  // P[L..i]
            long long cntLeft  = i - L[i] + 1;              // choices for the start j
            long long cntRight = R[i] - i + 1;              // choices for the end k
            long long term = ((cntLeft * rightSum - cntRight * leftSum) % MOD + MOD) % MOD;
            ans = (ans + strength[i] % MOD * term) % MOD;
        }
        return (int)ans;
    }
};

// ===== Approach 2: every subarray, running min and running sum. Time O(n^2), Space O(1).
// The definition transcribed. TLEs at n = 1e5 but it is the oracle for the randomized checks below,
// which is the only way to be confident in the index bookkeeping above.
class SolutionBrute {
public:
    int totalStrength(vector<int>& strength) {
        const long long MOD = 1000000007LL;
        int n = (int)strength.size();
        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            long long sum = 0;
            int mn = INT_MAX;
            for (int j = i; j < n; ++j) {
                sum = (sum + strength[j]) % MOD;
                mn = min(mn, strength[j]);
                ans = (ans + (long long)mn * sum) % MOD;
            }
        }
        return (int)ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{1,3,1,2}; assert(Solution().totalStrength(a) == 44); }     // sample 1
    { vector<int> a{5,4,6};   assert(Solution().totalStrength(a) == 213); }    // sample 2

    // single element: min * sum = x * x.
    { vector<int> a{7};       assert(Solution().totalStrength(a) == 49); }

    // all equal, where the tie-breaking has to attribute each subarray exactly once.
    // [2,2]: 2*2 + 2*2 + 2*4 = 16.
    { vector<int> a{2,2};     assert(Solution().totalStrength(a) == 16); }
    { vector<int> a{3,3,3,3}; assert(Solution().totalStrength(a) == SolutionBrute().totalStrength(a)); }

    // monotone in both directions: the two degenerate shapes for the stacks (one never pops, the
    // other pops everything).
    { vector<int> a{1,2,3,4,5}; assert(Solution().totalStrength(a) == SolutionBrute().totalStrength(a)); }
    { vector<int> a{5,4,3,2,1}; assert(Solution().totalStrength(a) == SolutionBrute().totalStrength(a)); }

    // randomized cross-check against the O(n^2) oracle. Tiny alphabet first so equal minima and
    // long plateaus dominate, which is where the >= / > asymmetry either holds up or does not.
    {
        mt19937 rng(2281);
        for (int t = 0; t < 3000; ++t) {
            int n = (int)(rng() % 10) + 1;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 3) + 1;
            vector<int> b = a;
            assert(Solution().totalStrength(a) == SolutionBrute().totalStrength(b));
        }
        // ... then values at the top of the range, so the modular reduction and the int64 products
        // are exercised rather than staying in small-number territory.
        for (int t = 0; t < 1500; ++t) {
            int n = (int)(rng() % 12) + 1;
            vector<int> a(n);
            for (int& x : a) x = 1000000000 - (int)(rng() % 5);
            vector<int> b = a;
            assert(Solution().totalStrength(a) == SolutionBrute().totalStrength(b));
        }
        // ... and a mixed range, wide enough that the stacks see real structure.
        for (int t = 0; t < 1500; ++t) {
            int n = (int)(rng() % 40) + 1;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 1000000000) + 1;
            vector<int> b = a;
            assert(Solution().totalStrength(a) == SolutionBrute().totalStrength(b));
        }
    }

    // n at the stated limit with values at the stated limit. Confirms O(n) and that nothing
    // overflows on the largest legal input; the brute force is not run here.
    {
        vector<int> a(100000, 1000000000);
        int r = Solution().totalStrength(a);
        assert(r >= 0 && r < 1000000007);
        // Closed form for a constant array c: every subarray [j..k] contributes c * c * (k-j+1),
        // so the total is c^2 * sum over lengths len of len * (n-len+1).
        const long long MOD = 1000000007LL;
        long long n = 100000, c = 1000000000 % MOD, want = 0;
        for (long long len = 1; len <= n; ++len) want = (want + len % MOD * ((n - len + 1) % MOD)) % MOD;
        want = want % MOD * (c * c % MOD) % MOD;
        assert(r == (int)want);
    }
    // ... and a large sorted-descending input, the worst case for stack churn.
    {
        vector<int> a(100000);
        for (int i = 0; i < 100000; ++i) a[i] = 100000 - i;
        int r = Solution().totalStrength(a);
        assert(r >= 0 && r < 1000000007);
    }

    puts("sum-of-total-strength-of-wizards: ok");
}
#endif
