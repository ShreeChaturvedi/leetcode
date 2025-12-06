// regular-expression-matching | LC 10 | Hard | https://leetcode.com/problems/regular-expression-matching/
// Approaches: 1) plain recursion (exponential)  2) top-down memo  3) bottom-up DP  <- primary
// '.' matches any single char, 'x*' matches zero or more x, and the match must cover ALL of s.
// Constraints: 1 <= s.length, p.length <= 20; s is lowercase; p is lowercase plus '.' and '*';
// every '*' is guaranteed to have a valid preceding character (so p never starts with '*').
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: bottom-up DP over suffixes. Time O(nm), Space O(nm). PRIMARY.
// dp[i][j] = does s[i..] match p[j..]. Fill from the bottom right so both recurrences read cells
// that are already done. dp[n][m] = true: two empty strings match.
//
// The whole problem is the '*', and it is a two-character token: p[j] and p[j+1] must be read
// together, never one at a time. When p[j+1] == '*':
//   - use it ZERO times: skip the pair entirely, dp[i][j + 2]. This branch is what makes "a*b"
//     match "b" and ".*" match "", and it must be tried even when p[j] does match s[i], because
//     "a*a" matching "a" needs the star to take nothing.
//   - use it ONE MORE time: only if p[j] matches s[i], consume one character of s and stay on the
//     same pattern position, dp[i + 1][j]. Staying at j (not j + 2) is what makes the star repeat.
// Otherwise it is a single character: the heads must match and both advance.
//
// The i == n row is not special-cased away: an empty s still has to run the zero-use branch so
// that "a*b*c*" matches "". That is why the i loop starts at n rather than n - 1.
class Solution {
public:
    bool isMatch(string s, string p) {
        int n = (int)s.size(), m = (int)p.size();
        vector<vector<char>> dp(n + 1, vector<char>(m + 1, 0));
        dp[n][m] = 1;
        for (int i = n; i >= 0; --i)
            for (int j = m - 1; j >= 0; --j) {
                bool head = i < n && (p[j] == s[i] || p[j] == '.');
                if (j + 1 < m && p[j + 1] == '*')
                    dp[i][j] = dp[i][j + 2] || (head && dp[i + 1][j]);
                else
                    dp[i][j] = head && dp[i + 1][j + 1];
            }
        return dp[0][0];
    }
};

// ===== Approach 2: the same recurrence, memoized top-down. Time O(nm), Space O(nm).
// Closer to how you derive it at a whiteboard: write approach 1, notice (i, j) repeats, cache it.
class SolutionMemo {
public:
    bool isMatch(string s, string p) {
        int n = (int)s.size(), m = (int)p.size();
        vector<vector<int8_t>> memo(n + 1, vector<int8_t>(m + 1, -1));
        return solve(0, 0, s, p, memo);
    }

private:
    bool solve(int i, int j, const string& s, const string& p, vector<vector<int8_t>>& memo) {
        if (j == (int)p.size()) return i == (int)s.size();
        if (memo[i][j] != -1) return memo[i][j];
        bool head = i < (int)s.size() && (p[j] == s[i] || p[j] == '.');
        bool ans;
        if (j + 1 < (int)p.size() && p[j + 1] == '*')
            ans = solve(i, j + 2, s, p, memo) || (head && solve(i + 1, j, s, p, memo));
        else
            ans = head && solve(i + 1, j + 1, s, p, memo);
        memo[i][j] = ans;
        return ans;
    }
};

// ===== Approach 1: plain recursion. Time exponential ("aaaaaaaaaaaaaaaaaaab" vs "a*a*a*a*b"),
// Space O(n + m). Kept as the slow reference the tests cross-check the DP against on small inputs.
class SolutionRecursive {
public:
    bool isMatch(string s, string p) {
        if (p.empty()) return s.empty();
        bool head = !s.empty() && (p[0] == s[0] || p[0] == '.');
        if (p.size() >= 2 && p[1] == '*')
            return isMatch(s, p.substr(2)) || (head && isMatch(s.substr(1), p));
        return head && isMatch(s.substr(1), p.substr(1));
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, string p, bool want) {
    assert(Solution().isMatch(s, p) == want);
    assert(SolutionMemo().isMatch(s, p) == want);
    assert(SolutionRecursive().isMatch(s, p) == want);
}
int main() {
    check("aa", "a", false);                          // sample 1: must cover all of s
    check("aa", "a*", true);                          // sample 2
    check("ab", ".*", true);                          // sample 3

    // The star consuming ZERO characters. Every one of these fails if you only ever let 'x*'
    // repeat, or if you skip the zero-use branch once the head happens to match.
    check("a", "ab*", true);                          // b* takes nothing at the end of the pattern
    check("a", "b*a", true);                          // b* takes nothing at the start
    check("aab", "c*a*b", true);                      // c* takes nothing, a* takes two
    check("b", "a*b", true);                          // head does not match, star must vanish
    check("aaa", "a*a", true);                        // star gives one back to the literal after it
    check("a", "a*a", true);                          // star gives ALL of them back
    check("aaa", "ab*a*c*a", true);                   // three vanishing stars in a row
    check("ab", "a*ab", true);                        // zero-use even though the head matches

    check("aa", "a*a*a*a*", true);                    // several stars share the same characters
    check("a", "a*a*a*a*a", true);                    // only the last literal must land
    check("", "a*b*c*", true);                        // empty s: only the zero-use branch can run
    check("", ".*", true);                            // ditto with the wildcard star
    check("", "a", false);                            // empty s cannot match a literal
    check("a", "", false);                            // empty p cannot cover a non-empty s

    check("mississippi", "mis*is*p*.", false);        // the classic near-miss
    check("mississippi", "mis*is*ip*.", true);        // one character of pattern apart
    check("ab", ".*c", false);                        // .* is greedy but the trailing c has nothing
    check("a", ".*..a*", false);                      // .* cannot feed two dots and still leave an a
    check("bbbba", ".*a*a", true);                    // .* eats the b's, a* vanishes, a lands
    check("aaa", "aaaa", false);                      // pattern is longer than s
    check("abcd", "d*", false);                       // must cover ALL of s, not a suffix
    check("aaba", "ab*a*c*a", false);                 // the b in the middle of s has no home

    {   // Cross-check the DP against std::regex, an independent implementation, on random inputs.
        // Alphabet is {a, b} so collisions are frequent; every '*' gets a valid preceding token and
        // no token is starred twice, matching the stated guarantee.
        mt19937 rng(2024);
        const string alpha = "ab";
        for (int t = 0; t < 3000; ++t) {
            int n = rng() % 9;
            string s;
            for (int i = 0; i < n; ++i) s += alpha[rng() % 2];
            string p;
            int tokens = rng() % 5;
            for (int i = 0; i < tokens; ++i) {
                int c = rng() % 3;
                p += (c == 2 ? '.' : alpha[c]);
                if (rng() % 2) p += '*';
            }
            bool want = regex_match(s, regex(p));
            assert(Solution().isMatch(s, p) == want);
            assert(SolutionMemo().isMatch(s, p) == want);
            assert(SolutionRecursive().isMatch(s, p) == want);
        }
    }
    {   // The input that makes approach 1 exponential, at the stated length limit. The two DP
        // versions answer instantly; SolutionRecursive is deliberately not called here.
        string s(19, 'a');
        s += 'b';                                     // 20 chars, and the b never appears in s's a-run
        string p;
        for (int i = 0; i < 9; ++i) p += "a*";
        p += 'b';                                     // "a*a*a*a*a*a*a*a*a*b", 19 chars
        assert(Solution().isMatch(s, p) == true);
        assert(SolutionMemo().isMatch(s, p) == true);
        string s2(20, 'a');                           // same pattern, no b to finish on
        assert(Solution().isMatch(s2, p) == false);
        assert(SolutionMemo().isMatch(s2, p) == false);
    }
    puts("regular-expression-matching: ok");
}
#endif
