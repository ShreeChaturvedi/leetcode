// valid-number | LC 65 | Hard | https://leetcode.com/problems/valid-number/
// Approaches: 1) grammar scanner, one pass over the statement's production rules  <- primary
//             2) explicit DFA table, the same language as a transition matrix
//
// This problem is specification, not algorithm. Transcribe the grammar exactly as written:
//
//   number  := sign? ( digits | digits '.' | digits '.' digits | '.' digits ) exponent?
//   sign    := '+' | '-'
//   digits  := [0-9]+
//   exponent:= ('e' | 'E') sign? digits
//
// The three rules hand-written rule sets get wrong:
//   - "4." is VALID (digits followed by a dot, with nothing after it) and so is "46.e3".
//   - ".9" is VALID but "." is not: the dot needs digits on at least one side.
//   - the exponent's operand is an *integer*, so it may carry a sign but never a dot: "99e2.5" is
//     invalid, and "1e" / "e3" fail because the exponent needs at least one digit and a mantissa.
// Constraints guarantee s is non-empty and contains only letters, digits, '+', '-', '.', so there
// is no whitespace to trim (older revisions of this problem allowed leading/trailing spaces).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: direct scan of the grammar. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    bool isNumber(string s) {
        size_t i = 0, n = s.size();
        auto digit = [&](size_t p) { return p < n && s[p] >= '0' && s[p] <= '9'; };

        if (i < n && (s[i] == '+' || s[i] == '-')) ++i;  // sign?

        size_t intDigits = 0;
        while (digit(i)) { ++i; ++intDigits; }

        bool dot = false;
        size_t fracDigits = 0;
        if (i < n && s[i] == '.') {
            dot = true;
            ++i;
            while (digit(i)) { ++i; ++fracDigits; }
        }

        // mantissa: with a dot it needs digits on at least one side, without one it needs digits.
        if (dot ? (intDigits == 0 && fracDigits == 0) : (intDigits == 0)) return false;

        if (i < n && (s[i] == 'e' || s[i] == 'E')) {   // exponent?
            ++i;
            if (i < n && (s[i] == '+' || s[i] == '-')) ++i;
            size_t expDigits = 0;
            while (digit(i)) { ++i; ++expDigits; }
            if (expDigits == 0) return false;
        }

        return i == n;  // anything left over ('a', a second '.', a second sign) rejects
    }
};

// ===== Approach 2: DFA over the same grammar. Time O(n), Space O(1). Kept because the state
// machine is what an interviewer usually wants drawn, and it double-checks the scanner.
// States: 0 start, 1 after sign, 2 integer digits, 3 dot after digits, 4 leading dot,
//         5 fraction digits, 6 after e/E, 7 after exponent sign, 8 exponent digits.
// Accepting: 2, 3, 5, 8. Note 3 accepts ("4.") but 4 does not (".").
class SolutionDFA {
public:
    bool isNumber(string s) {
        // columns: 0 digit, 1 sign, 2 dot, 3 e/E. -1 means reject.
        static const int T[9][4] = {
            /*0*/ { 2,  1,  4, -1},
            /*1*/ { 2, -1,  4, -1},
            /*2*/ { 2, -1,  3,  6},
            /*3*/ { 5, -1, -1,  6},
            /*4*/ { 5, -1, -1, -1},
            /*5*/ { 5, -1, -1,  6},
            /*6*/ { 8,  7, -1, -1},
            /*7*/ { 8, -1, -1, -1},
            /*8*/ { 8, -1, -1, -1},
        };
        int state = 0;
        for (char c : s) {
            int col;
            if (c >= '0' && c <= '9') col = 0;
            else if (c == '+' || c == '-') col = 1;
            else if (c == '.') col = 2;
            else if (c == 'e' || c == 'E') col = 3;
            else return false;
            state = T[state][col];
            if (state < 0) return false;
        }
        return state == 2 || state == 3 || state == 5 || state == 8;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // Every accept/reject listed in the statement, plus the corners the grammar implies.
    const char* accept[] = {
        // the statement's own list of valid numbers
        "2", "0089", "-0.1", "+3.14", "4.", "-.9", "2e10", "-90E3", "3e+7", "+6e-1",
        "53.5e93", "-123.456e789",
        "0",            // Example 1
        "46.e3",        // "digits '.'" is a decimal, and a decimal may take an exponent
        "+.8", ".8", "-.8",
        "1E9", "0e0", "1e04", "005", "+0", "-0",
        "3.e-7",        // trailing dot plus a signed exponent
        "0.0e0",
    };
    const char* reject[] = {
        // the statement's own list of invalid numbers
        "abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53",
        "e",            // Example 2
        ".",            // Example 3
        "-.", "+.", "..", "..1", ".e1", ".e", "e.", "e9",
        "3e", "4e+", "1e-", "+e3", "e+7",
        "1..2", ".1.", "1.2.3", "1.2e3.4",
        "+", "-", "6+1", "1-2", "+-3", "3-+2",
        "1e2e3", "1E", "E1", "1e+", "12e+-3", "0x1", "1 2",
    };

    for (const char* t : accept) {
        assert(Solution().isNumber(t));
        assert(SolutionDFA().isNumber(t));
    }
    for (const char* t : reject) {
        assert(!Solution().isNumber(t));
        assert(!SolutionDFA().isNumber(t));
    }

    // The two implementations must agree on every string over the problem's alphabet up to
    // length 4. That is an exhaustive cross-check of the grammar, not a spot check.
    {
        const string alpha = "0.9+-eEa";
        string buf;
        function<void(int)> rec = [&](int left) {
            if (!buf.empty()) assert(Solution().isNumber(buf) == SolutionDFA().isNumber(buf));
            if (left == 0) return;
            for (char c : alpha) {
                buf.push_back(c);
                rec(left - 1);
                buf.pop_back();
            }
        };
        rec(4);
    }

    // Longest allowed input, 20 characters.
    assert(Solution().isNumber("-1234.56789012e-345"));
    assert(Solution().isNumber("-12345.6789012e-345"));
    assert(!Solution().isNumber("--1234.56789012e-34"));

    puts("valid-number: ok");
}
#endif
