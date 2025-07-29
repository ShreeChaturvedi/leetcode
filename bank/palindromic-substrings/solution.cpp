// palindromic-substrings | LC 647 | Medium | https://leetcode.com/problems/palindromic-substrings/
// Approaches: 1) dp table O(n^2)  2) expand around center O(n^2) time O(1) space  <- primary
// C++ only: identical logic in any language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: expand around center. Time O(n^2), Space O(1). PRIMARY.
// Same machinery as Longest Palindromic Substring, but instead of keeping the longest you count
// every successful expansion: each step outward from a center is one more distinct palindromic
// substring. 2n-1 centers, n odd and n-1 even. Substrings are counted by position, so the two
// "a"s in "aa" are two different answers even though the text is the same.
class Solution {
public:
    int countSubstrings(string s) {
        int n = s.size(), total = 0;
        for (int c = 0; c < 2 * n - 1; ++c) {
            int l = c / 2, r = l + (c & 1);        // even c: odd-length center, odd c: gap
            while (l >= 0 && r < n && s[l] == s[r]) { --l; ++r; ++total; }
        }
        return total;
    }
};

// ===== Approach 1: dp table. Time O(n^2), Space O(n^2). The derivation.
// dp[i][j] = s[i..j] is a palindrome; count the trues.
class SolutionDP {
public:
    int countSubstrings(string s) {
        int n = s.size();
        if (n == 0) return 0;
        vector<vector<char>> dp(n, vector<char>(n, 0));
        int total = n;                             // every single character
        for (int i = 0; i < n; ++i) dp[i][i] = 1;
        for (int L = 2; L <= n; ++L)
            for (int i = 0; i + L - 1 < n; ++i) {
                int j = i + L - 1;
                dp[i][j] = s[i] == s[j] && (L == 2 || dp[i + 1][j - 1]);
                total += dp[i][j];
            }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().countSubstrings(s) == want);
    assert(SolutionDP().countSubstrings(s) == want);
}
int main() {
    check("abc", 3);                               // sample 1: "a", "b", "c"
    check("aaa", 6);                               // sample 2: 3 singles, 2 doubles, 1 triple
    check("a", 1);                                 // single character
    check("aba", 4);                               // a, b, a, aba
    check("abba", 6);                              // a, b, b, a, bb, abba
    check("abcba", 7);                             // 5 singles + "bcb" + "abcba"
    check("Aa", 2);                                // case sensitive
    {                                              // n at the stated limit, every substring counts
        string s(1000, 'a');
        check(s, 1000 * 1001 / 2);                 // 500500
    }
    {                                              // 1000 chars, only the singles are palindromes
        string s;
        for (int i = 0; i < 1000; ++i) s += char('a' + i % 26);
        check(s, 1000);
    }
    {                                              // randomized cross-check against an O(n^3) count
        mt19937 rng(23);
        for (int t = 0; t < 400; ++t) {
            int n = rng() % 12 + 1;
            string s;
            for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
            int want = 0;
            for (int i = 0; i < n; ++i)
                for (int j = i; j < n; ++j) {
                    string sub = s.substr(i, j - i + 1);
                    if (equal(sub.begin(), sub.begin() + sub.size() / 2, sub.rbegin())) ++want;
                }
            check(s, want);
        }
    }
    puts("palindromic-substrings: ok");
}
#endif
