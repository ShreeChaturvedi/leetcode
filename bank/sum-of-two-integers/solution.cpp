// sum-of-two-integers | LC 371 | Medium | https://leetcode.com/problems/sum-of-two-integers/
// Approaches: 1) iterative carry propagation <- primary  2) the same recurrence written recursively
// Also solved in Python: unbounded ints make the carry loop never terminate for negatives, so the
// Python version needs an explicit 32-bit mask and a manual two's-complement fixup. See solution.py.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: XOR is add-without-carry, AND<<1 is the carry. Time O(1) (<= 32 rounds), Space O(1).
// Loop until the carry is zero. All arithmetic goes through `unsigned`: signed left shift of a negative
// value and signed overflow are UB in C++, and this is exactly the case where a compiler bites.
// Two's complement makes the unsigned bit pattern the correct signed answer on the way out.
class Solution {
public:
    int getSum(int a, int b) {
        unsigned x = (unsigned)a, y = (unsigned)b;
        while (y) {
            unsigned carry = (x & y) << 1;            // bits where both are 1 move one place left
            x = x ^ y;                                // sum ignoring carries
            y = carry;
        }
        return (int)x;
    }
};

// ===== Approach 2: same recurrence, recursive. getSum(a, b) = getSum(a ^ b, (a & b) << 1).
// Depth is bounded by 32 because each round pushes the lowest carry bit one position higher.
class SolutionRecursive {
public:
    int getSum(int a, int b) {
        if (b == 0) return a;
        unsigned sum = (unsigned)a ^ (unsigned)b;
        unsigned carry = ((unsigned)a & (unsigned)b) << 1;
        return getSum((int)sum, (int)carry);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int a, int b) {
    long long want = (long long)a + b;
    assert((long long)Solution().getSum(a, b) == want);
    assert((long long)SolutionRecursive().getSum(a, b) == want);
}
int main() {
    check(1, 2);                                     // sample 1
    check(2, 3);                                     // sample 2
    check(0, 0);
    check(-1, 1);                                    // cancels to zero, carry ripples all 32 bits
    check(-1000, -1000);                             // both at the stated lower bound
    check(1000, 1000);                               // both at the stated upper bound
    check(-2, 3);                                    // mixed signs, positive result
    check(3, -7);                                    // mixed signs, negative result
    for (int a = -60; a <= 60; ++a)                  // exhaustive small grid, all four sign quadrants
        for (int b = -60; b <= 60; ++b) check(a, b);
    for (int a = -1000; a <= 1000; a += 7)           // full stated range
        for (int b = -1000; b <= 1000; b += 13) check(a, b);
    puts("sum-of-two-integers: ok");
}
#endif
