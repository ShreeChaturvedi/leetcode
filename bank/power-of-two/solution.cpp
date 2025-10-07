// power-of-two | LC 231 | Easy | https://leetcode.com/problems/power-of-two/
// Approaches: 1) divide by 2 in a loop  2) n & (n-1) clears the lowest set bit  <- primary
// Constraints: -2^31 <= n <= 2^31 - 1, so n can be negative and can be INT_MIN.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: bit trick. Time O(1), Space O(1). PRIMARY.
// A power of two has exactly one set bit, and n & (n-1) clears the lowest set bit, so the result
// is 0 iff there was only one. The n > 0 test is not decoration: it rejects 0 (whose n & (n-1) is
// also 0) and every negative, and it short-circuits before n - 1 can overflow at INT_MIN.
class Solution {
public:
    bool isPowerOfTwo(int n) {
        return n > 0 && (n & (n - 1)) == 0;
    }
};

// ===== Approach 1: strip factors of 2. Time O(log n), Space O(1). The derivation.
class SolutionLoop {
public:
    bool isPowerOfTwo(int n) {
        if (n <= 0) return false;
        while (n % 2 == 0) n /= 2;
        return n == 1;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, bool want) {
    assert(Solution().isPowerOfTwo(n) == want);
    assert(SolutionLoop().isPowerOfTwo(n) == want);
}
int main() {
    check(1, true);                                   // sample 1: 2^0
    check(16, true);                                  // sample 2
    check(3, false);                                  // sample 3
    check(0, false);                                  // 0 & -1 == 0, the trap in approach 2
    check(-16, false);                                // negative power of two is still not one
    check(INT_MIN, false);                            // one set bit, but negative; n-1 would overflow
    check(1 << 30, true);                             // largest power of two that fits in int
    check(INT_MAX, false);                            // all bits set
    for (int e = 0, p = 1; e <= 30; ++e, p <<= 1) {   // every power of two, and its neighbours
        check(p, true);
        if (p > 2) check(p - 1, false);               // p - 1 is itself a power of two at p == 2
        if (p > 1 && p < (1 << 30)) check(p + 1, false);  // p + 1 is a power of two at p == 1
    }
    puts("power-of-two: ok");
}
#endif
