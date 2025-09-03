// valid-parenthesis-string | LC 678 | Medium | https://leetcode.com/problems/valid-parenthesis-string/
// Approaches: 1) interval of possible open counts [lo, hi]  <- primary  2) O(n^2) DP over (index, open)
// Constraints: 1 <= s.length <= 100, s is '(' , ')' or '*'. '*' is '(' or ')' or "".
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: track the RANGE of open-paren counts. Time O(n), Space O(1). PRIMARY.
// A single counter fails because '*' forks the state. But the reachable open counts at any prefix
// form a contiguous interval, so carrying [lo, hi] is enough. lo clamps at 0: an over-closed branch
// is dropped, not carried as negative. hi < 0 means every branch has closed too much -> dead.
// Valid iff lo == 0 at the end, i.e. some branch balanced exactly.
class Solution {
public:
    bool checkValidString(string s) {
        int lo = 0, hi = 0;                      // fewest / most unmatched '(' still possible
        for (char c : s) {
            if (c == '(')      { ++lo; ++hi; }
            else if (c == ')') { --lo; --hi; }
            else               { --lo; ++hi; }   // '*' as ')' , "" , or '('
            if (hi < 0) return false;            // even the most-open branch is over-closed
            lo = max(lo, 0);
        }
        return lo == 0;
    }
};

// ===== Approach 2: DP over (index, open count). Time O(n^2), Space O(n).
// dp[k] = "after this prefix, k unmatched '(' is reachable". This is what the interval collapses;
// keeping it shows why the reachable set is an interval in the first place.
class SolutionDP {
public:
    bool checkValidString(string s) {
        int n = s.size();
        vector<char> dp(n + 2, 0);
        dp[0] = 1;
        for (char c : s) {
            vector<char> nxt(n + 2, 0);
            for (int k = 0; k <= n; ++k) {
                if (!dp[k]) continue;
                if (c == '(' || c == '*') nxt[k + 1] = 1;              // open
                if ((c == ')' || c == '*') && k > 0) nxt[k - 1] = 1;   // close
                if (c == '*') nxt[k] = 1;                              // empty
            }
            dp.swap(nxt);
        }
        return dp[0];
    }
};

#ifndef LEETCODE_SUBMIT
// Exponential oracle: try all 3^(#stars) substitutions. Only usable on short strings.
static bool brute(const string& s, size_t i = 0, int open = 0) {
    if (open < 0) return false;
    if (i == s.size()) return open == 0;
    if (s[i] == '(') return brute(s, i + 1, open + 1);
    if (s[i] == ')') return brute(s, i + 1, open - 1);
    return brute(s, i + 1, open + 1) || brute(s, i + 1, open) || brute(s, i + 1, open - 1);
}
static void check(string s, bool want) {
    assert(Solution().checkValidString(s) == want);
    assert(SolutionDP().checkValidString(s) == want);
    assert(brute(s) == want);
}
int main() {
    check("()", true);                    // sample 1
    check("(*)", true);                   // sample 2, '*' as empty
    check("(*))", true);                  // sample 3, '*' as '('
    check("(", false);                    // unclosed, shortest failure
    check(")", false);                    // closes nothing
    check("*", true);                     // lone star as the empty string
    check("***", true);
    check("(((", false);
    check(")(", false);                   // balanced counts, wrong order: a "count only" check says true
    check("**((", false);                 // two unmatched opens at the end, nothing left to close them
    check("()(())((()))(", false);        // one stray open, no stars to absorb it
    check("*)(*", true);                  // stars on both sides fix the middle ")(" -> "()()"
    check("(*)(*)", true);
    check("(*()", true);                  // the '*' plays ')' : "()()"
    check(")*(", false);                  // a single star cannot repair a leading close AND a trailing open
    {   // n at the stated limit: 50 '(' then 50 '*' closes exactly
        assert(Solution().checkValidString(string(50, '(') + string(50, '*')));
        assert(!Solution().checkValidString(string(51, '(') + string(49, '*')));  // one open too many
        assert(Solution().checkValidString(string(100, '*')));                    // all stars, even length
        assert(Solution().checkValidString(string(99, '*')));                     // odd length, stars go empty
        for (const string& s : {string(50, '(') + string(50, '*'), string(51, '(') + string(49, '*'),
                                string(100, '*'), string(99, '*')})
            assert(Solution().checkValidString(s) == SolutionDP().checkValidString(s));
    }
    {   // randomized cross-check of both approaches against the exponential oracle
        mt19937 rng(678);
        const char* alpha = "()*";
        for (int t = 0; t < 3000; ++t) {
            int n = 1 + (int)(rng() % 12);
            string s;
            for (int i = 0; i < n; ++i) s += alpha[rng() % 3];
            bool want = brute(s);
            assert(Solution().checkValidString(s) == want);
            assert(SolutionDP().checkValidString(s) == want);
        }
    }
    puts("valid-parenthesis-string: ok");
}
#endif
