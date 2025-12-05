// first-bad-version | LC 278 | Easy | https://leetcode.com/problems/first-bad-version/
// Approaches: 1) binary search on the false/true boundary O(log n)  <- primary
// n can be 2^31 - 1, so `(lo + hi) / 2` overflows int. Use lo + (hi - lo) / 2.
#include <bits/stdc++.h>
using namespace std;

// The judge supplies this API. Declared here so the file compiles standalone; the test
// block below defines it. Only `class Solution` is pasted into LeetCode.
bool isBadVersion(int version);

// ===== Approach 1: binary search for the leftmost true. Time O(log n), Space O(1). PRIMARY.
// Invariant: the answer is always in [lo, hi]. Never move lo past a known-bad version
// (hi = mid, not mid - 1), or you lose the boundary itself.
class Solution {
public:
    int firstBadVersion(int n) {
        int lo = 1, hi = n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;   // NOT (lo + hi) / 2: n up to INT_MAX overflows
            if (isBadVersion(mid)) hi = mid;
            else lo = mid + 1;
        }
        return lo;                          // lo == hi, and it is bad
    }
};

#ifndef LEETCODE_SUBMIT
static int g_bad = 1;
static long long g_calls = 0;
bool isBadVersion(int version) { ++g_calls; return version >= g_bad; }

static void check(int n, int bad) {
    g_bad = bad;
    g_calls = 0;
    int got = Solution().firstBadVersion(n);
    assert(got == bad);
    // "minimize the number of calls": binary search stays under 2*log2(n) + 2.
    assert(g_calls <= 2 * (int)(log2((double)n) + 1) + 2);
}

int main() {
    check(5, 4);                    // sample
    check(1, 1);                    // sample, n at the lower limit
    check(2, 1);                    // first version already bad
    check(2, 2);                    // only the last is bad
    for (int n = 1; n <= 200; ++n)  // exhaustive over every (n, bad) pair in a small range
        for (int b = 1; b <= n; ++b) check(n, b);
    check(INT_MAX, INT_MAX);        // upper boundary: mid overflow shows up here
    check(INT_MAX, 1);
    check(INT_MAX, INT_MAX / 2);
    puts("first-bad-version: ok");
}
#endif
