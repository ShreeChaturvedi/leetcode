// longest-valid-parentheses | LC 32 | Hard | https://leetcode.com/problems/longest-valid-parentheses/
// Approaches: 1) stack of indices O(n)  <- primary  2) DP ending at i O(n)  3) two sweeps, O(1) space
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: stack of indices. Time O(n), Space O(n). PRIMARY.
// The stack holds the index of the last unmatched character, with a sentinel -1 as "the wall just
// before the current valid run". On ')': pop. If the stack empties, this ')' is itself unmatched, so
// it becomes the new wall. Otherwise the run reaching i starts right after the new top, length
// i - st.back(). Storing indices rather than a counter is what lets you measure across nesting.
class Solution {
public:
    int longestValidParentheses(string s) {
        int best = 0;
        vector<int> st{-1};                             // sentinel wall
        for (int i = 0; i < (int)s.size(); ++i) {
            if (s[i] == '(') st.push_back(i);
            else {
                st.pop_back();
                if (st.empty()) st.push_back(i);        // unmatched ')', new wall
                else best = max(best, i - st.back());
            }
        }
        return best;
    }
};

// ===== Approach 2: DP. Time O(n), Space O(n).
// dp[i] = length of the valid run ENDING at i (0 when s[i] == '(').
//   "..()"  -> dp[i] = dp[i-2] + 2
//   "..))"  -> the ')' at i can only close the '(' sitting just before the run ending at i-1, at
//              index j = i - dp[i-1] - 1. If s[j] == '(', dp[i] = dp[i-1] + 2 + dp[j-1].
// The dp[j-1] term is the part people drop: "(()())" needs the block before j glued on.
class SolutionDP {
public:
    int longestValidParentheses(string s) {
        int n = s.size(), best = 0;
        vector<int> dp(n, 0);
        for (int i = 1; i < n; ++i) {
            if (s[i] != ')') continue;
            if (s[i - 1] == '(') dp[i] = (i >= 2 ? dp[i - 2] : 0) + 2;
            else {
                int j = i - dp[i - 1] - 1;
                if (j >= 0 && s[j] == '(') dp[i] = dp[i - 1] + 2 + (j >= 1 ? dp[j - 1] : 0);
            }
            best = max(best, dp[i]);
        }
        return best;
    }
};

// ===== Approach 3: two counter sweeps. Time O(n), Space O(1).
// Left to right, count '(' and ')'. Equal means a valid run of 2*right; right > left means the run
// is dead, so reset both. That sweep alone misses "(()" (never balances), so run the mirror image
// right to left, where the reset condition is left > right. Every valid run is caught by one pass.
class SolutionTwoPass {
public:
    int longestValidParentheses(string s) {
        int n = s.size(), best = 0, l = 0, r = 0;
        for (int i = 0; i < n; ++i) {
            s[i] == '(' ? ++l : ++r;
            if (l == r) best = max(best, 2 * r);
            else if (r > l) l = r = 0;
        }
        l = r = 0;
        for (int i = n - 1; i >= 0; --i) {
            s[i] == '(' ? ++l : ++r;
            if (l == r) best = max(best, 2 * l);
            else if (l > r) l = r = 0;
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().longestValidParentheses(s) == want);
    assert(SolutionDP().longestValidParentheses(s) == want);
    assert(SolutionTwoPass().longestValidParentheses(s) == want);
}
int main() {
    check("(()", 2);                                   // sample 1
    check(")()())", 4);                                // sample 2
    check("", 0);                                      // sample 3, length 0 is in range
    check("(", 0);                                     // single char, no match
    check(")", 0);
    check("()", 2);
    check("()(()", 2);                                 // the run does not extend past the stray '('
    check("(()())", 6);                                // the dp[j-1] glue case
    check("()(())", 6);                                // two blocks that concatenate
    check("()(()", 2);
    check(")()())()()(", 4);                           // best run is in the middle
    check("((((((", 0);                                // all opens
    check("))))))", 0);                                // all closes
    check("()))((()", 2);
    {                                                  // stress: n at the limit, one big valid run
        int n = 30000;                                 // 15000 '(' then 15000 ')'
        string s(n / 2, '(');
        s += string(n / 2, ')');
        check(s, n);
    }
    {                                                  // stress: 15000 repeats of "()"
        string s;
        for (int i = 0; i < 15000; ++i) s += "()";
        check(s, 30000);
    }
    {                                                  // stress: a stray ')' splits it into halves
        string s = string(7500, '(') + string(7500, ')') + ")" +
                   string(7499, '(') + string(7499, ')');
        check(s, 15000);
    }
    puts("longest-valid-parentheses: ok");
}
#endif
