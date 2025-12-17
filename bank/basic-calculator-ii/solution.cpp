// basic-calculator-ii | LC 227 | Medium | https://leetcode.com/problems/basic-calculator-ii/
// Approaches: 1) one pass, carry the last term, fold it on the next +/- O(1) space  <- primary
//             2) stack of signed terms, sum at the end O(n) space. The version to reason with.
// C++ only: character scanning plus integer division truncating toward zero, which C++ and Java
// and Python-with-int() all agree on once you keep operands non-negative.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: running total + last term. Time O(n), Space O(1). PRIMARY.
// Precedence with only + - * / needs no parser. Split the expression into additive TERMS, where a
// term is a run of * and / . Keep two numbers:
//     total = everything already finalized,  prev = the current term, still open to * and /.
// On + or - the current term can never change again, so fold it into total and start a new one.
// On * or / the previous term is retracted and replaced by prev*num or prev/num.
//
// Details that actually bite:
//   - a single integer can be 2^31 - 1, and intermediate terms are not bounded by the answer, so
//     every accumulator is long long. Parsing into int overflows on the literal alone.
//   - '/' truncates toward zero. C++ integer division already does that, and because prev carries
//     the sign of the term while num is always non-negative, "1-5/2" gives prev=-5, -5/2 = -2,
//     total 1 + (-2) = -1, which matches the required 1 - (5/2) = -1. Floor division would give -3.
//   - spaces can appear anywhere, including between the digits and the operator, never inside a
//     number. Skipping them with isdigit-driven parsing handles that for free.
//   - the operator variable starts at '+' so the first number is folded in as a positive term.
class Solution {
public:
    int calculate(string s) {
        long long total = 0, prev = 0, num = 0;
        char op = '+';
        for (size_t i = 0; i <= s.size(); ++i) {
            if (i < s.size() && isdigit((unsigned char)s[i])) {
                num = num * 10 + (s[i] - '0');
                continue;
            }
            if (i < s.size() && s[i] == ' ') continue;
            // i is an operator or the end of the string: the pending number is complete.
            switch (op) {
                case '+': total += prev; prev = num;  break;
                case '-': total += prev; prev = -num; break;
                case '*': prev *= num;                break;
                case '/': prev /= num;                break;   // truncates toward zero
            }
            if (i < s.size()) op = s[i];
            num = 0;
        }
        return (int)(total + prev);
    }
};

// ===== Approach 2: stack of signed terms. Time O(n), Space O(n).
// Identical logic with the term stack made explicit: + and - push, * and / pop-modify-push, and
// the answer is the sum of the stack. Slower and heavier, but it is the shape that extends: add
// parentheses (LC 224 / 772) and this stack is already the right data structure while the O(1)
// version has to be rewritten.
class SolutionStack {
public:
    int calculate(string s) {
        vector<long long> st;
        long long num = 0;
        char op = '+';
        for (size_t i = 0; i <= s.size(); ++i) {
            if (i < s.size() && isdigit((unsigned char)s[i])) {
                num = num * 10 + (s[i] - '0');
                continue;
            }
            if (i < s.size() && s[i] == ' ') continue;
            switch (op) {
                case '+': st.push_back(num);  break;
                case '-': st.push_back(-num); break;
                case '*': st.back() *= num;   break;
                case '/': st.back() /= num;   break;
            }
            if (i < s.size()) op = s[i];
            num = 0;
        }
        return (int)accumulate(st.begin(), st.end(), 0LL);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, int want) {
    assert(Solution().calculate(s) == want);
    assert(SolutionStack().calculate(s) == want);
}

int main() {
    check("3+2*2", 7);                     // sample 1
    check(" 3/2 ", 1);                     // sample 2, truncation
    check(" 3+5 / 2 ", 5);                 // sample 3, spaces around the operator
    check("42", 42);                       // no operator at all
    check("0", 0);
    check("1-1", 0);
    check("14-3/2", 13);                   // 3/2 = 1, not 1.5 and not 2
    check("1-5/2", -1);                    // truncation toward zero, NOT floor (-3 would be wrong)
    check("2*3*4", 24);
    check("100/3/3", 11);                  // left to right: 33 then 11, not 100/(3/3)=100
    check("1+2*5/3+6/4*2", 6);             // 1 + 10/3=3 + 1*2=2  ->  6
    check("2-3*4", -10);                   // a negative term from a product
    check("0-2147483647", -2147483647);    // 32-bit low end
    check("2147483647", 2147483647);       // a single literal at 2^31 - 1: int parsing overflows here
    check("2147483647+0*5", 2147483647);
    check("2147483647*1-2147483647", 0);   // a term at the 32-bit limit that cancels
    check("1000000*1000000/1000000", 1000000);  // intermediate 1e12 overflows int, answer does not
    check("0*100000+7", 7);
    check("10/3*3", 9);                    // truncation is not undone by the multiply

    {   // n at the stated limit, 3 * 10^5 characters. "1+1+1+..." must be linear; anything
        // quadratic times out here.
        string s = "1";
        while (s.size() + 2 <= 300000) s += "+1";
        assert((int)s.size() <= 300000);
        int terms = (int)(s.size() + 1) / 2;
        check(s, terms);
    }
    {   // same length, all of it * and /, so every step touches the current term
        string s = "1000000000";
        while (s.size() + 4 <= 300000) s += "*3/3";
        check(s, 1000000000);
    }
    {   // random expressions cross-checked against a two-pass reference evaluator
        mt19937 rng(227);
        auto reference = [](const vector<long long>& nums, const vector<char>& ops) {
            vector<long long> st{nums[0]};
            for (size_t i = 0; i < ops.size(); ++i) {
                long long v = nums[i + 1];
                switch (ops[i]) {
                    case '+': st.push_back(v);  break;
                    case '-': st.push_back(-v); break;
                    case '*': st.back() *= v;   break;
                    case '/': st.back() /= v;   break;
                }
            }
            return accumulate(st.begin(), st.end(), 0LL);
        };
        const string OPS = "+-*/";
        for (int trial = 0; trial < 3000; ++trial) {
            int n = 1 + (int)(rng() % 8);
            vector<long long> nums{(long long)(rng() % 50)};
            vector<char> ops;
            string s = to_string(nums[0]);
            for (int i = 0; i < n; ++i) {
                char op = OPS[rng() % 4];
                long long v = (long long)(rng() % 50);
                if ((op == '/' ) && v == 0) v = 1;                     // no division by zero
                ops.push_back(op);
                nums.push_back(v);
                s += string(rng() % 2, ' ') + op + string(rng() % 2, ' ') + to_string(v);
            }
            check(s, (int)reference(nums, ops));
        }
    }
    puts("basic-calculator-ii: ok");
}
#endif
