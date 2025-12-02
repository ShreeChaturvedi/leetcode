// total-hamming-distance | LC 477 | Medium | https://leetcode.com/problems/total-hamming-distance/
// Approaches: 1) all pairs, popcount of the XOR, O(n^2)  2) count per bit column, O(32n)  <- primary
// The reframe is the whole problem: stop summing over pairs and sum over BIT POSITIONS. Bits are
// independent, so a position where k of the n numbers have a 1 contributes k * (n - k) pairs.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: per-bit column counts. Time O(32n), Space O(1). PRIMARY.
// nums[i] <= 10^9 < 2^30, so 30 bits suffice; 32 is harmless. k * (n - k) peaks at n^2/4 = 2.5*10^7
// for n = 10^4, and the statement guarantees the total fits in a 32-bit int.
class Solution {
public:
    int totalHammingDistance(vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        for (int b = 0; b < 32; ++b) {
            int ones = 0;
            for (int v : nums) ones += (v >> b) & 1;
            total += 1LL * ones * (n - ones);       // each 1 pairs with each 0 at this position
        }
        return (int)total;
    }
};

// ===== Approach 1: every pair. Time O(n^2), Space O(1). Times out at n = 10^4 (5*10^7 popcounts
// is borderline) and is here only to show what the column view replaces.
class SolutionBrute {
public:
    int totalHammingDistance(vector<int>& nums) {
        long long total = 0;
        for (size_t i = 0; i < nums.size(); ++i)
            for (size_t j = i + 1; j < nums.size(); ++j)
                total += __builtin_popcount(nums[i] ^ nums[j]);
        return (int)total;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().totalHammingDistance(nums) == want);
    assert(SolutionBrute().totalHammingDistance(nums) == want);
}
int main() {
    check({4, 14, 2}, 6);                              // sample 1
    check({4, 14, 4}, 4);                              // sample 2
    check({0}, 0);                                     // n == 1, no pairs at all
    check({0, 0, 0}, 0);                               // all equal
    check({0, 1000000000}, __builtin_popcount(1000000000));  // value at the upper bound
    check({0, 1, 2, 3}, 8);                            // 2 bits, each split 2/2: 2 * (2*2) = 8
    {                                                  // stress: 10^4 numbers, brute would be 5*10^7
        int n = 10000;
        vector<int> a(n);
        mt19937 rng(1);
        for (int i = 0; i < n; ++i) a[i] = rng() % 1000000000;
        long long want = 0;                            // independent recomputation, same bit idea
        for (int b = 0; b < 30; ++b) {
            long long ones = 0;
            for (int v : a) ones += (v >> b) & 1;
            want += ones * (n - ones);
        }
        assert(Solution().totalHammingDistance(a) == (int)want);
    }
    {                                                  // half zeros half all-ones over 30 bits
        vector<int> a(200, 0);
        for (int i = 100; i < 200; ++i) a[i] = (1 << 30) - 1;
        assert(Solution().totalHammingDistance(a) == 100 * 100 * 30);
    }
    puts("total-hamming-distance: ok");
}
#endif
