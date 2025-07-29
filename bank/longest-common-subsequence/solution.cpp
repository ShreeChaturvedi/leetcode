// longest-common-subsequence | LC 1143 | Medium | https://leetcode.com/problems/longest-common-subsequence/
// Approaches: 1) 2-D bottom-up DP O(n*m) time O(n*m) space
//             2) two rolling rows O(n*m) time O(min(n,m)) space  <- primary
// C++ only: the recurrence is language-independent; a Python @cache memo version is the same
// table computed lazily.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: two rolling rows. Time O(n*m), Space O(min(n,m)). PRIMARY.
// dp[i][j] = LCS of text1[i..] and text2[j..] only reads row i+1 and the cell to its right,
// so keep just the current row and the next one. Swapping so text2 is the shorter string
// makes the row length min(n, m).
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        if (text1.size() < text2.size()) swap(text1, text2);   // shorter string indexes the row
        int n = text1.size(), m = text2.size();
        vector<int> next(m + 1, 0), cur(m + 1, 0);
        for (int i = n - 1; i >= 0; --i) {
            for (int j = m - 1; j >= 0; --j) {
                if (text1[i] == text2[j]) cur[j] = 1 + next[j + 1];   // consume both characters
                else cur[j] = max(next[j], cur[j + 1]);               // drop one or the other
            }
            swap(cur, next);                                          // cur becomes the "row below"
        }
        return next[0];                                               // the swap left the answer here
    }
};

// ===== Approach 1: full 2-D table. Time O(n*m), Space O(n*m).
// dp[i][j] = LCS length of the first i characters of text1 and the first j of text2.
// Matching characters extend the diagonal; otherwise take the better of dropping one character
// from either string. Row/column 0 are 0 (an empty string shares nothing).
// Keep this one: the table is what you reconstruct the actual subsequence from, and approach 2
// throws that ability away.
class SolutionDP2D {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int n = text1.size(), m = text2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                dp[i][j] = (text1[i - 1] == text2[j - 1])
                             ? dp[i - 1][j - 1] + 1
                             : max(dp[i - 1][j], dp[i][j - 1]);
        return dp[n][m];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& a, const string& b, int want) {
    assert(Solution().longestCommonSubsequence(a, b) == want);
    assert(SolutionDP2D().longestCommonSubsequence(a, b) == want);
    assert(Solution().longestCommonSubsequence(b, a) == want);        // symmetric
    assert(SolutionDP2D().longestCommonSubsequence(b, a) == want);
}
int main() {
    check("abcde", "ace", 3);                    // sample 1
    check("abc", "abc", 3);                      // sample 2: identical
    check("abc", "def", 0);                      // sample 3: nothing in common
    check("a", "a", 1);                          // single character, match
    check("a", "b", 0);                          // single character, no match
    check("abcba", "abcbcba", 5);                // repeated characters
    check("bsbininm", "jmjkbkjkv", 1);           // long-ish, answer is just "b"
    check("oxcpqrsvwf", "shmtulqrypy", 2);       // "qr", not a prefix/suffix
    check("aaaa", "aa", 2);                      // one string is a subsequence of the other
    check("abcdefg", "gfedcba", 1);              // reversed: greedy prefix matching would fail
    {                                            // 1000 x 1000, the stated limit: 1e6 cells.
        string a(1000, 'a'), b(1000, 'a');       // O(2^n) recursion without memo dies here.
        assert(Solution().longestCommonSubsequence(a, b) == 1000);
        for (int i = 0; i < 1000; ++i) { a[i] = 'a' + (i % 26); b[i] = 'a' + ((i * 7) % 26); }
        int got = Solution().longestCommonSubsequence(a, b);
        assert(got == SolutionDP2D().longestCommonSubsequence(a, b));
        assert(got > 0 && got <= 1000);
    }
    puts("longest-common-subsequence: ok");
}
#endif
