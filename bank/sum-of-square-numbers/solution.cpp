// sum-of-square-numbers | LC 633 | Medium | https://leetcode.com/problems/sum-of-square-numbers/
// Approaches: 1) two pointers over a in [0, sqrt(c)] and b shrinking, O(sqrt c)  <- primary
//             2) Fermat's two-square theorem via trial division, O(sqrt c) with early exit
//
// "Two integers a and b" means non-negative here: c = 0 is a legal input and its only witness
// is 0*0 + 0*0, and a perfect square like 4 needs b = 0. So a starts at 0, not 1.
//
// OVERFLOW IS THE WHOLE TRAP. c goes up to 2^31-1, so sqrt(c) reaches 46340 and the loop tries
// a = 46341, whose square is 2147488281 and does not fit in a signed int. Every square and
// every sum below is computed in long long. sqrt() on a double is also not to be trusted at
// this magnitude, hence the explicit correction of the initial b.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers. Time O(sqrt c), Space O(1). PRIMARY.
// a*a + b*b is increasing in a and in b, so from (a, b) either the sum is right, or it is too
// small and only a larger a can help, or too big and only a smaller b can. a <= b is the
// stopping condition: past it every pair has already been considered in the other order.
class Solution {
public:
    bool judgeSquareSum(int c) {
        long long b = (long long)sqrtl((long double)c);
        while (b > 0 && b * b > c) --b;                     // guard against sqrtl rounding up
        while ((b + 1) * (b + 1) <= c) ++b;                 // and against it rounding down
        long long a = 0;
        while (a <= b) {
            long long s = a * a + b * b;
            if (s == c) return true;
            if (s < c) ++a; else --b;
        }
        return false;
    }
};

// ===== Approach 2: Fermat's theorem on sums of two squares. Time O(sqrt c), Space O(1).
// A positive integer is a sum of two squares exactly when every prime congruent to 3 mod 4
// appears in its factorization to an even power. Trial division to sqrt(c) with an early
// return, so on a number like 3 * anything it stops immediately instead of scanning 46340
// candidates. The leftover after the loop is 1 or a single prime.
class SolutionFermat {
public:
    bool judgeSquareSum(int c) {
        if (c == 0) return true;                            // 0 = 0^2 + 0^2; the theorem is for c > 0
        long long n = c;
        for (long long d = 2; d * d <= n; ++d) {
            if (n % d) continue;
            int e = 0;
            while (n % d == 0) { n /= d; ++e; }
            if (d % 4 == 3 && (e % 2)) return false;
        }
        return n % 4 != 3;                                  // n is 1 or a prime, exponent 1
    }
};

#ifndef LEETCODE_SUBMIT
// Independent oracle: scan a upward and test whether c - a*a is a perfect square.
static bool oracle(long long c) {
    for (long long a = 0; a * a <= c; ++a) {
        long long r = c - a * a;
        long long s = (long long)sqrtl((long double)r);
        while (s > 0 && s * s > r) --s;
        while ((s + 1) * (s + 1) <= r) ++s;
        if (s * s == r) return true;
    }
    return false;
}

static void both(int c, bool want) {
    assert(oracle(c) == want);                              // the hand-written expectation, checked
    assert(Solution().judgeSquareSum(c) == want);
    assert(SolutionFermat().judgeSquareSum(c) == want);
}

int main() {
    // Samples.
    both(5, true);                                          // 1 + 4
    both(3, false);

    // Lower edge. c = 0 is in range and needs a = b = 0; c = 1, 2, 4 cover b = 0 and a = b.
    both(0, true);
    both(1, true);                                          // 0 + 1
    both(2, true);                                          // 1 + 1
    both(4, true);                                          // 0 + 4
    both(6, false);
    both(7, false);                                         // 7 is 3 mod 4 and prime

    // Powers of a 3-mod-4 prime: even exponent works, odd does not. 9 = 0 + 9, 27 does not.
    both(9, true);
    both(27, false);
    both(45, true);                                         // 9 * 5 = 36 + 9
    both(21, false);                                        // 3 * 7, both 3 mod 4, odd powers

    // Exhaustive agreement with the oracle on a dense prefix, which is where a wrong stopping
    // condition or an off-by-one on b shows up.
    for (int c = 0; c <= 20000; ++c) {
        bool w = oracle(c);
        assert(Solution().judgeSquareSum(c) == w);
        assert(SolutionFermat().judgeSquareSum(c) == w);
    }

    // Top of the range. Each of these makes an int-typed square overflow.
    both(2147483647, false);                                // 2^31-1 is prime and 3 mod 4
    both(2147483629, true);                                 // largest prime 1 mod 4 below 2^31: 12925^2 + 44502^2
    both(2147395600, true);                                 // 46340^2, the largest square in range, b=0 case
    both(2147392921, true);                                 // 300^2 + 46339^2
    both(2147483646, false);
    both(2147483645, false);

    // Just above and below the largest square, to pin the initial b correction.
    both(2147395599, false);
    both(2147395601, true);                                 // 46340^2 + 1
    assert(oracle(2147395601));

    // Worst case for approach 1: no answer and the pointers must walk the whole range. The
    // 46340-iteration loop has to be fast, and approach 2 must not be quadratic either.
    { auto t0 = chrono::steady_clock::now();
      for (int i = 0; i < 50; ++i) assert(Solution().judgeSquareSum(2147483647) == false);
      auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - t0).count();
      assert(ms < 2000); }

    puts("sum-of-square-numbers: ok");
}
#endif
