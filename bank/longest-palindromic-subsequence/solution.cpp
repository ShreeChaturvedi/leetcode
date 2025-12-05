// longest-palindromic-subsequence | LC 516 | Medium | https://leetcode.com/problems/longest-palindromic-subsequence/
// Approaches: 1) interval DP over (i, j), O(n^2) space  2) same recurrence rolled to two rows, O(n) space  <- primary
//             3) LCS(s, reverse(s)), the one-liner reduction
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: interval DP rolled to two rows. Time O(n^2), Space O(n). PRIMARY.
// dp[i][j] = LPS length inside s[i..j]. s[i] == s[j] adds both ends to the best of the
// inner window, otherwise drop one end: max(dp[i+1][j], dp[i][j-1]).
// Sweeping i downward means row i only ever reads row i+1, so two rows suffice. Note the
// order inside the row: cur[j-1] is row i (already written this pass) and prev[j] is row i+1.
class Solution {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<int> prev(n, 0), cur(n, 0);
        for (int i = n - 1; i >= 0; --i) {
            cur.assign(n, 0);
            cur[i] = 1;                                    // single character
            for (int j = i + 1; j < n; ++j)
                cur[j] = (s[i] == s[j]) ? prev[j - 1] + 2
                                        : max(prev[j], cur[j - 1]);
            swap(prev, cur);
        }
        return prev[n - 1];                                // dp[0][n-1] after the last swap
    }
};

// ===== Approach 1: full interval DP table. Time O(n^2), Space O(n^2). Kept for the derivation.
// Same recurrence written out; 1000x1000 ints is 4 MB, which still fits, but the rolled
// version above is the one to submit.
class SolutionTable {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; --i) {
            dp[i][i] = 1;
            for (int j = i + 1; j < n; ++j)
                dp[i][j] = (s[i] == s[j]) ? dp[i + 1][j - 1] + 2
                                          : max(dp[i + 1][j], dp[i][j - 1]);
        }
        return dp[0][n - 1];
    }
};

// ===== Approach 3: LPS(s) == LCS(s, reverse(s)). Time O(n^2), Space O(n).
// True because any common subsequence of s and its reverse reads the same both ways.
// Worth knowing as the reduction, but it is the same cost with an extra layer of reasoning.
class SolutionLCS {
public:
    int longestPalindromeSubseq(string s) {
        string t(s.rbegin(), s.rend());
        int n = s.size();
        vector<int> prev(n + 1, 0), cur(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j)
                cur[j] = (s[i - 1] == t[j - 1]) ? prev[j - 1] + 1
                                                : max(prev[j], cur[j - 1]);
            swap(prev, cur);
        }
        return prev[n];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string &s, int want) {
    assert(Solution().longestPalindromeSubseq(s) == want);
    assert(SolutionTable().longestPalindromeSubseq(s) == want);
    assert(SolutionLCS().longestPalindromeSubseq(s) == want);
}

int main() {
    check("bbbab", 4);          // sample 1: "bbbb"
    check("cbbd", 2);           // sample 2: "bb"
    check("a", 1);              // n == 1
    check("abcde", 1);          // all distinct: any single character
    check("aaaaaa", 6);         // all same: the whole string
    check("agbdba", 5);         // "abdba", the answer is not a substring
    check("racecar", 7);        // already a palindrome
    // n at the stated limit, alternating: "abab...ab" of length 1000 has LPS 999
    { string s;
      for (int i = 0; i < 1000; ++i) s += (i % 2 ? 'b' : 'a');
      assert(Solution().longestPalindromeSubseq(s) == 999);
      assert(SolutionTable().longestPalindromeSubseq(s) == 999); }
    // n at the limit, all one character
    { string s(1000, 'z');
      assert(Solution().longestPalindromeSubseq(s) == 1000); }
    // random small strings: the rolled version must match the full table and the LCS form
    { mt19937 rng(516);
      for (int trial = 0; trial < 200; ++trial) {
          int n = 1 + rng() % 14;
          string s;
          for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
          int a = Solution().longestPalindromeSubseq(s);
          assert(a == SolutionTable().longestPalindromeSubseq(s));
          assert(a == SolutionLCS().longestPalindromeSubseq(s));
      } }
    puts("longest-palindromic-subsequence: ok");
}
#endif
