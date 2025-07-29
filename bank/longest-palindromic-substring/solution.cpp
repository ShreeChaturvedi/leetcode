// longest-palindromic-substring | LC 5 | Medium | https://leetcode.com/problems/longest-palindromic-substring/
// Approaches: 1) dp table O(n^2)  2) expand around center O(n^2) time O(1) space  <- primary
//             3) Manacher O(n), the theoretical answer
// C++ only: substring indexing is the whole problem, and it reads the same in every language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: expand around center. Time O(n^2), Space O(1). PRIMARY.
// A palindrome is defined by its center, and there are 2n-1 of them: n single characters plus
// n-1 gaps between characters. Miss the even centers and "cbbd" returns "b" instead of "bb".
// Beats the dp table on space and is what to write in an interview.
class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size();
        if (n == 0) return "";
        int start = 0, len = 1;
        auto expand = [&](int l, int r) {
            while (l >= 0 && r < n && s[l] == s[r]) { --l; ++r; }
            if (r - l - 1 > len) { len = r - l - 1; start = l + 1; }   // l,r overshot by one
        };
        for (int i = 0; i < n; ++i) {
            expand(i, i);                          // odd length center
            expand(i, i + 1);                      // even length center
        }
        return s.substr(start, len);
    }
};

// ===== Approach 1: dp table. Time O(n^2), Space O(n^2). The derivation.
// dp[i][j] = "s[i..j] is a palindrome" = s[i]==s[j] && dp[i+1][j-1]. Fill by increasing length
// so the inner range is already known. Same time as expanding, n^2 more memory.
class SolutionDP {
public:
    string longestPalindrome(string s) {
        int n = s.size();
        if (n == 0) return "";
        vector<vector<char>> dp(n, vector<char>(n, 0));
        int start = 0, len = 1;
        for (int i = 0; i < n; ++i) dp[i][i] = 1;
        for (int L = 2; L <= n; ++L)
            for (int i = 0; i + L - 1 < n; ++i) {
                int j = i + L - 1;
                dp[i][j] = s[i] == s[j] && (L == 2 || dp[i + 1][j - 1]);
                if (dp[i][j] && L > len) { len = L; start = i; }
            }
        return s.substr(start, len);
    }
};

// ===== Approach 3: Manacher. Time O(n), Space O(n).
// Interleave with '#' so every palindrome becomes odd length, then reuse the mirror radius
// p[2*center - i] inside the current right boundary instead of re-expanding from scratch.
// The '^' and '$' sentinels never match anything, which kills the bounds checks.
class SolutionManacher {
public:
    string longestPalindrome(string s) {
        if (s.empty()) return "";
        string t = "^";
        for (char c : s) { t += '#'; t += c; }
        t += "#$";
        int n = t.size();
        vector<int> p(n, 0);
        int center = 0, right = 0;
        for (int i = 1; i < n - 1; ++i) {
            if (i < right) p[i] = min(right - i, p[2 * center - i]);
            while (t[i + p[i] + 1] == t[i - p[i] - 1]) ++p[i];
            if (i + p[i] > right) { center = i; right = i + p[i]; }
        }
        int best = 0, bestI = 0;
        for (int i = 1; i < n - 1; ++i) if (p[i] > best) { best = p[i]; bestI = i; }
        return s.substr((bestI - best) / 2, best);   // p[i] is exactly the length in the original
    }
};

#ifndef LEETCODE_SUBMIT
static bool isPal(const string& x) {
    return equal(x.begin(), x.begin() + x.size() / 2, x.rbegin());
}
// Several answers can be equally long ("babad" -> "bab" or "aba"), so check the properties the
// judge checks: right length, actually a palindrome, actually a substring of s.
static void check(const string& s, int wantLen) {
    for (const string& got : {Solution().longestPalindrome(s),
                              SolutionDP().longestPalindrome(s),
                              SolutionManacher().longestPalindrome(s)}) {
        assert((int)got.size() == wantLen);
        assert(isPal(got));
        assert(s.find(got) != string::npos);
    }
}
int main() {
    check("babad", 3);                             // sample 1: "bab" or "aba"
    check("cbbd", 2);                              // sample 2: even center, "bb"
    check("a", 1);                                 // single character
    check("ac", 1);                                // no palindrome longer than one
    check("aaaa", 4);                              // all same
    check("abacdfgdcaba", 3);                      // decoy: the reverse-substring hack fails here
    check("Aa", 1);                                // case sensitive: 'A' != 'a'
    check("forgeeksskeegfor", 10);                 // "geeksskeeg"
    check("abb", 2);
    {                                              // n at the stated limit, whole string is the answer
        string s(1000, 'a');
        check(s, 1000);
    }
    {                                              // 1000 chars, no palindrome past length 1
        string s;
        for (int i = 0; i < 1000; ++i) s += char('a' + i % 26);
        check(s, 1);
    }
    {                                              // randomized cross-check of the three approaches
        mt19937 rng(17);
        for (int t = 0; t < 400; ++t) {
            int n = rng() % 12 + 1;
            string s;
            for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
            int want = 1;                          // O(n^3) reference
            for (int i = 0; i < n; ++i)
                for (int j = i; j < n; ++j) {
                    string sub = s.substr(i, j - i + 1);
                    if (isPal(sub)) want = max(want, (int)sub.size());
                }
            check(s, want);
        }
    }
    puts("longest-palindromic-substring: ok");
}
#endif
