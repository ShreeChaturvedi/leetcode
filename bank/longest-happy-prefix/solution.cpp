// longest-happy-prefix | LC 1392 | Hard | https://leetcode.com/problems/longest-happy-prefix/
// Approaches: 1) KMP failure function, answer is pi[n-1] O(n) <- primary
//             2) rolling hash mod 2^61-1 with a random base O(n)
//             3) brute force substring compare O(n^2), kept as the test oracle
// Constraints: 1 <= n <= 1e5, lowercase only. "Excluding itself" means the border must be proper.
// C++ only: no language-specific idea here, the failure function is the whole answer.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: KMP prefix function. Time O(n), Space O(n). PRIMARY.
// pi[i] = length of the longest PROPER border of the prefix s[0..i] (a border is a string that is both
// a proper prefix and a proper suffix of it). The whole point: s[0..n-1] is the whole string, so
// pi[n-1] is by definition the longest proper prefix of s that is also a suffix of s, which is the
// answer verbatim. No scan over pi, no comparison of candidates, just the last cell.
// The inner while is the standard fallback: if s[i] cannot extend the border of length k, the next
// candidate border length is pi[k-1], because every border of a border is itself a border. Total work
// is amortized O(n) since k rises by at most 1 per step and the while only lowers it.
class Solution {
public:
    string longestPrefix(string s) {
        int n = s.size();
        vector<int> pi(n, 0);
        for (int i = 1; i < n; ++i) {
            int k = pi[i - 1];
            while (k > 0 && s[i] != s[k]) k = pi[k - 1];
            if (s[i] == s[k]) ++k;
            pi[i] = k;
        }
        return s.substr(0, pi[n - 1]);
    }
};

// ===== Approach 2: rolling hash, Mersenne prime 2^61-1, base drawn at runtime. Time O(n), Space O(1).
// Grow the prefix hash forward and the suffix hash backward one character at a time and keep the last
// length where they agree. Why this is collision-safe HERE and not just "probably fine":
//   - The modulus p = 2^61-1 is prime, so F_p is a field and the hash is the polynomial
//     H(B) = sum s[i] * B^(L-1-i) evaluated at B.
//   - Two distinct strings of length L give distinct polynomials, so their difference is a nonzero
//     polynomial of degree < L and has at most L-1 roots in F_p. For a base B drawn uniformly at
//     random, P[collision] <= L/p.
//   - We test at most n-1 lengths, so a union bound gives (n-1)*n/p <= 1e10/2.3e18 ~ 4e-9.
//   - The base MUST be drawn at run time. A hard-coded base, and especially the popular
//     "unsigned long long, overflow as the modulus" variant, is defeated by a precomputed
//     Thue-Morse anti-hash string, which is exactly the kind of test LeetCode accumulates.
// Character values are +1 so that a leading 'a' (which would hash to 0) still contributes.
class SolutionHash {
public:
    string longestPrefix(string s) {
        int n = s.size();
        static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
        unsigned long long B = 131 + rng() % (M - 262);   // any base in [131, M-131)
        unsigned long long pref = 0, suf = 0, pw = 1;
        int best = 0;
        for (int len = 1; len < n; ++len) {
            pref = add(mul(pref, B), s[len - 1] - 'a' + 1);          // append on the right
            suf = add(suf, mul(s[n - len] - 'a' + 1, pw));           // prepend on the left, pw = B^(len-1)
            pw = mul(pw, B);
            if (pref == suf) best = len;
        }
        return s.substr(0, best);
    }
private:
    static const unsigned long long M = (1ULL << 61) - 1;
    static unsigned long long add(unsigned long long a, unsigned long long b) {
        unsigned long long r = a + b;
        return r >= M ? r - M : r;
    }
    static unsigned long long mul(unsigned long long a, unsigned long long b) {
        __uint128_t c = (__uint128_t)a * b;
        unsigned long long lo = (unsigned long long)(c & M), hi = (unsigned long long)(c >> 61);
        unsigned long long r = lo + hi;
        return r >= M ? r - M : r;
    }
};

// ===== Approach 3: compare substrings directly, longest first. Time O(n^2), Space O(n). The oracle.
class SolutionBrute {
public:
    string longestPrefix(string s) {
        int n = s.size();
        for (int len = n - 1; len >= 1; --len)
            if (s.compare(0, len, s, n - len, len) == 0) return s.substr(0, len);
        return "";
    }
};

// ===== WRONG on purpose: max over the whole pi array instead of pi[n-1].
// Tempting because pi is "the border lengths" and taking the max looks safer than trusting one cell.
// It answers a different question: the longest border of ANY prefix, not of the whole string. It
// passes both official samples ("level" -> pi maxes at the last cell, "ababab" likewise), so the
// samples do not separate it; the assert below uses "aaab", whose pi is [0,1,2,0].
class SolutionMaxPiWRONG {
public:
    string longestPrefix(string s) {
        int n = s.size();
        vector<int> pi(n, 0);
        for (int i = 1; i < n; ++i) {
            int k = pi[i - 1];
            while (k > 0 && s[i] != s[k]) k = pi[k - 1];
            if (s[i] == s[k]) ++k;
            pi[i] = k;
        }
        return s.substr(0, *max_element(pi.begin(), pi.end()));
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, const string& want) {
    assert(Solution().longestPrefix(s) == want);
    assert(SolutionHash().longestPrefix(s) == want);
    assert(SolutionBrute().longestPrefix(s) == want);
}
int main() {
    check("level", "l");                    // sample 1
    check("ababab", "abab");                // sample 2: prefix and suffix are allowed to overlap
    check("a", "");                         // n = 1, the only prefix is the string itself, so none is proper
    check("aa", "a");
    check("abcdefg", "");                   // no border at all
    check("aaaa", "aaa");                   // maximal overlap
    check("aabaaab", "aab");                // pi ends at 3 although it peaks higher earlier
    check("aaab", "");                      // the case that kills the max-over-pi version
    check("abcabcabcabc", "abcabcabc");

    // The naive "max over pi" passes both official samples, then breaks on "aaab".
    assert(SolutionMaxPiWRONG().longestPrefix("level") == "l");
    assert(SolutionMaxPiWRONG().longestPrefix("ababab") == "abab");
    assert(SolutionMaxPiWRONG().longestPrefix("aaab") == "aa");   // wrong, the answer is ""

    {   // randomized agreement against the O(n^2) oracle, over a 2-letter alphabet so borders are common
        mt19937 rng(20260727);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + (int)(rng() % 40);
            string s(n, 'a');
            for (char& c : s) c = 'a' + (char)(rng() % 2);
            check(s, SolutionBrute().longestPrefix(s));
        }
    }
    {   // 1e5, the stated limit: all 'a' gives the longest possible answer, n-1
        string s(100000, 'a');
        assert((int)Solution().longestPrefix(s).size() == 99999);
        assert((int)SolutionHash().longestPrefix(s).size() == 99999);
    }
    {   // 1e5 of "ab": the border is everything but the last two characters. O(n^2) would not finish.
        string s;
        for (int i = 0; i < 50000; ++i) s += "ab";
        assert((int)Solution().longestPrefix(s).size() == 99998);
        assert((int)SolutionHash().longestPrefix(s).size() == 99998);
    }
    {   // 1e5 with no border: a long run of 'a' with one 'b' planted at the front kills every suffix
        string s(100000, 'a');
        s[0] = 'b';
        assert(Solution().longestPrefix(s).empty());
        assert(SolutionHash().longestPrefix(s).empty());
    }
    puts("longest-happy-prefix: ok");
}
#endif
