// powx-n | LC 50 | Medium | https://leetcode.com/problems/powx-n/
// Approaches: 1) iterative binary exponentiation O(log n) <- primary  2) recursive halving O(log n)
// The whole problem is one trap: n can be INT_MIN, and -INT_MIN does not fit in an int.
// Widen to long long BEFORE negating. `int e = -n;` is signed overflow, i.e. undefined behavior.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary exponentiation over the bits of |n|. Time O(log n), Space O(1). PRIMARY.
// x^n = product of x^(2^k) over the set bits k of n. Square the base once per bit.
class Solution {
public:
    double myPow(double x, int n) {
        long long e = n;                      // widen first: |INT_MIN| = 2147483648 > INT_MAX
        bool inv = e < 0;
        if (inv) e = -e;
        double result = 1.0;
        while (e > 0) {
            if (e & 1) result *= x;
            x *= x;                           // may overflow to inf; 1/inf == 0, which is the wanted answer
            e >>= 1;
        }
        return inv ? 1.0 / result : result;
    }
};

// ===== Approach 2: recursive halving. Time O(log n), Space O(log n) stack.
// half = x^(e/2) computed once, not twice. Calling go(e/2) * go(e/2) is the classic slip that
// turns this back into O(n).
class SolutionRecursive {
public:
    double myPow(double x, int n) {
        long long e = n;
        return e < 0 ? 1.0 / go(x, -e) : go(x, e);
    }
private:
    double go(double x, long long e) {
        if (e == 0) return 1.0;
        double half = go(x, e / 2);
        return (e & 1) ? half * half * x : half * half;
    }
};

// ===== Approach 3: multiply n times. Time O(|n|), Space O(1). TLEs at n = 2^31 - 1; kept to name
// what binary exponentiation buys. Only tested on small exponents.
class SolutionLinear {
public:
    double myPow(double x, int n) {
        long long e = n;
        bool inv = e < 0;
        if (inv) e = -e;
        double result = 1.0;
        while (e-- > 0) result *= x;
        return inv ? 1.0 / result : result;
    }
};

#ifndef LEETCODE_SUBMIT
static bool nearly(double a, double b, double eps = 1e-9) {
    return fabs(a - b) <= eps * max(1.0, fabs(b));        // never compare doubles with ==
}
static void check(double x, int n, double want) {
    assert(nearly(Solution().myPow(x, n), want));
    assert(nearly(SolutionRecursive().myPow(x, n), want));
}
int main() {
    check(2.0, 10, 1024.0);                               // sample 1
    check(2.1, 3, 9.261);                                 // sample 2
    check(2.0, -2, 0.25);                                 // sample 3, negative exponent
    check(1.0, 0, 1.0);                                   // e == 0, the recursion base case
    check(0.0, 5, 0.0);                                   // x == 0
    check(-2.0, 3, -8.0);                                 // negative base, odd exponent keeps the sign
    check(-2.0, 4, 16.0);                                 // negative base, even exponent

    // The gotcha: n = INT_MIN. Negating it as an int is UB; as a long long it is 2147483648.
    check(1.0, INT_MIN, 1.0);
    check(-1.0, INT_MIN, 1.0);                            // INT_MIN is even, so the sign cancels
    check(2.0, INT_MIN, 0.0);                             // 2^2147483648 overflows to inf, 1/inf == 0
    check(0.5, INT_MAX, 0.0);                             // underflows to 0 from the other side
    assert(isinf(Solution().myPow(2.0, INT_MAX)));       // and overflows to +inf going up

    for (int n = -12; n <= 12; ++n)                       // the linear version agrees on small |n|
        assert(nearly(Solution().myPow(1.7, n), SolutionLinear().myPow(1.7, n), 1e-12));
    puts("powx-n: ok");
}
#endif
