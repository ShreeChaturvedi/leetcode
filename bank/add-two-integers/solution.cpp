// add-two-integers | LC 2235 | Easy | https://leetcode.com/problems/add-two-integers/
// Approaches: 1) XOR/carry loop without '+'  2) return num1 + num2  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: the operator. Time O(1), Space O(1). PRIMARY.
// Inputs are in [-100, 100], so the sum is in [-200, 200] and nothing can overflow int.
class Solution {
public:
    int sum(int num1, int num2) { return num1 + num2; }
};

// ===== Approach 1: add without '+'. Time O(bits), Space O(1). This is the only thing the
// problem can actually teach (it is LC 371 in disguise): a XOR b is the sum with every carry
// dropped, (a AND b) << 1 is exactly those carries, so repeat until no carry is left.
// The arithmetic runs on unsigned deliberately. On signed int, the intermediate carry can
// exceed INT_MAX, and signed overflow is undefined behaviour, so a UBSan build of the obvious
// signed version traps on negative inputs. Unsigned wraps by definition, and the final
// conversion back to int is well defined in C++20 (two's complement).
class SolutionBitwise {
public:
    int sum(int num1, int num2) {
        unsigned a = (unsigned)num1, b = (unsigned)num2;
        while (b) {
            unsigned carry = (a & b) << 1;
            a = a ^ b;
            b = carry;
        }
        return (int)a;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the two samples
        assert(Solution().sum(12, 5) == 17);
        assert(Solution().sum(-10, 4) == -6);
        assert(SolutionBitwise().sum(12, 5) == 17);
        assert(SolutionBitwise().sum(-10, 4) == -6);
    }
    {   // zero on either side, and a pair that cancels
        assert(Solution().sum(0, 0) == 0);
        assert(SolutionBitwise().sum(0, 0) == 0);
        assert(SolutionBitwise().sum(0, -100) == -100);
        assert(SolutionBitwise().sum(37, -37) == 0);
    }
    {   // the corners of the stated range
        assert(Solution().sum(100, 100) == 200);
        assert(Solution().sum(-100, -100) == -200);
        assert(SolutionBitwise().sum(100, 100) == 200);
        assert(SolutionBitwise().sum(-100, -100) == -200);
    }
    {   // every pair in [-100, 100]^2 against the operator
        for (int a = -100; a <= 100; ++a)
            for (int b = -100; b <= 100; ++b)
                assert(SolutionBitwise().sum(a, b) == a + b);
    }
    {   // well past the constraints: the bitwise loop still matches wherever int addition is
        // defined, including a sum that lands exactly on INT_MIN and INT_MAX
        assert(SolutionBitwise().sum(INT_MAX, 0) == INT_MAX);
        assert(SolutionBitwise().sum(INT_MIN, 0) == INT_MIN);
        assert(SolutionBitwise().sum(INT_MAX - 1, 1) == INT_MAX);
        assert(SolutionBitwise().sum(INT_MIN + 1, -1) == INT_MIN);
        assert(SolutionBitwise().sum(-1, 1) == 0);
        assert(SolutionBitwise().sum(1 << 30, 1 << 29) == (1 << 30) + (1 << 29));
    }
    puts("add-two-integers: ok");
}
#endif
