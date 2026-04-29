// concatenate-non-zero-digits-and-multiply-by-sum-ii | LC 3756 | Medium
// https://leetcode.com/problems/concatenate-non-zero-digits-and-multiply-by-sum-ii/
// Approaches: 1) compress out the zeros, prefix value mod 1e9+7 + prefix digit sum, O(m + q) <- primary
//             2) O(total query length) recompute per query, the reference the tests diff against
// Sibling: bank/concatenate-non-zero-digits-and-multiply-by-sum-i/ (LC 3754). There n <= 10^9, so
// x fit in a long long and you just built it. Here m <= 10^5, so x can be a hundred-thousand-digit
// number and there are up to 10^5 queries: x only ever exists modulo 10^9+7, and every query has
// to be O(1). That single bound change is the whole difference between the two problems.
//
// Two observations do all the work:
//   - Deleting the zeros is a fixed relabelling of the string, independent of the query. Compress
//     s once into the array d of its non-zero digits, and precompute cnt[i] = how many non-zero
//     digits sit in s[0..i-1]. A query [l, r] then becomes the compressed range [cnt[l], cnt[r+1]).
//   - "sum of the digits of x" needs no compressed array at all: the zeros contribute 0, so it is
//     just the sum of every digit in s[l..r], a plain prefix sum.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: prefix concatenation mod p, prefix digit sum, O(1) per query.
// Time O(m + q), Space O(m). PRIMARY.
// P[k] = the number formed by the first k non-zero digits, mod p, built by P[k+1] = P[k]*10 + d[k].
// The compressed substring d[a..b) as a number is then P[b] - P[a] * 10^(b-a), which is exactly
// "chop off the prefix that was shifted up out of the way".
// The `+ p` is mandatory and it is the bug this problem is built to catch: P[b] and P[a]*10^(b-a)
// are each already reduced mod p, so their difference is genuinely negative about half the time
// once the string is longer than 9 digits, and C++ % keeps the sign. None of the three official
// examples triggers it (their x values are small enough to be exact, or start at a = 0 where the
// subtrahend is zero), so this passes every sample and fails the judge. See SolutionNoWrapWRONG.
// Sizes: sum <= 9 * 10^5, x < p < 2^30, so x * sum < 9 * 10^14 and long long is enough. sum is
// never reduced mod p because it cannot reach it.
class Solution {
public:
    vector<int> sumAndMultiply(string s, vector<vector<int>>& queries) {
        const long long p = 1'000'000'007;
        int m = s.size();

        vector<int> cnt(m + 1, 0);               // non-zero digits in s[0..i-1]
        vector<long long> dsum(m + 1, 0);        // sum of ALL digits in s[0..i-1]; zeros add 0
        vector<long long> P(1, 0), pw(1, 1);     // P over the compressed digits, pw[k] = 10^k mod p
        P.reserve(m + 1); pw.reserve(m + 1);
        for (int i = 0; i < m; ++i) {
            int v = s[i] - '0';
            cnt[i + 1] = cnt[i] + (v != 0);
            dsum[i + 1] = dsum[i] + v;
            if (v) {
                P.push_back((P.back() * 10 + v) % p);
                pw.push_back(pw.back() * 10 % p);
            }
        }

        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            int l = q[0], r = q[1];
            int a = cnt[l], b = cnt[r + 1];      // compressed range [a, b)
            if (a == b) { ans.push_back(0); continue; }   // no non-zero digits: x = 0, sum = 0
            long long x = (P[b] - P[a] * pw[b - a] % p + p) % p;
            long long sum = dsum[r + 1] - dsum[l];
            ans.push_back(int(x * sum % p));
        }
        return ans;
    }
};

// ===== Approach 2: rebuild x mod p from scratch for each query. Time O(sum of query lengths),
// Space O(1) beyond the output.
// Worst case 10^5 queries of length 10^5 is 10^10 digit steps, so this is a reference for the
// tests rather than a submission. It is also the direct transcription of the statement, which is
// what makes it trustworthy as the thing to diff against.
class SolutionBrute {
public:
    vector<int> sumAndMultiply(string s, vector<vector<int>>& queries) {
        const long long p = 1'000'000'007;
        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            long long x = 0, sum = 0;
            for (int i = q[0]; i <= q[1]; ++i) {
                int v = s[i] - '0';
                if (!v) continue;
                x = (x * 10 + v) % p;
                sum += v;
            }
            ans.push_back(int(x * sum % p));
        }
        return ans;
    }
};

// ===== WRONG on purpose: identical to approach 1 except the difference is not lifted back into
// [0, p). Accepts all three official examples and returns negative numbers on the judge.
class SolutionNoWrapWRONG {
public:
    vector<int> sumAndMultiply(string s, vector<vector<int>>& queries) {
        const long long p = 1'000'000'007;
        int m = s.size();
        vector<int> cnt(m + 1, 0);
        vector<long long> dsum(m + 1, 0), P(1, 0), pw(1, 1);
        for (int i = 0; i < m; ++i) {
            int v = s[i] - '0';
            cnt[i + 1] = cnt[i] + (v != 0);
            dsum[i + 1] = dsum[i] + v;
            if (v) { P.push_back((P.back() * 10 + v) % p); pw.push_back(pw.back() * 10 % p); }
        }
        vector<int> ans;
        for (const auto& q : queries) {
            int a = cnt[q[0]], b = cnt[q[1] + 1];
            if (a == b) { ans.push_back(0); continue; }
            long long x = (P[b] - P[a] * pw[b - a] % p) % p;      // no `+ p`
            ans.push_back(int(x * (dsum[q[1] + 1] - dsum[q[0]]) % p));
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> both(const string& s, vector<vector<int>> q) {
    vector<int> a = Solution().sumAndMultiply(s, q);
    assert(SolutionBrute().sumAndMultiply(s, q) == a);
    return a;
}
int main() {
    assert((both("10203004", {{0, 7}, {1, 3}, {4, 6}}) == vector<int>{12340, 4, 9}));      // sample 1
    assert((both("1000", {{0, 3}, {1, 1}}) == vector<int>{1, 0}));                        // sample 2
    assert((both("9876543210", {{0, 9}}) == vector<int>{444444137}));                     // sample 3

    assert((both("0", {{0, 0}}) == vector<int>{0}));            // m = 1, the only digit is a zero
    assert((both("7", {{0, 0}}) == vector<int>{49}));           // m = 1, single non-zero: 7 * 7
    assert((both("00000", {{0, 4}, {2, 2}}) == vector<int>{0, 0}));   // all zeros, x = 0
    // leading and trailing zeros are dropped, not shifted: "0450" -> x = 45, sum = 9
    assert((both("0450", {{0, 3}}) == vector<int>{45 * 9}));
    // the same query asked twice must not be affected by the first (no mutable state)
    assert((both("10203004", {{0, 7}, {0, 7}}) == vector<int>{12340, 12340}));

    {   // SEPARATING CASE for the missing `+ p`. s = twelve 9s, query [1, 9] takes nine 9s:
        // x = 999999999, sum = 81, x*sum = 80999999919, and 80999999919 mod (1e9+7) = 999999359.
        // The unwrapped version computes P[10] - P[1]*10^9 = 999999936 - 999999944 = -8 and
        // returns -648. No official example reaches a negative difference.
        string s(12, '9');
        assert((both(s, {{1, 9}}) == vector<int>{999999359}));
        vector<vector<int>> q{{1, 9}};
        assert((SolutionNoWrapWRONG().sumAndMultiply(s, q) == vector<int>{-648}));
    }

    {   // randomized differential check against the reference. Heavy on zeros so the compressed
        // mapping and the empty-range branch get exercised, and long enough that the prefix
        // difference goes negative constantly.
        mt19937 rng(3756);
        for (int t = 0; t < 200; ++t) {
            int m = 1 + rng() % 60;
            string s;
            for (int i = 0; i < m; ++i) s += char('0' + (rng() % 3 ? rng() % 10 : 0));
            vector<vector<int>> q;
            for (int l = 0; l < m; ++l) for (int r = l; r < m; ++r) q.push_back({l, r});
            both(s, q);                            // every substring, both implementations
        }
    }
    {   // m and q both at the stated limit of 10^5. The per-query work must be O(1); the reference
        // is not run here because it would be 10^10 digit steps.
        const int m = 100000, nq = 100000;
        mt19937 rng(11);
        string s;
        for (int i = 0; i < m; ++i) s += char('0' + rng() % 10);
        vector<vector<int>> q;
        q.reserve(nq);
        for (int i = 0; i < nq; ++i) {
            int l = rng() % m, r = rng() % m;
            if (l > r) swap(l, r);
            q.push_back({l, r});
        }
        vector<int> got = Solution().sumAndMultiply(s, q);
        assert((int)got.size() == nq);
        for (int v : got) assert(v >= 0 && v < 1000000007);     // never negative, always reduced
        // spot-check the widest query against the reference
        vector<vector<int>> one{{0, m - 1}};
        assert(Solution().sumAndMultiply(s, one) == SolutionBrute().sumAndMultiply(s, one));
    }
    {   // maximum digit sum: 10^5 nines gives sum = 900000, so x * sum is about 9 * 10^14 and
        // needs the 64-bit multiply. Cross-checked against the reference.
        string s(100000, '9');
        vector<vector<int>> q{{0, 99999}};
        assert(Solution().sumAndMultiply(s, q) == SolutionBrute().sumAndMultiply(s, q));
    }
    puts("concatenate-non-zero-digits-and-multiply-by-sum-ii: ok");
}
#endif
