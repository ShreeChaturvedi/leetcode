// koko-eating-bananas | LC 875 | Medium | https://leetcode.com/problems/koko-eating-bananas/
// Approaches: 1) binary search on the answer O(n log maxPile)  <- primary  2) linear scan of k, O(n * maxPile)
// piles.length is 1..1e4, piles[i] up to 1e9, piles.length <= h <= 1e9.
// Koko eats one pile per hour at most: a pile of p at speed k costs ceil(p/k) hours, and the leftover
// hour is wasted, which is why hours(k) is a sum of ceilings and not ceil(sum/k).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search the smallest feasible speed. Time O(n log(max pile)), Space O(1). PRIMARY.
// hours(k) is non-increasing in k, so the feasible speeds form a suffix [answer, maxPile]: search it.
// Total hours can reach 1e4 * 1e9 = 1e13, so the accumulator is long long. Speed is bounded by the
// largest pile (any faster finishes each pile in the same 1 hour), so hi = max(piles).
class Solution {
    static long long hoursAt(const vector<int>& piles, int k) {
        long long total = 0;
        for (int p : piles) total += (p + (long long)k - 1) / k;   // ceil(p / k)
        return total;
    }

public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int lo = 1, hi = *max_element(piles.begin(), piles.end());
        while (lo < hi) {                       // invariant: the answer is in [lo, hi]
            int mid = lo + (hi - lo) / 2;       // not (lo+hi)/2: hi can be 1e9, sum would still fit,
            if (hoursAt(piles, mid) <= h)       // but this form never overflows regardless of bounds
                hi = mid;                       // mid works, look for something smaller
            else
                lo = mid + 1;                   // too slow
        }
        return lo;
    }
};

// ===== Approach 2: try every speed from 1 upward. Time O(n * max pile), Space O(1).
// 1e4 * 1e9 steps on the judge, hopeless. Kept because it is the definition the binary search
// compresses, and it is the oracle for the small tests below.
class SolutionLinear {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int hi = *max_element(piles.begin(), piles.end());
        for (int k = 1; k <= hi; ++k) {
            long long total = 0;
            for (int p : piles) total += (p + (long long)k - 1) / k;
            if (total <= h) return k;
        }
        return hi;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> piles, int h, int want) {
    assert(Solution().minEatingSpeed(piles, h) == want);
    // the linear scan walks k from 1, so only cross-check it where the answer is small
    if (want <= 100000) assert(SolutionLinear().minEatingSpeed(piles, h) == want);
}
int main() {
    check({3, 6, 7, 11}, 8, 4);                  // sample 1
    check({30, 11, 23, 4, 20}, 5, 30);           // sample 2: h == n, must eat the biggest pile in an hour
    check({30, 11, 23, 4, 20}, 6, 23);           // sample 3
    check({1}, 1, 1);                            // single pile, single hour
    check({1000000000}, 2, 500000000);           // exact halving at the value bound
    check({1000000000}, 1, 1000000000);          // one hour: speed must equal the pile
    check({1, 1, 1, 1}, 4, 1);                   // h == n with all-equal piles: speed 1 suffices
    check({5, 5, 5}, 9, 2);                      // ceil(5/2)=3 each, 9 hours exactly; k=1 needs 15
    check({4, 4, 4}, 6, 2);                      // ceil per pile, NOT ceil(total/k): 12/6=2 happens to match
    check({7, 1, 1}, 4, 4);                      // the wasted-remainder trap: total 9, 9/4 rounds to 3,
                                                 // but the two 1-piles burn an hour each anyway
    {   // h far larger than needed: the answer floors at 1
        vector<int> p{1000, 2000, 3000};
        check(p, 1000000000, 1);
    }
    {   // stress: n = 1e4 at the value limit, h just above n. Binary search only; the linear scan
        // would run ~1e9 outer iterations.
        vector<int> p(10000, 1000000000);
        assert(Solution().minEatingSpeed(p, 10000) == 1000000000);
        assert(Solution().minEatingSpeed(p, 20000) == 500000000);
        vector<int> q(10000);
        mt19937 rng(11);
        for (int& v : q) v = 1 + (int)(rng() % 1000000000);
        int k = Solution().minEatingSpeed(q, 100000);
        long long at_k = 0, at_km1 = 0;                            // k feasible, k-1 not: the definition
        for (int v : q) { at_k += (v + (long long)k - 1) / k; if (k > 1) at_km1 += (v + (long long)k - 2) / (k - 1); }
        assert(at_k <= 100000);
        assert(k == 1 || at_km1 > 100000);
    }
    puts("koko-eating-bananas: ok");
}
#endif
