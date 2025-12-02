// basic-calculator | LC 224 | Hard | https://leetcode.com/problems/basic-calculator/
// Approaches: 1) recursive descent parser  2) one pass with a stack of signs, O(1) per char <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: single pass, stack of context signs. Time O(n), Space O(depth). PRIMARY.
// There is no precedence to handle here (only + and -), so the value of an expression is just the
// sum of its numbers, each carrying a +1 or -1 that is the product of the signs of every enclosing
// group. That collapses the whole problem: keep a running `res`, and a stack whose top is the sign
// currently multiplying the group being read.
//   '(' pushes the sign that applies to the group, ')' pops it,
//   '+' sets sign = st.top(), '-' sets sign = -st.top(),
// so "1-(2+3)" gives 1, then -2, then -3, because inside the group '+' inherits the group's -1.
// Unary minus needs no special case: it is just a '-' with nothing accumulated before it.
// Iterative, so nesting 10^5 deep costs heap, not call stack.
class Solution {
public:
    int calculate(string s) {
        long long res = 0;
        int sign = 1;
        vector<int> st{1};                            // st.back() = sign multiplying this group
        for (size_t i = 0; i < s.size(); ++i) {
            char c = s[i];
            if (isdigit((unsigned char)c)) {
                long long num = 0;
                while (i < s.size() && isdigit((unsigned char)s[i]))
                    num = num * 10 + (s[i++] - '0');
                --i;                                  // the for-loop increment eats one back
                res += sign * num;
            } else if (c == '+') {
                sign = st.back();
            } else if (c == '-') {
                sign = -st.back();
            } else if (c == '(') {
                st.push_back(sign);                   // everything inside inherits this sign
            } else if (c == ')') {
                st.pop_back();
            }                                         // spaces: ignored
        }
        return (int)res;
    }
};

// ===== Approach 1: recursive descent on the grammar
//   expr := ['-'] term (('+'|'-') term)*      term := number | '(' expr ')'
// Time O(n), Space O(depth) of C++ call frames. The readable version, and the one to write when the
// problem grows a '*' (then term/factor levels carry the precedence). Its weakness is exactly the
// stack: s can be 3*10^5 chars, so "((((...1...))))" recurses 10^5 frames deep and can blow the
// stack, which is why the iterative version is primary.
class SolutionRecursive {
public:
    int calculate(string s) {
        size_t i = 0;
        return (int)expr(s, i);
    }

private:
    static void skipSpaces(const string& s, size_t& i) {
        while (i < s.size() && s[i] == ' ') ++i;
    }
    static long long expr(const string& s, size_t& i) {
        skipSpaces(s, i);
        long long v;
        if (i < s.size() && s[i] == '-') { ++i; v = -term(s, i); }   // unary minus
        else v = term(s, i);
        while (true) {
            skipSpaces(s, i);
            if (i >= s.size() || (s[i] != '+' && s[i] != '-')) break;
            char op = s[i++];
            long long t = term(s, i);
            v += (op == '+') ? t : -t;
        }
        return v;
    }
    static long long term(const string& s, size_t& i) {
        skipSpaces(s, i);
        if (s[i] == '(') {
            ++i;                                      // consume '('
            long long v = expr(s, i);
            skipSpaces(s, i);
            ++i;                                      // consume ')'
            return v;
        }
        long long num = 0;
        while (i < s.size() && isdigit((unsigned char)s[i])) num = num * 10 + (s[i++] - '0');
        return num;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().calculate(s) == want);
    assert(SolutionRecursive().calculate(s) == want);
}

// Random valid expression whose value is known by construction, so both parsers are checked
// against something that never ran a parser. Follows the LC grammar: '+' is never unary, '-' is
// only unary at the start of an expression, and no two operators are adjacent.
static pair<string, long long> genTerm(int depth, mt19937& rng);
static pair<string, long long> genExpr(int depth, mt19937& rng) {
    string s;
    long long v;
    auto [ts, tv] = genTerm(depth, rng);
    if (rng() % 4 == 0) { s = "-" + ts; v = -tv; }     // unary minus on the leading term
    else                { s = ts;       v = tv;  }
    int k = rng() % 3;
    for (int i = 0; i < k; ++i) {
        bool plus = rng() % 2;
        auto [ts2, tv2] = genTerm(depth, rng);
        s += (plus ? "+" : "-") + ts2;
        v += plus ? tv2 : -tv2;
    }
    return {s, v};
}
static pair<string, long long> genTerm(int depth, mt19937& rng) {
    if (depth <= 0 || rng() % 3 == 0) {
        long long x = rng() % 1000;
        return {to_string(x), x};
    }
    auto [es, ev] = genExpr(depth - 1, rng);
    return {"(" + es + ")", ev};
}
// Sprinkle spaces anywhere they are legal: around operators and parens, never inside a number.
static string spaceOut(const string& s, mt19937& rng) {
    string out;
    if (rng() % 3 == 0) out += ' ';
    for (char c : s) {
        if (!isdigit((unsigned char)c) && rng() % 2) out += ' ';
        out += c;
        if (!isdigit((unsigned char)c) && rng() % 2) out += ' ';
    }
    if (rng() % 3 == 0) out += ' ';
    return out;
}

int main() {
    check("1 + 1", 2);                                // sample 1
    check(" 2-1 + 2 ", 3);                            // sample 2, leading and trailing spaces
    check("(1+(4+5+2)-3)+(6+8)", 23);                 // sample 3
    check("0", 0);                                    // shortest possible input
    check("-1", -1);                                  // unary minus at the top level
    check("-(2 + 3)", -5);                            // unary minus on a group
    check("2-(3-(4-1))", 2);                          // nesting where a sign flips twice
    check("1-(-2)", 3);                               // minus applied to a negated group
    check("- (3 + (4 + 5))", -12);                    // space between the unary minus and the group
    check("((((5))))", 5);                            // parens with nothing to do
    check("2147483647", 2147483647);                  // INT_MAX literal
    check("0-2147483647", -2147483647);               // near INT_MIN, still 32-bit
    check("1-1+1-1+1", 1);                            // alternating signs
    {                                                 // 2000 random expressions, value known upfront
        mt19937 rng(224);
        for (int t = 0; t < 2000; ++t) {
            auto [s, v] = genExpr(4, rng);
            string spaced = spaceOut(s, rng);
            assert(Solution().calculate(spaced) == v);
            assert(SolutionRecursive().calculate(spaced) == v);
        }
    }
    {                                                 // long flat input near the 3*10^5 length limit
        string s = "0";
        for (int i = 0; i < 100000; ++i) s += (i % 2 ? "-1" : "+1");
        assert(s.size() <= 300000);
        assert(Solution().calculate(s) == 0);
        assert(SolutionRecursive().calculate(s) == 0);
    }
    {                                                 // 50000-deep nesting: iterative only, by design
        int d = 50000;
        string s = string(d, '(') + "7" + string(d, ')');
        assert(Solution().calculate(s) == 7);
    }
    puts("basic-calculator: ok");
}
#endif
