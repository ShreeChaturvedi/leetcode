// reverse-integer | LC 7 | Medium | https://leetcode.com/problems/reverse-integer/
// Approaches: 1) digit loop with a pre-multiply overflow guard O(log x)  <- primary
//             2) accumulate in int64 then range-check (only legal where 64-bit ints exist)
// Also in Python: there are no fixed-width ints there, so the guard disappears and floor division
// breaks the negative case. Different code, not just different syntax. See solution.py.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: digit loop, check before multiplying. Time O(log x), Space O(1). PRIMARY.
// The problem forbids a 64-bit intermediate, so the overflow test has to happen BEFORE r * 10 + d.
// C++ truncates division toward zero, so x % 10 keeps the sign of x and the negative case needs no
// special handling: it accumulates a negative r and trips the INT_MIN guard instead.
// INT_MAX = 2147483647 and INT_MIN = -2147483648, hence the 7 and the -8.
class Solution {
public:
    int reverse(int x) {
        int r = 0;
        while (x != 0) {
            int d = x % 10;                               // sign follows x
            x /= 10;
            if (r > INT_MAX / 10 || (r == INT_MAX / 10 && d > 7)) return 0;
            if (r < INT_MIN / 10 || (r == INT_MIN / 10 && d < -8)) return 0;
            r = r * 10 + d;
        }
        return r;
    }
};

// ===== Approach 2: accumulate in int64, range-check once. Time O(log x), Space O(1).
// Shorter and harder to get wrong, but it leans on a wider integer type than the answer, which the
// problem statement explicitly disallows ("assume the environment does not allow 64-bit integers").
// Kept because it is what you write in Java or C# when the constraint is not there.
class SolutionWide {
public:
    int reverse(int x) {
        long long r = 0;
        while (x != 0) {
            r = r * 10 + x % 10;
            x /= 10;
        }
        return (r < INT_MIN || r > INT_MAX) ? 0 : (int)r;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    for (int x : {123, -123, 120, 0, 7, -7, 100, 1534236469, -1534236469, INT_MAX, INT_MIN,
                  1463847412, -1463847412, 2147447412})   // the two approaches must agree everywhere
        assert(Solution().reverse(x) == SolutionWide().reverse(x));
    assert(Solution().reverse(123) == 321);               // sample 1
    assert(Solution().reverse(-123) == -321);             // sample 2
    assert(Solution().reverse(120) == 21);                // sample 3, trailing zero disappears
    assert(Solution().reverse(0) == 0);                   // zero
    assert(Solution().reverse(7) == 7);                   // single digit
    assert(Solution().reverse(-7) == -7);                 // single negative digit
    assert(Solution().reverse(100) == 1);                 // several trailing zeros
    assert(Solution().reverse(1534236469) == 0);          // classic overflow case
    assert(Solution().reverse(-1534236469) == 0);         // overflow, negative side
    assert(Solution().reverse(INT_MAX) == 0);             // 7463847412 does not fit
    assert(Solution().reverse(INT_MIN) == 0);             // -8463847412 does not fit
    assert(Solution().reverse(1463847412) == 2147483641); // largest reversal that still fits
    assert(Solution().reverse(-1463847412) == -2147483641);
    assert(Solution().reverse(2147447412) == 2147447412); // palindrome at the top of the range
    {                                                     // round trip: reversing twice restores x when no zeros
        for (int x = 1; x <= 99999; ++x) {
            if (x % 10 == 0) continue;
            assert(Solution().reverse(Solution().reverse(x)) == x);
        }
    }
    puts("reverse-integer: ok");
}
#endif
