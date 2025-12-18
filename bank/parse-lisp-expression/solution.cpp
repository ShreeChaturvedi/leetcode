// parse-lisp-expression | LC 736 | Hard | https://leetcode.com/problems/parse-lisp-expression/
// Approaches: 1) recursive-descent evaluator over a cursor, scope chain of hash maps  <- primary
//             2) same evaluator, but splitting each expression into substring tokens by paren
//                balance and recursing on strings. Slower and allocation heavy, kept because it is
//                the version most people write first.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: recursive descent over an index, environment as a stack of frames.
// Time O(L * d) worst case with L the expression length and d the nesting depth, Space O(d + vars).
// PRIMARY.
//
// Three facts drive the whole design.
//
// 1. Scope is lexical and nests with parentheses. Model the environment as a vector of frames,
//    push one on entering a let, pop it on leaving. A variable lookup walks the frames from the
//    back, so the innermost binding wins and shadowing is free.
// 2. let bindings are sequential, not simultaneous. "(let x 3 x 2 x)" is 2, and
//    "(let x 1 y 2 x (add x y) (add x y))" is 5, because the second (add x y) sees the rebound
//    x = 3. So evaluate each e_i with everything bound so far already visible, and write v_i into
//    the CURRENT frame immediately. Rebinding the same name in one let overwrites in place.
// 3. Telling the last let clause apart from another binding pair needs one token of lookahead, not
//    a count. After parsing a token inside a let, if the next character is ')' then that token was
//    the body expression. That is the only ambiguity in the grammar.
//
// Parsing is done in place with an index `i` into the string, so no substrings are built. Numbers
// may be negative, so a leading '-' is part of the token, and a token starting with a digit or '-'
// is a literal while one starting with a lowercase letter is a variable.
class Solution {
    string s;
    size_t i = 0;
    vector<unordered_map<string, int>> scopes;        // innermost frame last

    void skipSpaces() { while (i < s.size() && s[i] == ' ') ++i; }

    string readToken() {                              // a bare word: variable name or integer
        size_t start = i;
        while (i < s.size() && s[i] != ' ' && s[i] != ')' && s[i] != '(') ++i;
        return s.substr(start, i - start);
    }

    int lookup(const string& name) {
        for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
            auto f = it->find(name);
            if (f != it->end()) return f->second;      // innermost binding wins
        }
        return 0;                                      // unreachable: expressions are legal
    }

    int eval() {
        skipSpaces();
        if (s[i] != '(') {                             // atom: integer literal or variable
            string tok = readToken();
            if (tok[0] == '-' || isdigit((unsigned char)tok[0])) return stoi(tok);
            return lookup(tok);
        }

        ++i;                                           // consume '('
        string op = readToken();
        int result;

        if (op == "add" || op == "mult") {
            int a = eval();
            int b = eval();
            result = op == "add" ? a + b : a * b;
        } else {                                       // "let"
            scopes.emplace_back();
            for (;;) {
                skipSpaces();
                if (s[i] == '(') {                     // a parenthesized expr here is the body
                    result = eval();
                    break;
                }
                string tok = readToken();
                skipSpaces();
                if (s[i] == ')') {                     // lookahead: that token was the body
                    result = (tok[0] == '-' || isdigit((unsigned char)tok[0])) ? stoi(tok)
                                                                              : lookup(tok);
                    break;
                }
                int value = eval();                    // evaluate first: eval() may grow `scopes`,
                scopes.back()[tok] = value;            // so take back() only after it returns
            }
            scopes.pop_back();                         // the frame dies with the let
        }

        skipSpaces();
        ++i;                                           // consume ')'
        return result;
    }

public:
    int evaluate(string expression) {
        s = std::move(expression);
        i = 0;
        scopes.assign(1, {});                          // one empty global frame
        return eval();
    }
};

// ===== Approach 2: split into substring tokens by paren balance, recurse on strings.
// Time O(L^2) in the worst case because every level copies its subexpressions, Space O(L * d).
// The scope model is the same, but the environment is copied by value at each let, which is the
// other common way to get shadowing right: the callee mutates its own copy, the caller's bindings
// are untouched when it returns. Easier to reason about, wasteful at depth.
class SolutionTokens {
    static vector<string> split(const string& body) {
        vector<string> out;
        int bal = 0;
        string cur;
        for (char c : body) {
            if (c == '(') ++bal;
            if (c == ')') --bal;
            if (c == ' ' && bal == 0) { out.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        if (!cur.empty()) out.push_back(cur);
        return out;
    }

    int eval(const string& expr, unordered_map<string, int> env) {
        if (expr[0] != '(') {
            if (expr[0] == '-' || isdigit((unsigned char)expr[0])) return stoi(expr);
            return env[expr];
        }
        string inner = expr.substr(1, expr.size() - 2);            // strip the outer parens
        vector<string> tok = split(inner);
        if (tok[0] == "add") return eval(tok[1], env) + eval(tok[2], env);
        if (tok[0] == "mult") return eval(tok[1], env) * eval(tok[2], env);
        // let: pairs, then the trailing body. tok.size() is odd for let (op + 2k + body).
        size_t k = 1;
        for (; k + 1 < tok.size(); k += 2) env[tok[k]] = eval(tok[k + 1], env);
        return eval(tok[k], env);
    }

public:
    int evaluate(string expression) { return eval(expression, {}); }
};

#ifndef LEETCODE_SUBMIT
static void both(const string& expr, int want) {
    assert(Solution().evaluate(expr) == want);
    assert(SolutionTokens().evaluate(expr) == want);
}

int main() {
    // The three worked examples from the statement.
    both("(let x 2 (mult x (let x 3 y 4 (add x y))))", 14);       // inner x = 3 shadows outer x = 2
    both("(let x 3 x 2 x)", 2);                                   // sequential rebinding
    both("(let x 1 y 2 x (add x y) (add x y))", 5);               // x becomes 3, then 3 + 2

    // Degenerate inputs.
    both("1", 1);                                                 // a bare integer, length 1
    both("-12", -12);
    both("(add 1 2)", 3);
    both("(mult 3 -4)", -12);
    both("(let x 7 x)", 7);                                       // shortest possible let

    // Shadowing, the part this problem is actually about.
    both("(let x 2 (add (let x 3 x) x))", 5);                     // 3 from the inner, 2 from the outer
    both("(let a 1 (let a 2 (let a 3 a)))", 3);                   // three deep, innermost wins
    both("(let a 1 (add (let a 2 a) (let a 3 a)))", 5);           // sibling lets do not leak
    both("(let x 1 (add x (let x 2 (add x (let x 3 x)))))", 6);   // 1 + 2 + 3, each level its own x
    both("(let x 5 (add (let y x y) x))", 10);                    // inner let reads the outer x
    both("(let x 1 (let y (add x 1) (let x 10 (add x y))))", 12); // y captured 2 before x was rebound
    both("(let x 2 (mult x (let x 3 x)))", 6);                    // outer x survives the inner let
    // A let whose body is a variable bound only in an enclosing scope.
    both("(let x 4 (let y 5 x))", 4);
    // A binding whose value expression itself shadows, then unshadows.
    both("(let x 1 y (let x 100 x) (add x y))", 101);             // y = 100, x is still 1

    // Bindings that reference the variable being rebound.
    both("(let x 2 x (add x 3) x)", 5);                           // x = 2, then x = 5, body is x
    both("(let x 1 x (mult x 5) x (add x 1) x)", 6);

    // Negative numbers and multiplication signs.
    both("(add -1 -2)", -3);
    both("(mult -3 -4)", 12);
    both("(let x -5 (mult x -2))", 10);
    both("(let x -1 y -1 (add x y))", -2);

    // Longer variable names, digits in names, names that merely start like keywords.
    both("(let a1 3 b2c 4 (mult a1 b2c))", 12);
    both("(let addend 6 (add addend 1))", 7);                     // starts with "add", is a variable
    both("(let letter 2 (mult letter letter))", 4);               // starts with "let"

    // 32-bit boundaries. The statement guarantees every intermediate fits in an int.
    both("(add 2147483646 1)", 2147483647);
    both("(add -2147483647 -1)", -2147483648);
    both("(mult 46341 46340)", 46341 * 46340);                    // 2147444940, just under INT_MAX

    {   // Deep nesting near the 2000-character limit: 150 nested lets, each shadowing x, the body
        // reading the innermost binding. This is where a scope chain that forgets to pop, or one
        // that copies the whole environment per level, shows up.
        const int depth = 150;
        string expr;
        for (int k = 0; k < depth; ++k) expr += "(let x " + to_string(k) + " ";
        expr += "x";
        expr += string(depth, ')');
        assert((int)expr.size() < 2000);
        assert(Solution().evaluate(expr) == depth - 1);
        assert(SolutionTokens().evaluate(expr) == depth - 1);
    }
    {   // A left-nested chain of adds, again near the length limit, to check the cursor never
        // backtracks: (add (add (add ... 1 1) 1) 1)
        const int depth = 240;
        string expr;
        for (int k = 0; k < depth; ++k) expr += "(add ";
        expr += "0";
        for (int k = 0; k < depth; ++k) expr += " 1)";
        assert((int)expr.size() < 2000);
        assert(Solution().evaluate(expr) == depth);
        assert(SolutionTokens().evaluate(expr) == depth);
    }
    puts("parse-lisp-expression: ok");
}
#endif
