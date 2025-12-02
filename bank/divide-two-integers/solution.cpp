// divide-two-integers | LC 29 | Medium | https://leetcode.com/problems/divide-two-integers/
// Approaches: 1) shift-and-subtract long division in 64-bit  <- primary  2) same, but staying inside
//             32 bits by working in negative space (the version that ports to a language with no int64)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary long division. Time O(32), Space O(1). PRIMARY.
// Repeated subtraction is O(quotient) and TLEs on INT_MIN / 1. Instead subtract the largest
// b << shift that still fits, high bit first: that reconstructs the quotient one bit at a time,
// which is exactly what a hardware divider does.
//
// Two traps, and they are the whole problem:
//   - INT_MIN / -1 is 2^31, one past INT_MAX, and is the only overflowing quotient. Clamp it first.
//   - abs(INT_MIN) does not fit in an int, so the magnitudes must live in a wider type.
// Only <<, >>, +, - are used, never *, /, or %.
class Solution {
public:
    int divide(int dividend, int divisor) {
        if (dividend == INT_MIN && divisor == -1) return INT_MAX;   // the one overflow case

        long long a = dividend, b = divisor;
        bool neg = (a < 0) != (b < 0);
        if (a < 0) a = -a;
        if (b < 0) b = -b;

        long long q = 0;
        for (int shift = 31; shift >= 0; --shift) {
            if ((a >> shift) >= b) {        // b << shift fits into what is left of a
                a -= b << shift;
                q += 1LL << shift;
            }
        }
        return (int)(neg ? -q : q);
    }
};

// ===== Approach 2: no 64-bit type. Time O(32), Space O(1).
// Everything is pushed into the negative half of int, which is the wider half: -2^31 exists but
// +2^31 does not. Doubling the divisor is guarded by cur >= INT_MIN >> 1 so cur + cur cannot
// underflow, and the quotient is accumulated negative for the same reason (INT_MIN / 1 needs a
// running total of -2^31, which a positive accumulator could not hold).
class SolutionNoWiden {
public:
    int divide(int dividend, int divisor) {
        if (dividend == INT_MIN && divisor == -1) return INT_MAX;

        bool neg = (dividend < 0) != (divisor < 0);
        int a = dividend > 0 ? -dividend : dividend;    // both operands now <= 0
        int b = divisor  > 0 ? -divisor  : divisor;

        int q = 0;                                      // counted downward
        while (a <= b) {                                // i.e. |a| >= |b|, another subtraction fits
            int cur = b, mult = -1;
            while (cur >= (INT_MIN >> 1) && cur + cur >= a) { cur += cur; mult += mult; }
            a -= cur;
            q += mult;
        }
        // q <= 0 here. -q is only taken when the answer is positive, so it is at most INT_MAX.
        return neg ? q : -q;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int a, int b, int want) {
    assert(Solution().divide(a, b) == want);
    assert(SolutionNoWiden().divide(a, b) == want);
}
int main() {
    check(10, 3, 3);                            // sample 1, truncates toward zero
    check(7, -3, -2);                           // sample 2, negative truncates toward zero, not down
    check(INT_MIN, -1, INT_MAX);                // the clamp: true answer 2^31 does not fit
    check(INT_MIN, 1, INT_MIN);                 // largest magnitude that does fit
    check(INT_MIN, -2, 1073741824);             // 2^30, positive result from two negatives
    check(INT_MIN, INT_MIN, 1);
    check(INT_MAX, 1, INT_MAX);
    check(INT_MAX, INT_MIN, 0);                 // |dividend| < |divisor|
    check(1, INT_MIN, 0);
    check(0, -7, 0);
    check(-7, 1, -7);
    check(1, 1, 1);
    check(-2147483648, 2, -1073741824);
    check(-1, 1, -1);
    check(2, 2, 1);
    check(3, 2, 1);
    check(-3, 2, -1);                           // -1.5 truncates to -1, not -2
    check(2147483647, 2, 1073741823);

    // Exhaustive small cross-check against the built-in operator, which truncates the same way.
    for (int a = -60; a <= 60; ++a)
        for (int b = -12; b <= 12; ++b)
            if (b != 0) check(a, b, a / b);

    // Boundary sweep: every operand near the ends of the range, both signs.
    for (int a : {INT_MIN, INT_MIN + 1, -1, 0, 1, INT_MAX - 1, INT_MAX})
        for (int b : {INT_MIN, INT_MIN + 1, -3, -1, 1, 3, INT_MAX - 1, INT_MAX}) {
            long long want = (long long)a / b;
            if (want > INT_MAX) want = INT_MAX;
            check(a, b, (int)want);
        }
    puts("divide-two-integers: ok");
}
#endif
