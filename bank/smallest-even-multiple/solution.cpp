// smallest-even-multiple | LC 2413 | Easy | https://leetcode.com/problems/smallest-even-multiple/
// Approaches: 1) lcm(2, n) by parity O(1)  <- primary  2) generic gcd-based lcm O(log n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: parity test. Time O(1), Space O(1). PRIMARY.
// "Smallest positive multiple of both 2 and n" is lcm(2, n), and lcm with 2 has only two cases:
// n even -> n is already a multiple of 2, so the answer is n; n odd -> gcd(2, n) = 1, so the
// answer is 2n. Nothing smaller works, since any common multiple is a multiple of the lcm.
// 1 <= n <= 150, so 2n <= 300 and there is no overflow to guard.
class Solution {
public:
    int smallestEvenMultiple(int n) {
        return n % 2 == 0 ? n : 2 * n;
    }
};

// ===== Approach 2: general lcm. Time O(log n), Space O(1). Kept because it is the form that
// survives when the 2 becomes another number, which is the whole reason the parity shortcut works.
class SolutionLcm {
public:
    int smallestEvenMultiple(int n) {
        return 2 / gcd(2, n) * n;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // the two samples
    assert(Solution().smallestEvenMultiple(5) == 10);
    assert(Solution().smallestEvenMultiple(6) == 6);

    // n = 1, the smallest legal input: the answer is 2, not 1
    assert(Solution().smallestEvenMultiple(1) == 2);
    assert(Solution().smallestEvenMultiple(2) == 2);

    // both parities at the stated upper bound n <= 150
    assert(Solution().smallestEvenMultiple(150) == 150);
    assert(Solution().smallestEvenMultiple(149) == 298);

    // the whole legal domain, against the definition: smallest positive k with k % 2 == 0 and
    // k % n == 0. This also pins Approach 2 to Approach 1 everywhere, and catches the plausible
    // wrong answer "always 2 * n", which differs on every even n.
    for (int n = 1; n <= 150; ++n) {
        int want = 0;
        for (int k = 1;; ++k)
            if (k % 2 == 0 && k % n == 0) { want = k; break; }
        assert(Solution().smallestEvenMultiple(n) == want);
        assert(SolutionLcm().smallestEvenMultiple(n) == want);
    }

    puts("smallest-even-multiple: ok");
}
#endif
