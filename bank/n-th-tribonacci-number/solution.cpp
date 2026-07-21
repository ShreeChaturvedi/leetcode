// n-th-tribonacci-number | LC 1137 | Easy | https://leetcode.com/problems/n-th-tribonacci-number/
// Approaches: 1) rolling window of three, O(n) time and O(1) space  <- primary
//             2) fill a table T[0..n], the literal transcription of the recurrence
// T0 = 0, T1 = 1, T2 = 1, T(k) = T(k-1) + T(k-2) + T(k-3). n <= 37.
// Overflow: the sequence is non-decreasing, so every intermediate is <= T(n) and nothing computed
// on the way to the answer can exceed it. T37 = 2082876103 < INT_MAX = 2147483647, so int holds
// every value the problem can ask for. The trap is computing PAST n: T38 = 3831006429 overflows a
// signed int, so a table sized to a round 40 and filled unconditionally is undefined behaviour even
// though every legal query would read a valid slot. Size the table to n+1, or to exactly 38.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: rolling window. Time O(n), Space O(1). PRIMARY.
// The n < 3 guard is load bearing: with n = 0 the loop never runs and c still holds T2 = 1.
class Solution {
public:
    int tribonacci(int n) {
        if (n == 0) return 0;
        if (n < 3) return 1;
        int a = 0, b = 1, c = 1;                  // T(k-3), T(k-2), T(k-1)
        for (int k = 3; k <= n; ++k) {
            int next = a + b + c;
            a = b; b = c; c = next;
        }
        return c;
    }
};

// ===== Approach 2: table. Time O(n), Space O(n) with n <= 37, so 38 ints at worst.
// Sized n+1, never a fixed 40: filling slots beyond 37 overflows int.
class SolutionTable {
public:
    int tribonacci(int n) {
        vector<int> t(max(n + 1, 3));
        t[0] = 0; t[1] = 1; t[2] = 1;
        for (int k = 3; k <= n; ++k) t[k] = t[k - 1] + t[k - 2] + t[k - 3];
        return t[n];
    }
};

// ===== WRONG on purpose: the rolling window without the base-case guard. Both official samples
// (n = 4 and n = 25) run the loop at least once, so both pass. Separating input: n = 0, where the
// loop body never executes and the seeded c = T2 = 1 is returned instead of T0 = 0.
class SolutionNoGuardWRONG {
public:
    int tribonacci(int n) {
        int a = 0, b = 1, c = 1;
        for (int k = 3; k <= n; ++k) {
            int next = a + b + c;
            a = b; b = c; c = next;
        }
        return c;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, int want) {
    assert(Solution().tribonacci(n) == want);
    assert(SolutionTable().tribonacci(n) == want);
}
int main() {
    check(4, 4);                  // sample 1
    check(25, 1389537);           // sample 2
    check(0, 0);                  // the base case the samples never touch
    check(1, 1);
    check(2, 1);
    check(3, 2);                  // 0 + 1 + 1, the first computed term
    check(37, 2082876103);        // n at the stated maximum, and the largest answer possible

    // Cross-check every legal n against a 64-bit reference, and confirm the claim that no
    // intermediate exceeds int on the way to n = 37.
    long long ref[40];
    ref[0] = 0; ref[1] = 1; ref[2] = 1;
    for (int k = 3; k < 40; ++k) ref[k] = ref[k - 1] + ref[k - 2] + ref[k - 3];
    for (int n = 0; n <= 37; ++n) {
        assert(ref[n] <= INT_MAX);
        check(n, (int)ref[n]);
    }
    assert(ref[38] > INT_MAX);    // 3831006429: one term past the constraint and int is gone

    // The unguarded rolling window agrees on both official samples.
    assert(SolutionNoGuardWRONG().tribonacci(4) == 4);
    assert(SolutionNoGuardWRONG().tribonacci(25) == 1389537);
    assert(SolutionNoGuardWRONG().tribonacci(0) == 1);   // want 0

    puts("n-th-tribonacci-number: ok");
}
#endif
