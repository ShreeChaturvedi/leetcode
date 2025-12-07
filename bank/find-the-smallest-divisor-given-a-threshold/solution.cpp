// find-the-smallest-divisor-given-a-threshold | LC 1283 | Medium
// https://leetcode.com/problems/find-the-smallest-divisor-given-a-threshold/
// Approaches: 1) scan every divisor O(max * n)  2) binary search on the answer O(n log max)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: binary search on the answer. Time O(n log(max nums)), Space O(1). PRIMARY.
// f(d) = sum of ceil(nums[i]/d) is non-increasing in d, so {d : f(d) <= threshold} is a suffix
// of [1, max(nums)] and the leftmost true is a plain binary search.
// hi = max(nums) always works: every term is then 1, so f = n <= threshold by the constraints.
// ceil without floating point: (a + d - 1) / d. Both fit in int (nums[i] <= 10^6) but the sum
// can reach 5*10^4 * 10^6 = 5*10^10, so accumulate in long long.
class Solution {
public:
    int smallestDivisor(vector<int>& nums, int threshold) {
        int lo = 1, hi = *max_element(nums.begin(), nums.end());
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (sumDiv(nums, mid) <= threshold) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
private:
    static long long sumDiv(const vector<int>& nums, int d) {
        long long s = 0;
        for (int x : nums) s += (x + d - 1) / d;   // ceil, integer only
        return s;
    }
};

// ===== Approach 1: try every divisor from 1 up. Time O(max * n) = 5*10^10 worst case, Space O(1).
// Correct but hopeless at the stated limits. Kept because seeing f(d) fall monotonically is
// what tells you to binary search.
class SolutionLinear {
public:
    int smallestDivisor(vector<int>& nums, int threshold) {
        int hi = *max_element(nums.begin(), nums.end());
        for (int d = 1; d <= hi; ++d) {
            long long s = 0;
            for (int x : nums) s += (x + d - 1) / d;
            if (s <= threshold) return d;
        }
        return hi;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int threshold, int want) {
    assert(Solution().smallestDivisor(nums, threshold) == want);
    assert(SolutionLinear().smallestDivisor(nums, threshold) == want);
}
int main() {
    check({1, 2, 5, 9}, 6, 5);              // sample
    check({44, 22, 33, 11, 1}, 5, 44);      // sample: threshold == n, so every term must be 1
    check({1}, 1, 1);                       // n = 1 at the lower limit, divisor 1 already fits
    check({1000000}, 1, 1000000);           // max value, forced to the largest divisor
    check({1000000}, 1000000, 1);           // huge threshold, divisor 1 fits
    check({5, 5, 5, 5}, 4, 5);              // all same, threshold == n
    check({5, 5, 5, 5}, 8, 3);              // ceil matters: d=3 gives 2+2+2+2=8, d=2 gives 12

    mt19937 rng(3);                         // binary search must match the linear scan
    for (int t = 0; t < 500; ++t) {
        int n = 1 + (int)(rng() % 6);
        vector<int> a(n);
        for (int& x : a) x = 1 + (int)(rng() % 40);
        int thr = n + (int)(rng() % 60);     // constraints guarantee threshold >= n
        assert(Solution().smallestDivisor(a, thr) == SolutionLinear().smallestDivisor(a, thr));
    }

    {                                       // n = 5*10^4, values at 10^6: the linear scan would
        int n = 50000;                      // do 5*10^10 divisions here, binary search does ~10^6
        vector<int> a(n, 1000000);
        assert(Solution().smallestDivisor(a, n) == 1000000);
        assert(Solution().smallestDivisor(a, 2 * n) == 500000);
        long long s = 0;                    // spot-check the returned divisor really fits
        for (int x : a) s += (x + 500000 - 1) / 500000;
        assert(s == 2 * (long long)n);
    }
    puts("find-the-smallest-divisor-given-a-threshold: ok");
}
#endif
