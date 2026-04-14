// guess-number-higher-or-lower | LC 374 | Easy | https://leetcode.com/problems/guess-number-higher-or-lower/
// Approaches: 1) binary search on [1, n] O(log n)  <- primary
// Constraints: 1 <= n <= 2^31 - 1, 1 <= pick <= n. n can be INT_MAX, so `(lo + hi) / 2` overflows
// and the classic fix lo + (hi - lo) / 2 is mandatory, not stylistic.
//
// The one thing that actually trips people here is the SIGN CONVENTION, which is backwards from
// the reflex "positive means too big":
//     guess(num) == -1  ->  num is HIGHER than pick  ->  search DOWN
//     guess(num) ==  1  ->  num is LOWER  than pick  ->  search UP
//     guess(num) ==  0  ->  found
// Reading it as "-1 means go up" still returns the right answer on n = 1 and on n = 2 with
// pick = 1 (two of the three samples), because those finish before the comparison matters.
#include <bits/stdc++.h>
using namespace std;

// The judge supplies this API. Declared here so the file compiles standalone; the test block
// below defines it. Only `class Solution` is pasted into LeetCode.
int guess(int num);

// ===== Approach 1: binary search. Time O(log n), Space O(1). PRIMARY.
// Standard closed interval [lo, hi] with hi = mid - 1 / lo = mid + 1, which is safe because a
// mid that equals pick returns immediately, so no candidate is ever discarded unexamined.
class Solution {
public:
    int guessNumber(int n) {
        int lo = 1, hi = n;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;    // NOT (lo + hi) / 2: n up to INT_MAX overflows
            int r = guess(mid);
            if (r == 0) return mid;
            if (r < 0) hi = mid - 1;         // mid is higher than pick
            else lo = mid + 1;               // mid is lower than pick
        }
        return -1;                           // unreachable: pick is guaranteed to be in [1, n]
    }
};

#ifndef LEETCODE_SUBMIT
static int g_pick = 1;
static long long g_calls = 0;
int guess(int num) {
    ++g_calls;
    if (num > g_pick) return -1;
    if (num < g_pick) return 1;
    return 0;
}

static void check(int n, int pick) {
    g_pick = pick;
    g_calls = 0;
    assert(Solution().guessNumber(n) == pick);
    // The problem asks to minimize calls; binary search stays under log2(n) + 2. A linear scan
    // would blow this on the INT_MAX cases below rather than merely being slow.
    assert(g_calls <= (long long)log2((double)n) + 2);
}

int main() {
    check(10, 6);                     // sample 1
    check(1, 1);                      // sample 2: n at the lower limit, answered in one call
    check(2, 1);                      // sample 3
    check(2, 2);                      // the other half of n = 2, which sample 3 does not cover
    check(10, 1);                     // pick at the very bottom
    check(10, 10);                    // pick at the very top

    // Exhaustive over every (n, pick) pair in a small range: a flipped comparison or an
    // off-by-one in the interval update cannot survive this.
    for (int n = 1; n <= 300; ++n)
        for (int p = 1; p <= n; ++p) check(n, p);

    // n at the stated maximum, where (lo + hi) / 2 overflows to a negative mid.
    check(INT_MAX, INT_MAX);
    check(INT_MAX, 1);
    check(INT_MAX, INT_MAX / 2);
    check(INT_MAX, INT_MAX - 1);
    check(INT_MAX, (int)(0.75 * INT_MAX));   // first mid is exactly where the naive average breaks
    puts("guess-number-higher-or-lower: ok");
}
#endif
