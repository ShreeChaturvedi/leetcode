// reverse-bits | LC 190 | Easy | https://leetcode.com/problems/reverse-bits/
// Earns a Java file: Java has no unsigned 32-bit type, so LeetCode's Java signature is
// `public int reverseBits(int n)` and the input arrives as a signed int. Every shift here must be the
// logical `>>>`. With the arithmetic `>>`, a negative n (sign bit set) shifts in copies of the sign
// bit forever and the loop reads 1s that are not there. The C++ uint32_t version has no such hazard,
// which is exactly the language-forced difference this file exists to record.

public class Solution {
    // ===== Approach 1: shift out of n, shift into res. Time O(32), Space O(1). PRIMARY.
    public int reverseBits(int n) {
        int res = 0;
        for (int i = 0; i < 32; i++) {
            res = (res << 1) | (n & 1);
            n >>>= 1;                       // >>> not >>: no sign extension
        }
        return res;
    }

    public static void main(String[] args) {
        check(0b00000010100101000001111010011100, 0b00111001011110000010100101000000);  // sample 1
        check(0b11111111111111111111111111111101, 0b10111111111111111111111111111111);  // sample 2
        check(0, 0);
        check(-1, -1);                      // 0xFFFFFFFF: the input that hangs/corrupts with >>
        check(1, Integer.MIN_VALUE);        // low bit to the sign bit
        check(Integer.MIN_VALUE, 1);        // sign bit to the low bit
        check(2, 0x40000000);               // trailing zeros must land as leading zeros
        check(0x0000FFFF, 0xFFFF0000);
        for (int i = 0; i < 32; i++) {      // every single-bit input, including i = 31 (negative)
            check(1 << i, 1 << (31 - i));
        }
        java.util.Random rng = new java.util.Random(12345);
        for (int t = 0; t < 20000; t++) {   // both approaches agree; reversing twice is the identity
            int n = rng.nextInt();
            int r = new Solution().reverseBits(n);
            assert new SolutionSwap().reverseBits(n) == r : "swap mismatch on " + n;
            assert new Solution().reverseBits(r) == n : "not an involution on " + n;
        }
        System.out.println("reverse-bits: ok");
    }

    private static void check(int n, int want) {
        assert new Solution().reverseBits(n) == want : "loop failed on " + n;
        assert new SolutionSwap().reverseBits(n) == want : "swap failed on " + n;
    }
}

// ===== Approach 2: divide and conquer, 5 mask-and-swap rounds, branch-free.
// Same >>> obligation: the right shifts move real bits, not sign copies.
class SolutionSwap {
    public int reverseBits(int n) {
        n = ((n & 0xAAAAAAAA) >>> 1)  | ((n & 0x55555555) << 1);   // bits
        n = ((n & 0xCCCCCCCC) >>> 2)  | ((n & 0x33333333) << 2);   // pairs
        n = ((n & 0xF0F0F0F0) >>> 4)  | ((n & 0x0F0F0F0F) << 4);   // nibbles
        n = ((n & 0xFF00FF00) >>> 8)  | ((n & 0x00FF00FF) << 8);   // bytes
        n = (n >>> 16) | (n << 16);                                // halves
        return n;
    }
}
