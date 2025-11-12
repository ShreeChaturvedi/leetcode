// evaluate-reverse-polish-notation | LC 150 | Medium | https://leetcode.com/problems/evaluate-reverse-polish-notation/
// Approaches: 1) explicit stack, left to right  <- primary  2) recursive descent from the back
// C++ only: `int / int` already truncates toward zero, which is exactly the rule the problem wants.
// Python would need int(a/b) instead of a//b, and that difference belongs in the notes, not a file.
#include <bits/stdc++.h>
using namespace std;

static bool isOp(const string& t) {
    return t.size() == 1 && (t[0] == '+' || t[0] == '-' || t[0] == '*' || t[0] == '/');
}
static int apply(int l, int r, char op) {
    switch (op) {
        case '+': return l + r;
        case '-': return l - r;
        case '*': return l * r;
        default:  return l / r;                        // C++ truncates toward zero: 7 / -3 == -2
    }
}

// ===== Approach 1: stack. Time O(n), Space O(n). PRIMARY.
// Postfix needs no precedence rules and no parentheses: an operand is pushed, an operator pops
// exactly two. The trap is order, pop gives the RIGHT operand first, so `6 3 /` must be 6 / 3.
// Detecting an operator by "is it not a digit" is wrong too: "-11" starts with '-'. Check length.
class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        vector<int> st;                                // vector beats stack<int>: no deque overhead
        st.reserve(tokens.size() / 2 + 1);
        for (const string& t : tokens) {
            if (isOp(t)) {
                int r = st.back(); st.pop_back();
                int l = st.back(); st.pop_back();
                st.push_back(apply(l, r, t[0]));
            } else {
                st.push_back(stoi(t));
            }
        }
        return st.back();
    }
};

// ===== Approach 2: recurse from the right end. Time O(n), Space O(depth) call stack.
// The last token is always the root of the expression tree. Reading right to left, an operator's
// RIGHT subtree comes first, so `r` must be evaluated before `l`. Writing it as one return
// statement would be undefined-order in C++ and silently swap them for `-` and `/`.
class SolutionRecursive {
public:
    int evalRPN(vector<string>& tokens) {
        int i = (int)tokens.size() - 1;
        return eval(tokens, i);
    }

private:
    static int eval(const vector<string>& t, int& i) {
        const string& s = t[i--];
        if (!isOp(s)) return stoi(s);
        int r = eval(t, i);                            // right operand sits nearer the operator
        int l = eval(t, i);
        return apply(l, r, s[0]);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<string> tokens, int want) {
    assert(Solution().evalRPN(tokens) == want);
    assert(SolutionRecursive().evalRPN(tokens) == want);
}
int main() {
    check({"2", "1", "+", "3", "*"}, 9);               // sample 1
    check({"4", "13", "5", "/", "+"}, 6);              // sample 2: 13 / 5 == 2
    check({"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"}, 22);  // sample 3
    check({"42"}, 42);                                 // single operand, no operator
    check({"-200"}, -200);                             // negative literal, lower value bound
    check({"7", "-3", "/"}, -2);                       // truncation toward ZERO, not floor(-2.33)
    check({"-7", "3", "/"}, -2);                       // same rule on the other sign
    check({"5", "2", "-"}, 3);                         // order matters: not 2 - 5
    check({"0", "3", "-", "0", "3", "-", "*"}, 9);     // two negatives multiply positive
    {                                                  // n at the stated limit: 1 + 2*4999 tokens,
        vector<string> t{"0"};                         // and maximal recursion depth for approach 2
        for (int i = 0; i < 4999; ++i) { t.push_back("1"); t.push_back("+"); }
        check(t, 4999);
    }
    puts("evaluate-reverse-polish-notation: ok");
}
#endif
