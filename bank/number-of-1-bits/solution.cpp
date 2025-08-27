// number-of-1-bits | LC 191 | Easy | https://leetcode.com/problems/number-of-1-bits/
// Approaches: 1) Brian Kernighan, n &= n - 1 <- primary  2) shift and mask all 32 positions
//             3) __builtin_popcount / std::popcount
// Signature note: LeetCode now states `int hammingWeight(int n)` with 1 <= n <= 2^31 - 1, so n is
// always positive. Older copies of the problem use `int hammingWeight(uint32_t n)`; the bodies below
// are unchanged either way since they immediately convert to unsigned.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Brian Kernighan. Time O(popcount(n)), Space O(1). PRIMARY.
// n - 1 flips the lowest set bit to 0 and turns every bit below it into 1, so n & (n - 1) clears
// exactly one set bit per iteration. Loops k times for k set bits, not 32.
// The unsigned copy matters: with the int signature a negative n would loop forever on the arithmetic
// shift in approach 2, and n - 1 at INT_MIN is signed overflow.
class Solution {
public:
    int hammingWeight(int n) {
        unsigned u = (unsigned)n;
        int count = 0;
        while (u) { u &= u - 1; ++count; }
        return count;
    }
};

// ===== Approach 2: check every position. Time O(32), Space O(1). Constant work regardless of input.
class SolutionShift {
public:
    int hammingWeight(int n) {
        unsigned u = (unsigned)n;
        int count = 0;
        for (int i = 0; i < 32; ++i) count += (u >> i) & 1u;    // unsigned shift: no sign smear
        return count;
    }
};

// ===== Approach 3: let the hardware do it. Compiles to a single POPCNT instruction on x86-64.
// std::popcount (C++20) is the portable spelling and requires an unsigned argument.
class SolutionBuiltin {
public:
    int hammingWeight(int n) { return popcount((unsigned)n); }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, int want) {
    assert(Solution().hammingWeight(n) == want);
    assert(SolutionShift().hammingWeight(n) == want);
    assert(SolutionBuiltin().hammingWeight(n) == want);
}
int main() {
    check(11, 3);                                    // sample 1: 1011
    check(128, 1);                                   // sample 2: 10000000
    check(2147483645, 30);                           // sample 3: 0b0111...1101, n at the stated max
    check(1, 1);                                     // n = 1, the stated minimum
    check(INT_MAX, 31);                              // all 31 value bits set
    check(-1, 32);                                   // outside the stated range, but the uint32_t form
    check(INT_MIN, 1);                               // of this problem allows it: sign bit handling
    for (int i = 0; i < 31; ++i) check(1 << i, 1);   // every single-bit positive input
    for (int n = 1; n <= 100000; ++n)                // cross-check against the builtin over a range
        assert(Solution().hammingWeight(n) == popcount((unsigned)n));
    puts("number-of-1-bits: ok");
}
#endif
