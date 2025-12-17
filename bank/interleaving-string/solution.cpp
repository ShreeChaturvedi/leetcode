// interleaving-string | LC 97 | Medium | https://leetcode.com/problems/interleaving-string/
// Approaches: 1) 1-D rolling DP over s2, O(n1*n2) time, O(n2) space <- primary (the follow-up)
//             2) 2-D DP table, same time, O(n1*n2) space. The version to derive first.
//             3) top-down memo on (i, j), same bounds, shows the state most directly.
// The greedy two-pointer is WRONG. When s3[k] matches the head of both s1 and s2 the choice is not
// local: s1="abc", s2="abd", s3="abdabc" is a real interleaving, but a pointer that always takes
// from s1 consumes "ab" from s1 and then dies on 'd'. Backtracking fixes it and is exponential, so
// the fix is memoization: the only thing that matters about a prefix is how much of s1 and s2 it
// used, and i+j is forced to equal k, so the state is just (i, j) and there are (n1+1)*(n2+1) of
// them. dp[i][j] = "s1[0..i) and s2[0..j) interleave to s3[0..i+j)".
// Length check first: n1 + n2 != n3 means false regardless of characters.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: rolling 1-D DP over s2. Time O(n1*n2), Space O(n2). PRIMARY.
// Row i of the table depends only on row i-1, and within a row only on the cell to the left, so one
// array updated left to right in place holds dp[i-1][j] until the moment dp[i][j] overwrites it.
class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n1 = (int)s1.size(), n2 = (int)s2.size();
        if (n1 + n2 != (int)s3.size()) return false;
        if (n1 > n2) { swap(s1, s2); swap(n1, n2); }  // keep the array the smaller of the two

        vector<char> dp(n2 + 1, 0);
        dp[0] = 1;
        for (int j = 1; j <= n2; ++j) dp[j] = dp[j - 1] && s2[j - 1] == s3[j - 1];
        for (int i = 1; i <= n1; ++i) {
            dp[0] = dp[0] && s1[i - 1] == s3[i - 1];  // dp[0] here is still dp[i-1][0]
            for (int j = 1; j <= n2; ++j) {
                // dp[j] is dp[i-1][j] (take from s1), dp[j-1] is dp[i][j-1] (take from s2)
                dp[j] = (dp[j] && s1[i - 1] == s3[i + j - 1]) ||
                        (dp[j - 1] && s2[j - 1] == s3[i + j - 1]);
            }
        }
        return dp[n2];
    }
};

// ===== Approach 2: full 2-D table. Time O(n1*n2), Space O(n1*n2). The readable derivation.
class SolutionTable {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n1 = (int)s1.size(), n2 = (int)s2.size();
        if (n1 + n2 != (int)s3.size()) return false;
        vector<vector<char>> dp(n1 + 1, vector<char>(n2 + 1, 0));
        dp[0][0] = 1;
        for (int i = 0; i <= n1; ++i)
            for (int j = 0; j <= n2; ++j) {
                if (i == 0 && j == 0) continue;
                char ok = 0;
                if (i > 0 && dp[i - 1][j] && s1[i - 1] == s3[i + j - 1]) ok = 1;
                if (j > 0 && dp[i][j - 1] && s2[j - 1] == s3[i + j - 1]) ok = 1;
                dp[i][j] = ok;
            }
        return dp[n1][n2];
    }
};

// ===== Approach 3: top-down memo on (i, j). Same bounds, states visited lazily.
class SolutionMemo {
    string a, b, c;
    vector<vector<signed char>> memo;  // -1 unknown, 0 no, 1 yes
    bool go(int i, int j) {
        if (i + j == (int)c.size()) return true;
        if (memo[i][j] >= 0) return memo[i][j];
        bool ok = false;
        if (i < (int)a.size() && a[i] == c[i + j] && go(i + 1, j)) ok = true;
        if (!ok && j < (int)b.size() && b[j] == c[i + j] && go(i, j + 1)) ok = true;
        memo[i][j] = ok;
        return ok;
    }
public:
    bool isInterleave(string s1, string s2, string s3) {
        if (s1.size() + s2.size() != s3.size()) return false;
        a = s1; b = s2; c = s3;
        memo.assign(s1.size() + 1, vector<signed char>(s2.size() + 1, -1));
        return go(0, 0);
    }
};

#ifndef LEETCODE_SUBMIT
// The wrong answer, kept so the counterexample below is an executable claim rather than a comment.
// On a tie it commits to s1. Never submit this.
static bool greedyTwoPointer(const string& s1, const string& s2, const string& s3) {
    if (s1.size() + s2.size() != s3.size()) return false;
    size_t i = 0, j = 0;
    for (size_t k = 0; k < s3.size(); ++k) {
        if (i < s1.size() && s1[i] == s3[k]) ++i;
        else if (j < s2.size() && s2[j] == s3[k]) ++j;
        else return false;
    }
    return true;
}

static bool allThree(const string& s1, const string& s2, const string& s3) {
    bool x = Solution().isInterleave(s1, s2, s3);
    assert(x == SolutionTable().isInterleave(s1, s2, s3));
    assert(x == SolutionMemo().isInterleave(s1, s2, s3));
    return x;
}

// Reference for the randomized check: exponential search, no memo.
static bool brute(const string& s1, const string& s2, const string& s3, size_t i, size_t j) {
    if (i + j == s3.size()) return true;
    if (i < s1.size() && s1[i] == s3[i + j] && brute(s1, s2, s3, i + 1, j)) return true;
    if (j < s2.size() && s2[j] == s3[i + j] && brute(s1, s2, s3, i, j + 1)) return true;
    return false;
}

int main() {
    {  // samples
        assert(allThree("aabcc", "dbbca", "aadbbcbcac") == true);
        assert(allThree("aabcc", "dbbca", "aadbbbaccc") == false);
        assert(allThree("", "", "") == true);
    }
    {  // THE counterexample to the greedy two-pointer. "abdabc" is s2 then s1, but a pointer that
        // prefers s1 on a tie eats "ab" from s1 and cannot produce the 'd'.
        assert(allThree("abc", "abd", "abdabc") == true);
        assert(greedyTwoPointer("abc", "abd", "abdabc") == false);
        // symmetric case, so no tie-break rule saves it: a greedy preferring s2 dies here instead
        assert(allThree("abc", "abd", "abcabd") == true);
    }
    {  // empty inputs
        assert(allThree("", "abc", "abc") == true);
        assert(allThree("abc", "", "abc") == true);
        assert(allThree("", "abc", "acb") == false);
        assert(allThree("a", "", "") == false);   // length mismatch
        assert(allThree("", "", "a") == false);   // length mismatch
    }
    {  // right characters, wrong total length: must be rejected before any character comparison
        assert(allThree("a", "b", "ab") == true);
        assert(allThree("a", "b", "abc") == false);
        assert(allThree("aa", "aa", "aaa") == false);
    }
    {  // all-same characters: only the counts matter, always true when the lengths line up
        assert(allThree(string(50, 'a'), string(50, 'a'), string(100, 'a')) == true);
        assert(allThree(string(50, 'a'), string(50, 'a'), string(99, 'a') + "b") == false);
    }
    {  // random small cases against the exponential reference
        mt19937 rng(97);
        for (int t = 0; t < 400; ++t) {
            int n1 = (int)(rng() % 6), n2 = (int)(rng() % 6);
            string s1, s2, s3;
            for (int i = 0; i < n1; ++i) s1 += char('a' + rng() % 3);
            for (int i = 0; i < n2; ++i) s2 += char('a' + rng() % 3);
            for (int i = 0; i < n1 + n2; ++i) s3 += char('a' + rng() % 3);
            assert(allThree(s1, s2, s3) == brute(s1, s2, s3, 0, 0));
        }
    }
    {  // maximum size, worst case for the DP: 100 x 100 of one letter with a mismatch at the end.
        // A pure backtracker would blow up here; the DP is 10^4 cells.
        string s1(100, 'a'), s2(100, 'a'), s3(200, 'a');
        assert(allThree(s1, s2, s3) == true);
        s3[199] = 'b';
        assert(allThree(s1, s2, s3) == false);
    }
    puts("interleaving-string: ok");
}
#endif
