// remove-outermost-parentheses | LC 1021 | Easy | https://leetcode.com/problems/remove-outermost-parentheses/
// Approaches: 1) split into primitives, substr off each end  2) depth counter, one pass  <- primary
// C++ only: a stack of chars in another language is the same counter with more allocation.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: depth counter. Time O(n), Space O(1) beyond the output. PRIMARY.
// A character is an outer parenthesis exactly when it opens at depth 0 or closes back to depth 0.
// So keep the char only when the depth on its OTHER side is still positive: post-increment for '(',
// pre-decrement for ')'. No stack is needed because the string is guaranteed valid, and the only
// thing a stack of '(' would tell you is its own size.
class Solution {
public:
    string removeOuterParentheses(string s) {
        string out;
        out.reserve(s.size());
        int depth = 0;
        for (char c : s) {
            if (c == '(') { if (depth++ > 0) out += c; }
            else          { if (--depth > 0) out += c; }
        }
        return out;
    }
};

// ===== Approach 1: cut the primitives apart first. Time O(n), Space O(1) beyond the output.
// The literal reading of the statement: find each primitive (the balanced chunk between two
// returns to depth 0), then drop its first and last character. Same cost, but it materializes the
// decomposition the counter version keeps implicit, which is the point of keeping it.
class SolutionSplit {
public:
    string removeOuterParentheses(string s) {
        string out;
        int depth = 0;
        size_t start = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            depth += s[i] == '(' ? 1 : -1;
            if (depth == 0) {                          // s[start..i] is one primitive
                out += s.substr(start + 1, i - start - 1);
                start = i + 1;
            }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, string want) {
    assert(Solution().removeOuterParentheses(s) == want);
    assert(SolutionSplit().removeOuterParentheses(s) == want);
}
int main() {
    check("(()())(())", "()()()");                     // sample 1
    check("(()())(())(()(()))", "()()()()(())");       // sample 2
    check("()()", "");                                 // sample 3: every primitive is bare
    check("()", "");                                   // shortest possible input
    check("((()))", "(())");                           // one deeply nested primitive
    check("(())(())", "()()");                         // two identical primitives
    {                                                  // n at the stated limit of 1e5
        int k = 25000;
        string s;                                      // k copies of "(())" -> k copies of "()"
        for (int i = 0; i < k; ++i) s += "(())";
        string want;
        for (int i = 0; i < k; ++i) want += "()";
        check(s, want);
    }
    {                                                  // single primitive nested 25000 deep
        int k = 25000;
        string s = string(k, '(') + string(k, ')');
        string want = string(k - 1, '(') + string(k - 1, ')');
        check(s, want);
    }
    puts("remove-outermost-parentheses: ok");
}
#endif
