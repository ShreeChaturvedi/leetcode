// count-palindromic-subsequences | LC 2484 | Hard | https://leetcode.com/problems/count-palindromic-subsequences/
// Approaches: 1) fix the middle index, multiply prefix pairs "ab" by suffix pairs "ba", O(100n) <- primary
//             2) same idea with the suffix table materialised, O(100n) time and memory, easier to read
//             3) enumerate all C(n,5) subsequences, kept as the test oracle
// Length is fixed at 5, and a length-5 palindrome is a b c b a. The middle character c is free, so
// the count factorises: (# of "ab" pairs strictly left of the middle) * (# of "ba" pairs strictly
// right of it). Only 10 digits, so there are 100 (a, b) states.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sweep the middle, prefix pair counts forward and suffix pair counts backward.
// Time O(100n), Space O(100n). PRIMARY.
// suf[m][b][a] = number of index pairs x < y with m < x < y and s[x] = b, s[y] = a.
// pre[b][a]    = number of index pairs x < y < m with s[x] = b, s[y] = a  (rolled, no index needed).
// Answer = sum over m of sum over (a, b) of pre[a][b] * suf[m][b][a].
// Every count fits in the mod; the product needs long long. C(1e4, 5) is about 8e17 before the mod,
// so the modular reduction is not optional even for the true total.
class Solution {
public:
    int countPalindromes(string s) {
        const long long MOD = 1000000007LL;
        int n = s.size();
        if (n < 5) return 0;
        vector<int> d(n);
        for (int i = 0; i < n; ++i) d[i] = s[i] - '0';

        // suffix pass: suf[m] holds the pair counts strictly after index m
        vector<array<array<int, 10>, 10>> suf(n);
        array<array<long long, 10>, 10> pair_{};   // running pair counts to the right
        array<long long, 10> cnt{};                // running single-digit counts to the right
        for (int m = n - 1; m >= 0; --m) {
            for (int b = 0; b < 10; ++b)
                for (int a = 0; a < 10; ++a) suf[m][b][a] = (int)pair_[b][a];
            // index m now becomes part of the "right" region for every smaller m: it can be the
            // FIRST element of a pair whose second element is any already-counted digit
            for (int a = 0; a < 10; ++a) pair_[d[m]][a] = (pair_[d[m]][a] + cnt[a]) % MOD;
            cnt[d[m]]++;
        }

        // forward pass: pre[] holds the pair counts strictly before index m
        array<array<long long, 10>, 10> pre{};
        array<long long, 10> left{};
        long long ans = 0;
        for (int m = 0; m < n; ++m) {
            for (int a = 0; a < 10; ++a)
                for (int b = 0; b < 10; ++b)
                    if (pre[a][b] && suf[m][b][a])
                        ans = (ans + pre[a][b] * suf[m][b][a]) % MOD;
            // index m joins the "left" region as the SECOND element of a pair
            for (int a = 0; a < 10; ++a) pre[a][d[m]] = (pre[a][d[m]] + left[a]) % MOD;
            left[d[m]]++;
        }
        return (int)ans;
    }
};

// ===== Approach 2: the same factorisation written as two explicit prefix/suffix tables.
// Time O(100n), Space O(100n). Slower by a constant, but the indices are spelled out.
// pre[i][a][b] = pairs x < y <= i with s[x] = a, s[y] = b.  suf[i][a][b] = pairs i <= x < y.
class SolutionTables {
public:
    int countPalindromes(string s) {
        const long long MOD = 1000000007LL;
        int n = s.size();
        if (n < 5) return 0;
        vector<int> d(n);
        for (int i = 0; i < n; ++i) d[i] = s[i] - '0';
        // pre[i]: pairs entirely within s[0..i]
        vector<array<array<long long, 10>, 10>> pre(n), suf(n);
        vector<array<long long, 10>> cl(n), cr(n);
        for (int i = 0; i < n; ++i) {
            if (i) { pre[i] = pre[i - 1]; cl[i] = cl[i - 1]; }
            for (int a = 0; a < 10; ++a) pre[i][a][d[i]] = (pre[i][a][d[i]] + (i ? cl[i - 1][a] : 0)) % MOD;
            cl[i][d[i]]++;
        }
        for (int i = n - 1; i >= 0; --i) {
            if (i + 1 < n) { suf[i] = suf[i + 1]; cr[i] = cr[i + 1]; }
            for (int a = 0; a < 10; ++a) suf[i][d[i]][a] = (suf[i][d[i]][a] + (i + 1 < n ? cr[i + 1][a] : 0)) % MOD;
            cr[i][d[i]]++;
        }
        long long ans = 0;
        for (int m = 2; m + 2 < n; ++m)                       // the middle needs 2 on each side
            for (int a = 0; a < 10; ++a)
                for (int b = 0; b < 10; ++b)
                    ans = (ans + pre[m - 1][a][b] % MOD * suf[m + 1][b][a]) % MOD;
        return (int)ans;
    }
};

// ===== Approach 3: every 5-subset of indices. Time O(C(n,5) * 5). Oracle only, n <= 14 or so.
class SolutionBrute {
public:
    int countPalindromes(string s) {
        int n = s.size();
        long long ans = 0;
        for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b)
        for (int c = b + 1; c < n; ++c)
        for (int d = c + 1; d < n; ++d)
        for (int e = d + 1; e < n; ++e)
            if (s[a] == s[e] && s[b] == s[d]) ++ans;
        return (int)(ans % 1000000007LL);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto check = [](string s, int want) {
        assert(Solution().countPalindromes(s) == want);
        assert(SolutionTables().countPalindromes(s) == want);
    };
    check("103301", 2);                            // sample 1
    check("0000000", 21);                          // sample 2: C(7,5) = 21, all identical
    check("9999900000", 2);                        // sample 3
    check("1", 0);                                 // shorter than 5
    check("1234", 0);                              // exactly one short
    check("12321", 1);                             // exactly 5 characters and already a palindrome
    check("12345", 0);                             // exactly 5, not a palindrome
    check("00000", 1);
    {   // exhaustive cross-check against the 5-subset oracle on every short string over {0,1}
        for (int n = 5; n <= 13; ++n) {
            mt19937 rng(2484 + n);
            for (int trial = 0; trial < 60; ++trial) {
                string s;
                for (int i = 0; i < n; ++i) s += char('0' + (rng() % 2));
                int want = SolutionBrute().countPalindromes(s);
                assert(Solution().countPalindromes(s) == want);
                assert(SolutionTables().countPalindromes(s) == want);
            }
        }
        // and over the full digit alphabet, where most pairs never line up
        mt19937 rng(2484);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 5 + (int)(rng() % 8);
            string s;
            for (int i = 0; i < n; ++i) s += char('0' + (rng() % 10));
            int want = SolutionBrute().countPalindromes(s);
            assert(Solution().countPalindromes(s) == want);
            assert(SolutionTables().countPalindromes(s) == want);
        }
    }
    {   // n at the stated limit, all identical: the answer is C(10000, 5) mod 1e9+7, which is far
        // past 64-bit before reduction, so this also pins the modular arithmetic down
        const long long MOD = 1000000007LL;
        auto powmod = [&](long long b, long long e) {
            long long r = 1; b %= MOD;
            while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
            return r;
        };
        long long num = 1;
        for (int k = 0; k < 5; ++k) num = num * ((10000 - k) % MOD) % MOD;
        long long denom = 120;
        long long want = num % MOD * powmod(denom, MOD - 2) % MOD;
        string s(10000, '7');
        assert(Solution().countPalindromes(s) == (int)want);
        // mixed large input: the two fast approaches must still agree
        mt19937 rng(1);
        string t;
        for (int i = 0; i < 10000; ++i) t += char('0' + (rng() % 10));
        assert(Solution().countPalindromes(t) == SolutionTables().countPalindromes(t));
    }
    puts("count-palindromic-subsequences: ok");
}
#endif
