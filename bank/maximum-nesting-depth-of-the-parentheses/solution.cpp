// maximum-nesting-depth-of-the-parentheses | LC 1614 | Easy | https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/
// Approaches: 1) running balance counter O(n) time O(1) space <- primary  2) explicit stack O(n)/O(n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: running balance. Time O(n), Space O(1). PRIMARY.
// Depth of a character is (# of '(' before it) - (# of ')' before it), so one counter that goes up
// on '(' and down on ')' IS the depth, and the answer is its running maximum. Every other character
// (digits, + - * /) is irrelevant and is skipped, not counted.
// The input is guaranteed to be a VPS, so the counter never goes negative and ends at 0. Without
// that guarantee this would have to reject unbalanced input; here it must not try.
class Solution {
public:
    int maxDepth(string s) {
        int depth = 0, best = 0;
        for (char ch : s) {
            if (ch == '(') best = max(best, ++depth);
            else if (ch == ')') --depth;
        }
        return best;
    }
};

// ===== Approach 2: explicit stack. Time O(n), Space O(n). Kept because it is the honest reading of
// "nesting", and it shows what the counter is a compression of: the stack only ever holds copies of
// '(', so its size is the only information in it, and size is all approach 1 keeps.
class SolutionStack {
public:
    int maxDepth(string s) {
        stack<char> st;
        int best = 0;
        for (char ch : s) {
            if (ch == '(') { st.push(ch); best = max(best, (int)st.size()); }
            else if (ch == ')') st.pop();
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().maxDepth(s) == want);
    assert(SolutionStack().maxDepth(s) == want);
}
int main() {
    check("(1+(2*3)+((8)/4))+1", 3);          // sample 1
    check("(1)+((2))+(((3)))", 3);            // sample 2: the max is in the last group, not the first
    check("()(())((()()))", 3);               // sample 3: sibling groups, depth must reset between them
    check("1", 0);                            // no parentheses at all: depth 0, not 1
    check("8", 0);                            // shortest legal input, s.length >= 1
    check("()", 1);
    check("1+2*3/4-5", 0);                    // every non-paren character, all ignored
    check("(((((", 5);                        // not a VPS, but the counter must not clamp on the way up
    {                                          // deepest possible under s.length <= 100: 50 nested pairs
        string s(50, '(');
        s += string(50, ')');
        check(s, 50);
    }
    {                                          // 50 flat sibling pairs: length 100, depth 1, not 50.
        string s;                              // this is the case a "count the '(' characters" answer
        for (int i = 0; i < 50; ++i) s += "()"; // gets wrong.
        check(s, 1);
    }
    puts("maximum-nesting-depth-of-the-parentheses: ok");
}
#endif
