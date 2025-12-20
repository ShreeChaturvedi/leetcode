// shortest-palindrome | LC 214 | Hard | https://leetcode.com/problems/shortest-palindrome/
// Approaches: 1) KMP failure function on s + sep + reverse(s), O(n)  <- primary
//             2) double rolling hash, forward vs reverse prefix hash, O(n)
//             3) brute: longest palindromic prefix by direct check, O(n^2), the oracle
// 0 <= n <= 5*10^4 (the EMPTY string is a legal input and must return ""), lowercase letters only.
//
// The reduction: characters may only be added in FRONT, so the result is rev(s[k..n)) + s for some
// k, and that is a palindrome exactly when s[0..k) is a palindrome. Minimising what you add means
// maximising k, so the whole problem is "find the longest palindromic PREFIX of s".
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: KMP failure function. Time O(n), Space O(n). PRIMARY.
// s[0..k) is a palindrome iff it is both a prefix of s and a suffix of reverse(s). The longest
// string that is simultaneously a prefix and a suffix of a string is exactly what the KMP failure
// function computes, so build t = s + sep + reverse(s) and read off pi.back().
// The separator is load-bearing: without it, on s = "aaa" the border of "aaaaaa" is 5, longer than
// |s|, and the answer comes out garbage. sep must be a character that cannot appear in s, and the
// constraint says lowercase letters only, so '#' is safe.
class Solution {
public:
    string shortestPalindrome(string s) {
        int n = (int)s.size();
        if (n == 0) return "";
        string t = s + '#' + string(s.rbegin(), s.rend());
        vector<int> pi(t.size(), 0);
        for (size_t i = 1; i < t.size(); ++i) {
            int j = pi[i - 1];
            while (j > 0 && t[i] != t[j]) j = pi[j - 1];
            if (t[i] == t[j]) ++j;
            pi[i] = j;
        }
        int k = pi.back();                                   // longest palindromic prefix length
        return string(s.rbegin(), s.rbegin() + (n - k)) + s; // rev of the tail, then s
    }
};

// ===== Approach 2: double rolling hash. Time O(n), Space O(1).
// Extend one character at a time keeping two hashes of s[0..i]: `f` read left to right and `r` read
// right to left. They agree exactly when the prefix is a palindrome (up to collision). Two
// independent moduli make a collision on n <= 5e4 prefixes negligible. Constant space, but it is a
// probabilistic answer, which is why KMP is primary.
class SolutionHash {
public:
    string shortestPalindrome(string s) {
        const long long M1 = 1000000007LL, M2 = 998244353LL, B1 = 131, B2 = 137;
        long long f1 = 0, f2 = 0, r1 = 0, r2 = 0, p1 = 1, p2 = 1;
        int n = (int)s.size(), best = 0;
        for (int i = 0; i < n; ++i) {
            long long c = s[i] - 'a' + 1;                    // +1 so 'a' is not a zero digit
            f1 = (f1 * B1 + c) % M1;  f2 = (f2 * B2 + c) % M2;   // append on the right
            r1 = (r1 + p1 * c) % M1;  r2 = (r2 + p2 * c) % M2;   // append on the left
            p1 = p1 * B1 % M1;        p2 = p2 * B2 % M2;
            if (f1 == r1 && f2 == r2) best = i + 1;
        }
        return string(s.rbegin(), s.rbegin() + (n - best)) + s;
    }
};

// ===== Approach 3: check each prefix directly. Time O(n^2), Space O(1).
// Longest first, stop at the first palindrome. This is the derivation with no cleverness and the
// oracle the random tests below compare against; 5e4 makes it TLE on the judge.
class SolutionBrute {
public:
    string shortestPalindrome(string s) {
        int n = (int)s.size();
        for (int k = n; k >= 1; --k) {
            bool pal = true;
            for (int a = 0, b = k - 1; a < b && pal; ++a, --b) if (s[a] != s[b]) pal = false;
            if (pal) return string(s.rbegin(), s.rbegin() + (n - k)) + s;
        }
        return string(s.rbegin(), s.rend()) + s;             // n == 0, or no palindromic prefix
    }
};

#ifndef LEETCODE_SUBMIT
static bool isPal(const string& x) { return equal(x.begin(), x.begin() + x.size() / 2, x.rbegin()); }

int main() {
    assert(Solution().shortestPalindrome("aacecaaa") == "aaacecaaa");   // sample 1
    assert(Solution().shortestPalindrome("abcd") == "dcbabcd");         // sample 2

    // empty input is inside the stated range.
    assert(Solution().shortestPalindrome("") == "");
    assert(SolutionHash().shortestPalindrome("") == "");
    assert(SolutionBrute().shortestPalindrome("") == "");

    // single character, and an already-complete palindrome: nothing to add.
    assert(Solution().shortestPalindrome("a") == "a");
    assert(Solution().shortestPalindrome("aba") == "aba");
    assert(Solution().shortestPalindrome("abba") == "abba");

    // all identical: the whole string is already a palindrome.
    assert(Solution().shortestPalindrome("aaaa") == "aaaa");
    // the input that breaks KMP with no separator: the border of "aaa"+"aaa" would be 5 > |s|.
    assert(Solution().shortestPalindrome("aaa") == "aaa");
    assert(Solution().shortestPalindrome("aa") == "aa");

    // a palindromic prefix strictly inside the string, so the tail is what gets mirrored.
    assert(Solution().shortestPalindrome("abab") == "babab");
    // worst case for k: no palindromic prefix beyond one character.
    assert(Solution().shortestPalindrome("abcdef") == "fedcbabcdef");

    // randomized cross-check of both O(n) methods against the brute oracle, plus an independent
    // check that the output really is a palindrome ending in s and is no longer than 2n-1.
    {
        mt19937 rng(214);
        for (int t = 0; t < 4000; ++t) {
            int n = (int)(rng() % 12);
            string s;
            for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
            string want = SolutionBrute().shortestPalindrome(s);
            string got = Solution().shortestPalindrome(s);
            assert(got == want);
            assert(SolutionHash().shortestPalindrome(s) == want);
            assert(isPal(got));
            assert(got.size() >= s.size() && got.compare(got.size() - s.size(), s.size(), s) == 0);
            assert(n == 0 || got.size() <= 2 * s.size() - 1);
        }
    }

    // n at the stated limit, both extremes. Quadratic behaviour would show here.
    {
        string s(50000, 'a');
        assert(Solution().shortestPalindrome(s) == s);        // already a palindrome, add nothing
        assert(SolutionHash().shortestPalindrome(s) == s);
    }
    {
        string s;
        for (int i = 0; i < 25000; ++i) s += "ab";            // (ab)^25000
        // The longest palindromic prefix here is the odd-length one, s[0..49998] = "abab...aba",
        // not "a": dropping the final 'b' leaves a palindrome. Only one character is added.
        string want = "b" + s;
        assert(Solution().shortestPalindrome(s) == want);
        assert(SolutionHash().shortestPalindrome(s) == want);
        assert(isPal(want));
    }
    {
        string s = "a" + string(49999, 'b');                  // every prefix of length >= 2 is 'a'..'b'
        string want = string(49999, 'b') + s;                 // so k = 1 and the whole tail mirrors
        assert(Solution().shortestPalindrome(s) == want);
        assert(SolutionHash().shortestPalindrome(s) == want);
        assert(isPal(want));
    }

    puts("shortest-palindrome: ok");
}
#endif
