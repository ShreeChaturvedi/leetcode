// wildcard-matching | LC 44 | Hard | https://leetcode.com/problems/wildcard-matching/
// Approaches: 1) DP over (prefix of s, prefix of p) with a rolling row, O(n*m) time O(m) space <- primary
//             2) two-pointer greedy with star backtracking, O(n*m) worst case but O(1) space
//             3) plain exponential recursion, kept as the test oracle
// Unlike regex '*' (LC 10), here '*' is standalone and matches any sequence including empty. That
// makes the recurrence local: there is no "previous character" to pair the star with.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: dp[i][j] = does s[0..i) match p[0..j). Time O(n*m), Space O(m). PRIMARY.
// Recurrence:
//   p[j-1] == '*'                     -> dp[i][j] = dp[i-1][j]   (star eats s[i-1])
//                                                || dp[i][j-1]   (star matches empty)
//   p[j-1] == '?' or p[j-1] == s[i-1] -> dp[i][j] = dp[i-1][j-1]
//   otherwise                         -> false
// Base row: dp[0][0] = true and dp[0][j] = dp[0][j-1] && p[j-1] == '*', because only a run of stars
// can match the empty string.
// Rolled to one row: when computing dp[j], `cur[j]` still holds dp[i-1][j] and `cur[j-1]` already
// holds dp[i][j-1], so the star case needs no extra storage. The literal case needs dp[i-1][j-1],
// which is the value of cur[j-1] from BEFORE this row overwrote it, so it is carried in `diag`.
// 2000 x 2000 = 4e6 cell updates, trivially inside the limit.
class Solution {
public:
    bool isMatch(string s, string p) {
        int n = s.size(), m = p.size();
        vector<char> cur(m + 1, 0);
        cur[0] = 1;
        for (int j = 1; j <= m; ++j) cur[j] = cur[j - 1] && p[j - 1] == '*';
        for (int i = 1; i <= n; ++i) {
            char diag = cur[0];                    // dp[i-1][0]
            cur[0] = 0;                            // dp[i][0] = false: a non-empty s needs some pattern
            for (int j = 1; j <= m; ++j) {
                char up = cur[j];                  // dp[i-1][j], still untouched this row
                if (p[j - 1] == '*')      cur[j] = up || cur[j - 1];
                else if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) cur[j] = diag;
                else                      cur[j] = 0;
                diag = up;                         // becomes dp[i-1][j] for the next column
            }
        }
        return cur[m];
    }
};

// ===== Approach 2: greedy two pointers, backtrack to the last star. Space O(1).
// Walk both strings. On a literal or '?' match, advance both. On a '*', remember its position and
// the position in s it was first tried against, then let it match empty and move on. On a mismatch,
// if a star is available, rewind: give that star one more character of s and retry from just after
// it. Only the MOST RECENT star needs remembering, because any earlier star can absorb whatever the
// latest one gives back. Trailing stars in p are skipped at the end.
// Worst case is still O(n*m) (s = "aaaa...b", p = "*a*a*a*...") but it uses no table.
class SolutionGreedy {
public:
    bool isMatch(string s, string p) {
        int n = s.size(), m = p.size();
        int i = 0, j = 0, star = -1, tail = 0;
        while (i < n) {
            if (j < m && (p[j] == '?' || p[j] == s[i])) { ++i; ++j; }
            else if (j < m && p[j] == '*') { star = j++; tail = i; }   // star matches empty for now
            else if (star >= 0) { j = star + 1; i = ++tail; }          // hand the star one more char
            else return false;
        }
        while (j < m && p[j] == '*') ++j;
        return j == m;
    }
};

// ===== Approach 3: unmemoized recursion straight off the definition. Exponential. Oracle only.
// The thing the fast versions are checked against. Never submit this.
class SolutionBrute {
public:
    bool isMatch(string s, string p) { return go(s, 0, p, 0); }
private:
    bool go(const string& s, int i, const string& p, int j) {
        if (j == (int)p.size()) return i == (int)s.size();
        if (p[j] == '*') {
            for (int k = i; k <= (int)s.size(); ++k) if (go(s, k, p, j + 1)) return true;
            return false;
        }
        if (i == (int)s.size()) return false;
        if (p[j] != '?' && p[j] != s[i]) return false;
        return go(s, i + 1, p, j + 1);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto check = [](string s, string p, bool want) {
        assert(Solution().isMatch(s, p) == want);
        assert(SolutionGreedy().isMatch(s, p) == want);
        assert(SolutionBrute().isMatch(s, p) == want);
    };
    check("aa", "a", false);                       // sample 1
    check("aa", "*", true);                        // sample 2
    check("cb", "?a", false);                      // sample 3
    check("", "", true);                           // both empty
    check("", "*", true);                          // star matches the empty string
    check("", "***", true);                        // a run of stars still matches empty
    check("", "?", false);                         // '?' needs exactly one character
    check("a", "", false);                         // empty pattern, non-empty s
    check("adceb", "*a*b", true);                  // stars on both sides of a literal
    check("acdcb", "a*c?b", false);                // the classic false case
    check("abcabczzzde", "*abc???de*", true);      // '?' runs inside a starred pattern
    check("aaaa", "***a", true);                   // stars must give back characters
    check("mississippi", "m??*ss*?i*pi", false);
    check("aab", "c*a*b", false);                  // leading literal blocks everything
    check("abefcdgiescdfimde", "ab*cd?i*de", true);
    check("aaabbbaabaaaaababaabaaabbabbbbbbbbaabababbabbbaaaaba",
          "a*******b", false);                     // greedy backtracking stress, still small enough to brute
    {   // randomized cross-check of both fast versions against the exponential reference.
        // Small alphabet so matches actually happen; stars kept sparse so the brute force terminates.
        mt19937 rng(44);
        const string alpha = "abc";
        for (int trial = 0; trial < 4000; ++trial) {
            int n = rng() % 9, m = 1 + (int)(rng() % 7);
            string s, p;
            for (int i = 0; i < n; ++i) s += alpha[rng() % 3];
            for (int j = 0; j < m; ++j) {
                int r = rng() % 10;
                p += (r < 2) ? '*' : (r < 4 ? '?' : alpha[rng() % 3]);
            }
            bool want = SolutionBrute().isMatch(s, p);
            assert(Solution().isMatch(s, p) == want);
            assert(SolutionGreedy().isMatch(s, p) == want);
        }
    }
    {   // the alphabet the problem is actually about: s over {a,b}, p over {a,b,?,*} drawn uniformly,
        // so roughly a quarter of the pattern is stars. Two letters means collisions are constant
        // and the greedy version really has to backtrack; a 3-letter alphabet mostly fails early and
        // never exercises the rewind. Every case is checked against the exponential reference.
        mt19937 rng(4444);
        int matched = 0;
        for (int trial = 0; trial < 6000; ++trial) {
            int n = rng() % 11, m = rng() % 11;
            string s, p;
            for (int i = 0; i < n; ++i) s += "ab"[rng() % 2];
            for (int j = 0; j < m; ++j) p += "ab?*"[rng() % 4];
            bool want = SolutionBrute().isMatch(s, p);
            assert(Solution().isMatch(s, p) == want);
            assert(SolutionGreedy().isMatch(s, p) == want);
            matched += want;
        }
        assert(matched > 500);      // the generator must produce real matches, not just rejections
    }
    {   // both strings at the stated limit of 2000
        string s(2000, 'a'), p;
        for (int i = 0; i < 1000; ++i) p += "*a";              // 1000 stars, 1000 literals
        assert(Solution().isMatch(s, p) == true);
        assert(SolutionGreedy().isMatch(s, p) == true);
        string s2(2000, 'a'); s2[1999] = 'b';
        assert(Solution().isMatch(s2, p) == false);            // the adversarial greedy case
        assert(SolutionGreedy().isMatch(s2, p) == false);
        string allStars(2000, '*');
        assert(Solution().isMatch(s, allStars) == true);
        assert(Solution().isMatch("", allStars) == true);
        string lit(2000, 'a');
        assert(Solution().isMatch(s, lit) == true);
        assert(Solution().isMatch(s, string(1999, 'a')) == false);
    }
    puts("wildcard-matching: ok");
}
#endif
