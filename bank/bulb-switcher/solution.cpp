// bulb-switcher | LC 319 | Medium | https://leetcode.com/problems/bulb-switcher/
// Approaches: 1) simulate n rounds O(n log n)  2) integer sqrt(n) O(1)  <- primary
//
// The answer is floor(sqrt(n)). The formula is not the point; the argument is.
//
//   1. Round i toggles bulbs i, 2i, 3i, ... So bulb b is toggled exactly once per round i that
//      divides b. Bulb b is toggled d(b) times, where d(b) is its number of divisors.
//   2. Every bulb starts off. Off -> on -> off -> ... means bulb b ends ON iff d(b) is odd.
//   3. Divisors come in pairs: if k divides b then so does b/k, and the map k <-> b/k pairs the
//      divisor set with itself. Every pair contributes 2 to d(b), so d(b) is even UNLESS some
//      divisor is its own partner, i.e. k == b/k, i.e. b == k^2.
//   4. A perfect square has exactly one self-paired divisor (its root), so its divisor count is
//      odd; a non-square has none, so its count is even. Bulbs on = perfect squares in [1, n].
//   5. The perfect squares in [1, n] are 1^2, 2^2, ..., floor(sqrt(n))^2. Count: floor(sqrt(n)).
//
// n = 0 gives 0, which the formula already handles. n <= 1e9 so the answer is at most 31622.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: count perfect squares <= n, i.e. isqrt(n). Time O(1), Space O(1). PRIMARY.
class Solution {
public:
    int bulbSwitch(int n) {
        int r = (int)sqrt((double)n);
        // sqrt is correctly rounded and every n <= 1e9 is exact as a double, so r is already
        // right. The two nudges cost nothing and make the code independent of that argument,
        // which stops mattering the moment n grows past 2^53.
        while ((long long)(r + 1) * (r + 1) <= n) ++r;
        while ((long long)r * r > n) --r;
        return r;
    }
};

// ===== Approach 1: run the n rounds literally. Time O(n log n), Space O(n).
// Unusable at n = 1e9, but it is the ground truth the formula is checked against below.
class SolutionSim {
public:
    int bulbSwitch(int n) {
        vector<char> on(n + 1, 0);
        for (int i = 1; i <= n; ++i)
            for (int b = i; b <= n; b += i) on[b] ^= 1;
        return count(on.begin() + (n ? 1 : 0), on.end(), 1);
    }
};

// ===== Approach 1b: the intermediate insight, before the pairing argument.
// Count bulbs whose divisor count is odd, by trial division. O(n sqrt(n)), kept because it is the
// step where you notice the surviving bulbs are 1, 4, 9, 16.
class SolutionDivisorParity {
public:
    int bulbSwitch(int n) {
        int lit = 0;
        for (int b = 1; b <= n; ++b) {
            int d = 0;
            for (int k = 1; (long long)k * k <= b; ++k)
                if (b % k == 0) d += (k == b / k) ? 1 : 2;
            if (d % 2) ++lit;
        }
        return lit;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // the three samples
        assert(Solution().bulbSwitch(3) == 1);
        assert(Solution().bulbSwitch(0) == 0);
        assert(Solution().bulbSwitch(1) == 1);
    }
    {  // the simulation agrees with the formula over a full small range, n = 0 included
        for (int n = 0; n <= 200; ++n) {
            int want = SolutionSim().bulbSwitch(n);
            assert(Solution().bulbSwitch(n) == want);
            assert(SolutionDivisorParity().bulbSwitch(n) == want);
        }
    }
    {  // the boundaries the floor lives on: a perfect square and the value just under the next one
        assert(Solution().bulbSwitch(15) == 3);   // 1, 4, 9
        assert(Solution().bulbSwitch(16) == 4);   // 16 flips it
        assert(Solution().bulbSwitch(24) == 4);
        assert(Solution().bulbSwitch(25) == 5);
    }
    {  // n at the stated limit, and the exact square straddling it: 31622^2 = 999950884,
        // 31623^2 = 1000013129 > 1e9, so isqrt(1e9) = 31622. A double sqrt that rounded up
        // by one ulp would return 31623 here.
        assert(Solution().bulbSwitch(1000000000) == 31622);
        assert(Solution().bulbSwitch(999950884) == 31622);
        assert(Solution().bulbSwitch(999950883) == 31621);
        assert(Solution().bulbSwitch(999950885) == 31622);
    }
    {  // every perfect square up to 1e9 must land exactly on its root, and k^2 - 1 one below
        for (int k = 1; k <= 31622; ++k) {
            assert(Solution().bulbSwitch(k * k) == k);
            assert(Solution().bulbSwitch(k * k - 1) == k - 1);
        }
    }
    puts("bulb-switcher: ok");
}
#endif
