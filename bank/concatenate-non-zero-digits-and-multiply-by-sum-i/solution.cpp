// concatenate-non-zero-digits-and-multiply-by-sum-i | LC 3754 | Easy
// https://leetcode.com/problems/concatenate-non-zero-digits-and-multiply-by-sum-i/
// Approaches: 1) string scan  <- primary  2) pure arithmetic, no allocation
// Drop every zero digit of n, keeping order, to get x. Return x * (sum of x's digits).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: scan the decimal string. Time O(digits), Space O(digits). PRIMARY.
// n <= 10^9 so x <= 999999999 and sum <= 81; the product reaches 80999999919, which overflows a
// 32-bit int. That is why the signature returns long long. n = 0 gives x = 0 and sum = 0 -> 0.
class Solution {
public:
    long long sumAndMultiply(int n) {
        long long x = 0, sum = 0;
        for (char c : to_string(n)) {
            if (c == '0') continue;                    // zeros contribute to neither x nor sum
            x = x * 10 + (c - '0');
            sum += c - '0';
        }
        return x * sum;
    }
};

// ===== Approach 2: arithmetic only. Time O(digits), Space O(1).
// Peeling digits with %10 walks right to left, which would reverse x. Fix it by placing each kept
// digit at the next power of ten instead of shifting x: order is preserved without a buffer.
class SolutionMath {
public:
    long long sumAndMultiply(int n) {
        long long x = 0, sum = 0, place = 1;
        if (n == 0) return 0;                          // the loop below would not run
        while (n > 0) {
            int d = n % 10;
            n /= 10;
            if (d == 0) continue;
            x += (long long)d * place;
            place *= 10;
            sum += d;
        }
        return x * sum;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, long long want) {
    assert(Solution().sumAndMultiply(n) == want);
    assert(SolutionMath().sumAndMultiply(n) == want);
}
int main() {
    check(10203004, 12340);                            // sample 1: x = 1234, sum = 10
    check(1000, 1);                                    // sample 2: x = 1, sum = 1
    check(0, 0);                                       // lower bound: no non-zero digits, x = 0
    check(5, 25);                                      // single digit: 5 * 5
    check(1000000000, 1);                              // upper bound 10^9: x = 1, sum = 1
    check(999999999, 80999999919LL);                   // largest product, overflows 32-bit int
    check(120, 12 * 3);                                // trailing zero dropped: x = 12, sum = 3
    check(1234, 1234LL * 10);                          // no zeros to drop
    check(101010101, 11111 * 5);                       // interleaved zeros: x = 11111, sum = 5
    check(900000009, 99LL * 18);                       // zeros only in the middle
    {                                                  // every n with <= 4 digits, brute-forced
        for (int n = 0; n <= 9999; ++n) {
            string d = to_string(n), kept;
            for (char c : d) if (c != '0') kept += c;
            long long x = kept.empty() ? 0 : stoll(kept), s = 0;
            for (char c : kept) s += c - '0';
            check(n, x * s);
        }
    }
    puts("concatenate-non-zero-digits-and-multiply-by-sum-i: ok");
}
#endif
