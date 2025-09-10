// subarray-sum-equals-k | LC 560 | Medium | https://leetcode.com/problems/subarray-sum-equals-k/
// Approaches: 1) prefix sums + hash map of counts O(n)  <- primary  2) running sum over all pairs O(n^2)
// n is 1..2e4, nums[i] in [-1000, 1000], k in [-1e7, 1e7]. Values can be NEGATIVE and zero, which
// kills the sliding window: the sum is not monotone in the window's length, so there is no shrink rule.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: prefix sums, count how many earlier prefixes equal cur - k. Time O(n), Space O(n). PRIMARY.
// sum(i..j) == k  <=>  P[j+1] - P[i] == k  <=>  P[i] == P[j+1] - k, so at each j add the number of
// earlier prefixes with that value. Seed the map with {0: 1} for subarrays that start at index 0.
// Count, not existence: {1,-1,1,-1} with k=0 has repeats of the same prefix value and each pairing counts.
// Prefix magnitude <= 2e4 * 1000 = 2e7, fits in int, but the map key is long long so the arithmetic
// cur - k (up to 3e7) never has to be reasoned about.
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<long long, int> seen{{0, 1}};   // empty prefix, sum 0, seen once
        long long cur = 0;
        int count = 0;
        for (int v : nums) {
            cur += v;
            auto it = seen.find(cur - k);
            if (it != seen.end()) count += it->second; // every earlier match is a distinct subarray
            ++seen[cur];                               // insert AFTER the lookup so k == 0 is not
        }                                              // matched by the current prefix against itself
        return count;
    }
};

// ===== Approach 2: fix the left end, extend right with a running sum. Time O(n^2), Space O(1).
// 4e8 operations at n = 2e4, too slow on the judge but the oracle for the tests below.
class SolutionBrute {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size(), count = 0;
        for (int i = 0; i < n; ++i) {
            long long sum = 0;
            for (int j = i; j < n; ++j) {
                sum += nums[j];
                if (sum == k) ++count;
            }
        }
        return count;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int k, int want) {
    assert(Solution().subarraySum(nums, k) == want);
    assert(SolutionBrute().subarraySum(nums, k) == want);
}
int main() {
    check({1, 1, 1}, 2, 2);                       // sample 1
    check({1, 2, 3}, 3, 2);                       // sample 2: [1,2] and [3]
    check({1}, 0, 0);                             // single element, no match
    check({0}, 0, 1);                             // a zero element IS a subarray summing to 0
    check({0, 0, 0}, 0, 6);                       // every one of the 6 subarrays qualifies
    check({1, -1, 0}, 0, 3);                      // [1,-1], [0], [1,-1,0]
    check({-1, -1, 1}, 0, 1);                     // negatives: [-1,1]
    check({1, 2, 1, 2, 1}, 3, 4);                 // overlapping windows
    check({3, 4, 7, 2, -3, 1, 4, 2}, 7, 4);       // the classic negative-value case
    check({1, -1, 1, -1, 1, -1}, 0, 9);           // repeated prefix values: counts, not existence
    {   // sliding window would be wrong here: growing the window can DECREASE the sum
        vector<int> a{5, -5, 5, -5, 5};
        check(a, 5, 6);
    }
    {   // value bounds: the largest reachable |prefix| with n = 2e4 and |nums[i]| = 1000
        vector<int> a(20000, 1000);
        assert(Solution().subarraySum(a, 20000000) == 1);   // only the whole array
        assert(Solution().subarraySum(a, 1000) == 20000);   // every single element
        assert(Solution().subarraySum(a, -1) == 0);         // unreachable negative k
    }
    {   // stress: n = 2e4 (the stated limit) of alternating +-1 with k = 0. The answer is quadratic
        // in n (~1e8 subarrays), which is exactly why the count must be accumulated, not enumerated.
        // n = 2e4 gives 10000 prefixes at 0 and 10000 at 1: C(10001,2) + C(10000,2) fits in int.
        vector<int> a(20000);
        for (int i = 0; i < 20000; ++i) a[i] = (i % 2 == 0) ? 1 : -1;
        long long want = 10001LL * 10000 / 2 + 10000LL * 9999 / 2;
        assert(Solution().subarraySum(a, 0) == (int)want);
    }
    {   // stress: random values cross-checked against the O(n^2) oracle at a size it can still run
        mt19937 rng(3);
        for (int trial = 0; trial < 20; ++trial) {
            vector<int> a(300);
            for (int& v : a) v = (int)(rng() % 21) - 10;
            int k = (int)(rng() % 21) - 10;
            assert(Solution().subarraySum(a, k) == SolutionBrute().subarraySum(a, k));
        }
    }
    puts("subarray-sum-equals-k: ok");
}
#endif
