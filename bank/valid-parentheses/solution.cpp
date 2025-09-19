// valid-parentheses | LC 20 | Easy | https://leetcode.com/problems/valid-parentheses/
// Approaches: 1) stack of expected closers  <- primary  2) stack of openers with a pair map
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: push the closer you now owe. Time O(n), Space O(n). PRIMARY.
// Nesting is last-in-first-out by definition, so a stack is not a trick, it is the data structure
// the problem describes. Pushing the EXPECTED CLOSER instead of the opener removes the pair table
// and the "is this an opener" test collapses to a switch. Three ways to be invalid, and all three
// are covered: wrong closer (top mismatch), a closer with nothing open (empty stack), and openers
// left over at the end (stack not empty). Odd length can be rejected up front but does not have to be.
class Solution {
public:
    bool isValid(string s) {
        string st;                                            // a string is a fine char stack
        for (char c : s) {
            switch (c) {
                case '(': st += ')'; break;
                case '[': st += ']'; break;
                case '{': st += '}'; break;
                default:
                    if (st.empty() || st.back() != c) return false;
                    st.pop_back();
            }
        }
        return st.empty();                                    // nothing left unclosed
    }
};

// ===== Approach 2: stack the openers, look the pair up on close. Time O(n), Space O(n).
// The version everyone writes first. Same cost; kept because the pair map is what generalizes
// when the bracket set is given as input rather than hard-coded.
class SolutionPairMap {
public:
    bool isValid(string s) {
        const unordered_map<char, char> pair{{')', '('}, {']', '['}, {'}', '{'}};
        vector<char> st;
        for (char c : s) {
            auto it = pair.find(c);
            if (it == pair.end()) {                           // an opener
                st.push_back(c);
            } else {
                if (st.empty() || st.back() != it->second) return false;
                st.pop_back();
            }
        }
        return st.empty();
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, bool want) {
    assert(Solution().isValid(s) == want);
    assert(SolutionPairMap().isValid(s) == want);
}

int main() {
    check("()", true);                                        // sample 1
    check("()[]{}", true);                                    // sample 2: sequential, not nested
    check("(]", false);                                       // sample 3: wrong closer
    check("([])", true);                                      // sample 4: nested
    check("([)]", false);                                     // sample 5: interleaved, not nested
    check("", true);                                          // empty is vacuously valid
    check("(", false);                                        // opener left over
    check(")", false);                                        // closer with an empty stack
    check("){", false);                                       // fails on the very first char
    check("{[()]}", true);                                    // all three types nested
    check("((((((((((", false);                               // only openers
    {                                                         // n = 1e4, the stated maximum:
        string s(5000, '(');                                  // 5000 deep, then 5000 closers
        s += string(5000, ')');
        check(s, true);
        s[9999] = ']';                                        // one bad closer at the very end
        check(s, false);
    }
    {                                                         // 1e4 of "()" back to back: the stack
        string s;                                             // never grows past depth 1
        for (int i = 0; i < 5000; ++i) s += "()";
        check(s, true);
    }
    puts("valid-parentheses: ok");
}
#endif
