// edit-distance | LC 72 | Medium | https://leetcode.com/problems/edit-distance/
// Approaches: 1) top-down memo  2) full DP table O(mn) space  <- primary  3) rolling row O(min(m,n)) space
// Levenshtein distance. Insert, delete, and replace all cost 1, which is what makes the three
// recurrence branches symmetric.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: bottom-up DP table. Time O(mn), Space O(mn). PRIMARY.
// dp[i][j] = distance between the first i chars of word1 and the first j of word2.
// Matching last characters cost nothing: dp[i][j] = dp[i-1][j-1]. Otherwise pay 1 and take the
// best of the three edits, all expressed as "shrink the prefixes":
//   delete from word1  -> dp[i-1][j]      (drop word1's last char)
//   insert into word1  -> dp[i][j-1]      (match word2's last char, nothing consumed on the left)
//   replace            -> dp[i-1][j-1]
// Base row and column are i and j: turning a prefix into the empty string costs one delete per
// character. Getting those bases wrong (leaving them 0) is the usual failure.
class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.size(), n = word2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1));
        for (int i = 0; i <= m; ++i) dp[i][0] = i;
        for (int j = 0; j <= n; ++j) dp[0][j] = j;
        for (int i = 1; i <= m; ++i)
            for (int j = 1; j <= n; ++j)
                dp[i][j] = word1[i - 1] == word2[j - 1]
                         ? dp[i - 1][j - 1]
                         : 1 + min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
        return dp[m][n];
    }
};

// ===== Approach 3: same recurrence, one row at a time. Time O(mn), Space O(min(m,n)).
// Each cell needs only the row above and the cell to the left, so keep one row plus a scalar
// holding dp[i-1][j-1] before it is overwritten. Swap the arguments so the row is the shorter
// string. Cannot reconstruct the actual edit script, which the full table can.
class SolutionRolling {
public:
    int minDistance(string word1, string word2) {
        if (word1.size() < word2.size()) swap(word1, word2);
        int m = word1.size(), n = word2.size();
        vector<int> prev(n + 1), cur(n + 1);
        iota(prev.begin(), prev.end(), 0);
        for (int i = 1; i <= m; ++i) {
            cur[0] = i;
            for (int j = 1; j <= n; ++j)
                cur[j] = word1[i - 1] == word2[j - 1]
                       ? prev[j - 1]
                       : 1 + min({prev[j], cur[j - 1], prev[j - 1]});
            swap(prev, cur);
        }
        return prev[n];
    }
};

// ===== Approach 1: recursion with memoization. Time O(mn), Space O(mn). The derivation.
// Write this first: the three branches fall straight out of "what do I do with the last char?".
// Without the memo it is exponential (3 branches per level), which is the point of the table.
class SolutionMemo {
    vector<vector<int>> memo;                      // -1 = not computed
    const string *a, *b;
    int solve(int i, int j) {                      // distance between a[0..i) and b[0..j)
        if (i == 0) return j;
        if (j == 0) return i;
        int& r = memo[i][j];
        if (r != -1) return r;
        if ((*a)[i - 1] == (*b)[j - 1]) return r = solve(i - 1, j - 1);
        return r = 1 + min({solve(i - 1, j), solve(i, j - 1), solve(i - 1, j - 1)});
    }
public:
    int minDistance(string word1, string word2) {
        a = &word1; b = &word2;
        memo.assign(word1.size() + 1, vector<int>(word2.size() + 1, -1));
        return solve(word1.size(), word2.size());
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string w1, string w2, int want) {
    assert(Solution().minDistance(w1, w2) == want);
    assert(SolutionRolling().minDistance(w1, w2) == want);
    assert(SolutionMemo().minDistance(w1, w2) == want);
    assert(Solution().minDistance(w2, w1) == want);      // the metric is symmetric
}
int main() {
    check("horse", "ros", 3);                      // sample: replace, replace, delete
    check("intention", "execution", 5);            // sample
    check("", "", 0);                              // both empty (length 0 is allowed)
    check("", "abc", 3);                           // pure insertion
    check("abc", "", 3);                           // pure deletion
    check("same", "same", 0);                      // identical
    check("a", "b", 1);                            // single replace
    check("abc", "abcd", 1);                       // append one
    check("abcde", "ae", 3);                       // delete the middle
    check("abab", "baba", 2);                      // shifted by one, not 4 replacements
    check("pneumonoultramicroscopic", "silicovolcanoconiosis", 16);   // long, unequal lengths

    {                                              // 500 x 500, the stated limit, all different
        string a(500, 'a'), b(500, 'b');
        check(a, b, 500);                          // 500 replacements
    }
    {                                              // 500 x 500 worst case for the memo recursion
        mt19937 rng(5);
        string a(500, ' '), b(500, ' ');
        for (char& c : a) c = 'a' + rng() % 3;
        for (char& c : b) c = 'a' + rng() % 3;
        int want = Solution().minDistance(a, b);
        assert(SolutionRolling().minDistance(a, b) == want);
        assert(SolutionMemo().minDistance(a, b) == want);
        assert(want > 0 && want <= 500);
    }
    puts("edit-distance: ok");
}
#endif
