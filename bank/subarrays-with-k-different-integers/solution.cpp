// subarrays-with-k-different-integers | LC 992 | Hard | https://leetcode.com/problems/subarrays-with-k-different-integers/
// Approaches: 1) exactly(k) = atMost(k) - atMost(k-1), two sliding windows  <- primary
//             2) one pass with two left pointers, same idea fused into a single scan
//             3) brute O(n^2) distinct-count, the test oracle
//
// THE GENERAL TECHNIQUE, worth learning as a technique and not as a trick for this one problem:
// a sliding window can only maintain a monotone predicate. "window has at most k distinct" is
// monotone (shrinking a window never adds a distinct value), so the two-pointer scan works and
// counting is easy: for each right, every left in [lo, right] is valid, so add right - lo + 1.
// "window has exactly k distinct" is NOT monotone, so no single window can enumerate those. But
//     exactly(k) = atMost(k) - atMost(k-1)
// because the set of subarrays with <= k distinct minus those with <= k-1 distinct is precisely
// those with exactly k. The same subtraction converts any monotone counter into an exact one:
// "sum exactly S" for positive values, "at most k odd numbers", "at most k zeros to flip", "product
// less than K". Whenever a problem says "exactly", look for the "at most" version first.
//
// Bounds: n <= 2e4 and 1 <= nums[i] <= n, so the frequency table can be a plain vector<int> of size
// n+1 instead of a hash map. The answer is at most n(n+1)/2 = 200,010,000 for n = 2e4, which fits in
// a signed 32-bit int (the return type), so no widening is needed.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: atMost(k) - atMost(k-1). Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        return atMost(nums, k) - atMost(nums, k - 1);
    }
private:
    // number of subarrays containing at most m distinct values. m == 0 gives 0, which is what
    // makes the k == 1 case fall out with no special casing.
    int atMost(const vector<int>& nums, int m) {
        int n = nums.size();
        vector<int> freq(n + 1, 0);      // values are in [1, n], so no hash map needed
        int distinct = 0, lo = 0, total = 0;
        for (int hi = 0; hi < n; ++hi) {
            if (freq[nums[hi]]++ == 0) ++distinct;
            while (distinct > m) {
                if (--freq[nums[lo]] == 0) --distinct;
                ++lo;
            }
            total += hi - lo + 1;        // every left in [lo, hi] closes a valid subarray at hi
        }
        return total;
    }
};

// ===== Approach 2: one pass, two left pointers. Time O(n), Space O(n).
// Fuses the two windows of approach 1 into one scan. lo1 is the smallest left with at most k
// distinct in [lo1, hi]; lo2 is the smallest left with at most k-1. Every left in [lo1, lo2) gives
// exactly k distinct, so the contribution at hi is lo2 - lo1. Same cost, one traversal, and it is
// the version to reach for when the "at most" counter is expensive to run twice.
class SolutionTwoPtr {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> f1(n + 1, 0), f2(n + 1, 0);
        int d1 = 0, d2 = 0, lo1 = 0, lo2 = 0, ans = 0;
        for (int hi = 0; hi < n; ++hi) {
            if (f1[nums[hi]]++ == 0) ++d1;
            if (f2[nums[hi]]++ == 0) ++d2;
            while (d1 > k)     { if (--f1[nums[lo1]] == 0) --d1; ++lo1; }   // <= k distinct
            while (d2 >= k)    { if (--f2[nums[lo2]] == 0) --d2; ++lo2; }   // <= k-1 distinct
            ans += lo2 - lo1;
        }
        return ans;
    }
};

// ===== Approach 3: every subarray, distinct count maintained incrementally. Time O(n^2), Space O(n).
// 4e8 operations at n = 2e4, so it times out on the judge. Kept as the oracle for the tests.
class SolutionBrute {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        int n = nums.size(), ans = 0;
        vector<int> freq(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            int distinct = 0;
            for (int j = i; j < n; ++j) {
                if (freq[nums[j]]++ == 0) ++distinct;
                if (distinct == k) ++ans;
                else if (distinct > k) break;      // distinct only grows as j moves right
            }
            for (int j = i; j < n; ++j) freq[nums[j]] = 0;
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int k, int want) {
    assert(Solution().subarraysWithKDistinct(nums, k) == want);
    assert(SolutionTwoPtr().subarraysWithKDistinct(nums, k) == want);
    assert(SolutionBrute().subarraysWithKDistinct(nums, k) == want);
}

int main() {
    check({1,2,1,2,3}, 2, 7);          // sample 1
    check({1,2,1,3,4}, 3, 3);          // sample 2
    check({1}, 1, 1);                  // n == 1, the minimum input
    check({1,1,1,1}, 1, 10);           // all-same: every one of the 4*5/2 subarrays qualifies
    check({1,1,1,1}, 2, 0);            // k larger than the number of distinct values: 0, not garbage
    check({1,2,3,4}, 1, 4);            // all-distinct with k == 1: only the singletons
    check({1,2,3,4}, 4, 1);            // k == number of distinct == n: only the whole array
    check({2,1,2,1,2,1,2}, 2, 21);     // alternating, every subarray of length >= 2 qualifies

    {   // randomized cross-check against the O(n^2) oracle, small alphabets so ties are dense
        mt19937 rng(992);
        for (int trial = 0; trial < 500; ++trial) {
            int n = 1 + (int)(rng() % 40);
            int alpha = 1 + (int)(rng() % min(n, 5));
            vector<int> nums(n);
            for (int& v : nums) v = 1 + (int)(rng() % alpha);
            int k = 1 + (int)(rng() % n);
            int want = SolutionBrute().subarraysWithKDistinct(nums, k);
            assert(Solution().subarraysWithKDistinct(nums, k) == want);
            assert(SolutionTwoPtr().subarraysWithKDistinct(nums, k) == want);
        }
    }
    {   // stress at the stated limit: n = 2e4 all equal with k = 1 maximizes the answer at
        // n(n+1)/2 = 200,010,000, which is the largest value the int return type ever has to hold.
        int n = 20000;
        vector<int> nums(n, 1);
        long long want = 1LL * n * (n + 1) / 2;
        assert(want == 200010000LL && want < INT_MAX);
        assert(Solution().subarraysWithKDistinct(nums, 1) == (int)want);
        assert(SolutionTwoPtr().subarraysWithKDistinct(nums, 1) == (int)want);
        // and an all-distinct n = 2e4 run, which would be O(n^2) if the window were rebuilt per left
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 1);
        assert(Solution().subarraysWithKDistinct(perm, 3) == n - 2);
        assert(SolutionTwoPtr().subarraysWithKDistinct(perm, 3) == n - 2);
    }
    puts("subarrays-with-k-different-integers: ok");
}
#endif
