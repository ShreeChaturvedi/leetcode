// power-of-three | LC 326 | Easy | https://leetcode.com/problems/power-of-three/
// Approaches: 1) divide by 3 in a loop O(log n)  2) divisibility of the largest int power of 3,
//             no loop O(1)  <- primary (the stated follow-up)  3) logs, wrong, kept as a warning
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: n divides 3^19. Time O(1), Space O(1). PRIMARY. Answers the follow-up.
// 3^19 = 1162261467 is the largest power of 3 that fits in a signed 32-bit int (3^20 = 3486784401
// > 2^31 - 1). Because 3 is prime, the divisors of 3^19 are exactly 3^0, 3^1, ..., 3^19 and
// nothing else, so "n divides 3^19" is the same statement as "n is a power of 3" for any n in
// range. This is why the trick is about primality, not about 3: the largest power of 4 in an int
// is 4^15 = 1073741824, and 2 divides it while 2 is not a power of 4, so the same one-liner is
// simply wrong for 4. It works for 2, 3, 5, 7, ... and fails for every composite base.
// The n > 0 guard is not decoration. n can be negative (constraint is -2^31 <= n), and
// 1162261467 % -1 == 0 in C++, so dropping it returns true for -1; n == 0 is worse, integer
// division by zero is undefined behaviour and traps. Both are literally samples 2 and 3.
class Solution {
public:
    bool isPowerOfThree(int n) {
        return n > 0 && 1162261467 % n == 0;
    }
};

// ===== Approach 1: strip factors of 3. Time O(log_3 n), Space O(1). Kept for the derivation.
class SolutionLoop {
public:
    bool isPowerOfThree(int n) {
        if (n <= 0) return false;
        while (n % 3 == 0) n /= 3;
        return n == 1;
    }
};

// ===== Approach 3: WRONG. log(n) / log(3) and test for an integer.
// It passes every sample (27 -> true, 0 -> false, -1 -> false) and looks like the intended
// no-loop answer, but two doubles divided do not land on an integer. Over the whole int range it
// is wrong on exactly five inputs, all of them real powers of three that come out a hair below
// the integer: 243, 59049, 1594323, 14348907, 129140163. For 243 the quotient is
// 4.99999999999999911, so floor() gives 4 and the check says false.
// Comparing against round() with a tolerance (or using log10, whose base-3 quotients happen to be
// exact enough here) fixes it, but the fix is a tolerance you have to justify, whereas the
// divisibility test above is exact integer arithmetic.
class SolutionLogWRONG {
public:
    bool isPowerOfThree(int n) {
        if (n <= 0) return false;
        double r = log(n) / log(3);
        return r == floor(r);
    }
};

#ifndef LEETCODE_SUBMIT
static bool bruteIsPow3(long long n) {
    if (n < 1) return false;
    long long p = 1;
    while (p < n) p *= 3;
    return p == n;
}

int main() {
    // the three samples
    assert(Solution().isPowerOfThree(27) == true);
    assert(Solution().isPowerOfThree(0) == false);
    assert(Solution().isPowerOfThree(-1) == false);

    // 3^0 = 1 is a power of three (x = 0 is an integer)
    assert(Solution().isPowerOfThree(1) == true);
    assert(Solution().isPowerOfThree(3) == true);

    // the largest power of three in an int, and the extremes of the stated range
    assert(Solution().isPowerOfThree(1162261467) == true);
    assert(Solution().isPowerOfThree(INT_MAX) == false);
    assert(Solution().isPowerOfThree(INT_MIN) == false);

    // negatives that are minus a power of three: -3 divides 1162261467 evenly, so this is the
    // case the n > 0 guard exists for, beyond the -1 in the sample
    assert(Solution().isPowerOfThree(-3) == false);
    assert(Solution().isPowerOfThree(-1162261467) == false);

    // multiples of 3 that are not powers, and the near-misses either side of one
    assert(Solution().isPowerOfThree(6) == false);
    assert(Solution().isPowerOfThree(45) == false);
    assert(Solution().isPowerOfThree(242) == false);
    assert(Solution().isPowerOfThree(244) == false);

    // every power of three in range, and agreement with the loop version on a wide sweep
    for (long long p = 1; p <= INT_MAX; p *= 3) {
        assert(Solution().isPowerOfThree((int)p) == true);
        assert(SolutionLoop().isPowerOfThree((int)p) == true);
    }
    for (int n = -2000; n <= 200000; ++n) {
        bool want = bruteIsPow3(n);
        assert(Solution().isPowerOfThree(n) == want);
        assert(SolutionLoop().isPowerOfThree(n) == want);
    }

    // the log version agrees with the samples, then breaks on 243 = 3^5
    assert(SolutionLogWRONG().isPowerOfThree(27) == true);
    assert(SolutionLogWRONG().isPowerOfThree(0) == false);
    assert(SolutionLogWRONG().isPowerOfThree(-1) == false);
    assert(SolutionLogWRONG().isPowerOfThree(243) == false);  // the true answer is true
    assert(Solution().isPowerOfThree(243) == true);
    for (int bad : {243, 59049, 1594323, 14348907, 129140163}) {
        assert(SolutionLogWRONG().isPowerOfThree(bad) == false);
        assert(Solution().isPowerOfThree(bad) == true);
    }

    puts("power-of-three: ok");
}
#endif
