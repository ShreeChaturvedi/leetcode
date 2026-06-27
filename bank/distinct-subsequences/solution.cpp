// distinct-subsequences | LC 115 | Hard | https://leetcode.com/problems/distinct-subsequences/
// Approaches: 1) 1-D DP over t, scanned right to left  <- primary
//             2) the same recurrence as a full 2-D table, kept for the derivation
//             3) the same 1-D loop scanned left to right, which is the classic bug
//
// dp[j] after processing a prefix of s = number of ways that prefix spells t[0..j-1].
// Adding one character c of s: every way of spelling t[0..j-2] can be extended by this c when
// t[j-1] == c, so dp[j] += dp[j-1]. dp[j-1] must still be the value from BEFORE this character,
// which is why j runs downward; running it upward lets one character of s be consumed twice.
//
// Sizes. The statement only promises "the answer fits on a 32-bit signed integer". It says nothing
// about the table, and the table really does overflow: for s = "a"*60, t = "b" + "a"*30 the answer
// is 0 while one cell holds C(60,30) = 1.18e17. That is harmless, and provably so. Every cell that
// feeds the answer is <= the answer, because dp is monotone along the recurrence
// (dp[i][j] >= dp[i+1][j] and dp[i][j] >= dp[i+1][j+1]), so a cell above INT_MAX can only feed
// cells that are themselves above INT_MAX and never reaches dp[0][0]. The oversized cells are
// still computed though, so the accumulator has to be an UNSIGNED type: signed overflow is UB,
// unsigned wraparound is defined and the garbage never propagates into the result.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: rolling 1-D DP over t. Time O(|s|*|t|), Space O(|t|). PRIMARY.
class Solution {
public:
    int numDistinct(string s, string t) {
        int m = t.size();
        vector<unsigned long long> dp(m + 1, 0);
        dp[0] = 1;                       // the empty target is spelled exactly one way
        for (char c : s)
            for (int j = m; j >= 1; --j) // downward: dp[j-1] must be the previous row's value
                if (t[j - 1] == c) dp[j] += dp[j - 1];
        return (int)dp[m];
    }
};

// ===== Approach 2: the full 2-D table, suffix form. Time O(|s|*|t|), Space O(|s|*|t|).
// dp[i][j] = ways to spell t[j..] out of s[i..]. Either skip s[i], or, when the characters match,
// also consume it. Kept because the 1-D version is just this table with one row alive, and the
// overflow argument above is easiest to see here.
class SolutionTable {
public:
    int numDistinct(string s, string t) {
        int n = s.size(), m = t.size();
        vector<vector<unsigned long long>> dp(n + 1, vector<unsigned long long>(m + 1, 0));
        for (int i = 0; i <= n; ++i) dp[i][m] = 1;   // t exhausted: one way (take nothing more)
        for (int i = n - 1; i >= 0; --i)
            for (int j = m - 1; j >= 0; --j)
                dp[i][j] = dp[i + 1][j] + (s[i] == t[j] ? dp[i + 1][j + 1] : 0ull);
        return (int)dp[0][0];
    }
};

// ===== Approach 3: same loop, ascending j. WRONG, and sample 1 already catches it.
// s = "rabbbit", t = "rabbit" returns 6 instead of 3, because dp[j-1] has already absorbed the
// current character of s by the time dp[j] reads it, so one 'b' gets reused as two.
class SolutionAscendingWRONG {
public:
    int numDistinct(string s, string t) {
        int m = t.size();
        vector<unsigned long long> dp(m + 1, 0);
        dp[0] = 1;
        for (char c : s)
            for (int j = 1; j <= m; ++j)
                if (t[j - 1] == c) dp[j] += dp[j - 1];
        return (int)dp[m];
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // Sample 1. Also the case that exposes the ascending-order bug, so no extra input is needed.
    assert(Solution().numDistinct("rabbbit", "rabbit") == 3);
    assert(SolutionTable().numDistinct("rabbbit", "rabbit") == 3);
    assert(SolutionAscendingWRONG().numDistinct("rabbbit", "rabbit") == 6);

    // Sample 2. Note this one does NOT separate the buggy version.
    assert(Solution().numDistinct("babgbag", "bag") == 5);
    assert(SolutionTable().numDistinct("babgbag", "bag") == 5);
    assert(SolutionAscendingWRONG().numDistinct("babgbag", "bag") == 5);

    // Degenerate shapes. t longer than s, t equal to s, t absent from s, single characters.
    assert(Solution().numDistinct("a", "aa") == 0);
    assert(Solution().numDistinct("abc", "abc") == 1);
    assert(Solution().numDistinct("abc", "acb") == 0);   // order matters, it is a subsequence
    assert(Solution().numDistinct("a", "a") == 1);
    assert(Solution().numDistinct("a", "b") == 0);
    assert(SolutionTable().numDistinct("a", "aa") == 0);
    assert(SolutionTable().numDistinct("abc", "acb") == 0);

    // Table overflow, case A: the answer is 0 but C(60,30) = 1.18e17 sits in the table.
    { string s(60, 'a'), t = "b" + string(30, 'a');
      assert(Solution().numDistinct(s, t) == 0);
      assert(SolutionTable().numDistinct(s, t) == 0); }

    // Table overflow, case B: nonzero answer with an enormous unreachable cell. The 'c' must map
    // to the one 'c' in s, and then all 30 trailing 'a's must be used, so the answer is exactly 1,
    // while the cell counting "a"*30 inside all 90 a's is C(90,30) ~ 6e23 and wraps a u64.
    { string s = string(60, 'a') + "c" + string(30, 'a'), t = "c" + string(30, 'a');
      assert(Solution().numDistinct(s, t) == 1);
      assert(SolutionTable().numDistinct(s, t) == 1); }

    // Answers that are large but legal: C(1000,999) = 1000, and C(31,1)-style small binomials.
    assert(Solution().numDistinct(string(1000, 'a'), string(999, 'a')) == 1000);
    assert(Solution().numDistinct(string(1000, 'a'), string(1000, 'a')) == 1);
    assert(Solution().numDistinct("aaaaa", "aa") == 10);      // C(5,2)

    // n at the stated limit: 1000 x 1000 is 1e6 cells, the whole point of the 1-D form.
    { string s(1000, 'a'), t(1000, 'a'); t[999] = 'b';
      assert(Solution().numDistinct(s, t) == 0);
      assert(SolutionTable().numDistinct(s, t) == 0); }

    // Cross-check the two correct forms on random small inputs.
    { mt19937 rng(20260727);
      for (int trial = 0; trial < 2000; ++trial) {
          string s, t;
          int n = 1 + (int)(rng() % 10), m = 1 + (int)(rng() % 4);
          for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
          for (int i = 0; i < m; ++i) t += char('a' + rng() % 3);
          assert(Solution().numDistinct(s, t) == SolutionTable().numDistinct(s, t));
      } }

    puts("distinct-subsequences: ok");
}
#endif
