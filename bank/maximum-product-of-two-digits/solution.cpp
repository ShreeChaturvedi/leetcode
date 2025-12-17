// maximum-product-of-two-digits | LC 3536 | Easy | https://leetcode.com/problems/maximum-product-of-two-digits/
// Approaches: 1) track the two largest digits in one pass O(log n)  <- primary  2) sort the digits
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: keep the top two digits while peeling them off. Time O(log n), Space O(1). PRIMARY.
// All digits are non-negative, so the maximum product is always the two largest, counted with
// multiplicity. That multiplicity is the only subtlety: "the same digit twice if it appears more
// than once" means 22 -> 2*2, so the second-largest slot is a separate slot, not a distinct value.
// n >= 10 guarantees at least two digits, so both slots always get filled.
class Solution {
public:
    int maxProduct(int n) {
        int hi = 0, lo = 0;                          // hi >= lo, the two largest seen so far
        for (; n > 0; n /= 10) {
            int d = n % 10;
            if (d > hi) { lo = hi; hi = d; }
            else if (d > lo) lo = d;
        }
        return hi * lo;
    }
};

// ===== Approach 2: collect the digits and sort. Time O(d log d), Space O(d).
// The obvious version. Same answer, and it makes the "two largest with multiplicity" claim visible.
class SolutionSort {
public:
    int maxProduct(int n) {
        vector<int> d;
        for (; n > 0; n /= 10) d.push_back(n % 10);
        sort(d.rbegin(), d.rend());
        return d[0] * d[1];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, int want) {
    assert(Solution().maxProduct(n) == want);
    assert(SolutionSort().maxProduct(n) == want);
}
int main() {
    check(31, 3);               // sample 1
    check(22, 4);               // sample 2, the same digit used twice
    check(124, 8);              // sample 3
    check(10, 0);               // lower bound, and a zero digit drags the product to 0
    check(1000000000, 0);       // upper bound, one 1 and nine 0s
    check(999999999, 81);       // largest possible product
    check(11, 1);
    check(90, 0);               // 9 and 0, not 9 and 9
    check(505, 25);             // the two 5s straddle a 0
    check(123456789, 72);       // 9 * 8
    check(987000000, 72);       // largest digits come first

    // Cross-check against an all-pairs brute force over the digit multiset.
    mt19937 rng(3536);
    for (int trial = 0; trial < 2000; ++trial) {
        int n = 10 + rng() % 999999991;             // stays inside [10, 1e9]
        vector<int> d;
        for (int m = n; m > 0; m /= 10) d.push_back(m % 10);
        int want = 0;
        for (size_t i = 0; i < d.size(); ++i)
            for (size_t j = 0; j < d.size(); ++j)
                if (i != j) want = max(want, d[i] * d[j]);   // two positions, values may repeat
        check(n, want);
    }
    puts("maximum-product-of-two-digits: ok");
}
#endif
