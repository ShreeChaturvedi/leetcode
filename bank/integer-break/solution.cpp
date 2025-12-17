// integer-break | LC 343 | Medium | https://leetcode.com/problems/integer-break/
// Approaches: 1) greedy, peel off 3s O(n)  <- primary  2) DP over the best split O(n^2), the derivation
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: split into as many 3s as possible. Time O(n), Space O(1). PRIMARY.
// Why 3s: a part of size p >= 5 can be replaced by 3 and p-3, and 3*(p-3) > p exactly when p > 4.5,
// so no optimal part exceeds 4. A 4 is worth the same as 2+2, and a 1 only wastes a unit. That
// leaves parts of 2 and 3, and since 3+3 (=9) beats 2+2+2 (=8) for the same 6 units, take 3s.
// The remainder decides the tail: n % 3 == 0 -> all 3s; == 1 -> trade one 3 for 2*2 (4 > 3*1);
// == 2 -> one extra 2. n = 2 and n = 3 are special because k >= 2 forces a split that loses value.
class Solution {
public:
    int integerBreak(int n) {
        if (n <= 3) return n - 1;                   // 2 -> 1+1, 3 -> 1+2
        int prod = 1;
        while (n > 4) { prod *= 3; n -= 3; }        // stop at 4, never leave a 1 behind
        return prod * n;                            // n is now 2, 3, or 4
    }
};

// ===== Approach 2: DP. Time O(n^2), Space O(n).
// best[i] = max product of a split of i into >= 2 parts. Peel one part j off the front:
// either the rest stays whole (j * (i - j)) or the rest is itself split (j * best[i - j]).
// Slower, but it is the version you can write without spotting the 3s, and it proves the greedy.
class SolutionDP {
public:
    int integerBreak(int n) {
        vector<int> best(n + 1, 0);
        for (int i = 2; i <= n; ++i)
            for (int j = 1; j < i; ++j)
                best[i] = max({best[i], j * (i - j), j * best[i - j]});
        return best[n];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, int want) {
    assert(Solution().integerBreak(n) == want);
    assert(SolutionDP().integerBreak(n) == want);
}
int main() {
    check(2, 1);            // sample 1, the lower bound: forced into 1+1
    check(3, 2);            // 1+2, splitting costs you here too
    check(10, 36);          // sample 2, 3+3+4
    check(4, 4);            // 2+2, the tie with 1+3 that the greedy must not turn into 3*1
    check(5, 6);            // 2+3
    check(6, 9);            // 3+3 beats 2+2+2
    check(7, 12);           // 3+4
    check(8, 18);           // 3+3+2
    check(9, 27);           // 3+3+3
    check(11, 54);
    check(58, 1549681956);  // n at the stated limit: 3^18 * 4, just under INT_MAX

    for (int n = 2; n <= 58; ++n) assert(Solution().integerBreak(n) == SolutionDP().integerBreak(n));
    puts("integer-break: ok");
}
#endif
