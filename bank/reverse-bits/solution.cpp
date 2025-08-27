// reverse-bits | LC 190 | Easy | https://leetcode.com/problems/reverse-bits/
// Approaches: 1) shift bits out of n and into the result <- primary  2) divide and conquer mask swaps
//             3) byte table, the answer to the "called many times" follow-up
// Also solved in Java: LeetCode's Java signature is int, not uint32_t, so every shift has to be the
// unsigned >>> or the sign bit smears. See Solution.java.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: pull the low bit off n, push it onto res. Time O(32), Space O(1). PRIMARY.
// Always run all 32 iterations. Stopping early when n hits 0 is wrong unless you also shift res by the
// remaining count, because the trailing zeros of the input are leading zeros of the output.
class Solution {
public:
    uint32_t reverseBits(uint32_t n) {
        uint32_t res = 0;
        for (int i = 0; i < 32; ++i) {
            res = (res << 1) | (n & 1u);
            n >>= 1;
        }
        return res;
    }
};

// ===== Approach 2: divide and conquer, 5 mask-and-swap rounds. Time O(log 32) = 5 steps, Space O(1).
// Swap adjacent bits, then adjacent pairs, nibbles, bytes, halves. Each round is branch-free.
class SolutionSwap {
public:
    uint32_t reverseBits(uint32_t n) {
        n = ((n & 0xaaaaaaaau) >> 1)  | ((n & 0x55555555u) << 1);   // bits
        n = ((n & 0xccccccccu) >> 2)  | ((n & 0x33333333u) << 2);   // pairs
        n = ((n & 0xf0f0f0f0u) >> 4)  | ((n & 0x0f0f0f0fu) << 4);   // nibbles
        n = ((n & 0xff00ff00u) >> 8)  | ((n & 0x00ff00ffu) << 8);   // bytes
        n = (n >> 16) | (n << 16);                                  // halves
        return n;
    }
};

// ===== Approach 3: precomputed byte-reversal table. The follow-up asks what changes if the function is
// called many times: pay 256 entries once, then each call is 4 lookups. Time O(1) with a tiny constant.
class SolutionTable {
public:
    uint32_t reverseBits(uint32_t n) {
        static const array<uint8_t, 256> tbl = build();
        return (uint32_t)tbl[n & 0xff] << 24 | (uint32_t)tbl[(n >> 8) & 0xff] << 16 |
               (uint32_t)tbl[(n >> 16) & 0xff] << 8 | (uint32_t)tbl[(n >> 24) & 0xff];
    }

private:
    static array<uint8_t, 256> build() {
        array<uint8_t, 256> t{};
        for (int i = 0; i < 256; ++i) {
            uint8_t v = 0;
            for (int b = 0; b < 8; ++b) v = (uint8_t)((v << 1) | ((i >> b) & 1));
            t[i] = v;
        }
        return t;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(uint32_t n, uint32_t want) {
    assert(Solution().reverseBits(n) == want);
    assert(SolutionSwap().reverseBits(n) == want);
    assert(SolutionTable().reverseBits(n) == want);
}
int main() {
    check(0b00000010100101000001111010011100u, 0b00111001011110000010100101000000u);  // sample 1
    check(0b11111111111111111111111111111101u, 0b10111111111111111111111111111111u);  // sample 2
    check(0u, 0u);
    check(0xffffffffu, 0xffffffffu);                 // all ones is its own reverse
    check(1u, 0x80000000u);                          // low bit to high bit
    check(0x80000000u, 1u);                          // high bit to low bit
    check(2u, 0x40000000u);                          // trailing zeros must become leading zeros:
    check(0x00000004u, 0x20000000u);                 // the case an early-exit loop gets wrong
    check(0x0000ffffu, 0xffff0000u);                 // half and half
    for (int i = 0; i < 32; ++i)                     // every single-bit input
        check(1u << i, 1u << (31 - i));
    {                                                // reversing twice is the identity, checked on a
        mt19937 rng(12345);                          // spread of random values
        for (int t = 0; t < 20000; ++t) {
            uint32_t n = rng();
            uint32_t r = Solution().reverseBits(n);
            assert(SolutionSwap().reverseBits(n) == r);
            assert(SolutionTable().reverseBits(n) == r);
            assert(Solution().reverseBits(r) == n);
        }
    }
    puts("reverse-bits: ok");
}
#endif
