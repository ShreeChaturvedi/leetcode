// maximum-subarray | LC 53 | Medium | https://leetcode.com/problems/maximum-subarray/
// Approaches: 1) Kadane O(n)  <- primary  2) prefix sum minus running min  3) divide and conquer
// (the stated follow-up). The O(n^2) brute force lives in the test block as a cross-check oracle.
// The subarray must be non-empty, so the answer for an all-negative array is the largest element,
// not 0. Seeding best = 0 is the classic wrong answer here.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Kadane. Time O(n), Space O(1). PRIMARY.
// cur = best sum of a subarray ENDING at i. Extending a negative prefix is never worth it, so
// either continue or restart at nums[i]. Seed with nums[0], not 0, to keep the subarray non-empty.
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int cur = nums[0], best = nums[0];
        for (size_t i = 1; i < nums.size(); ++i) {
            cur = max(nums[i], cur + nums[i]);            // restart, or extend
            best = max(best, cur);
        }
        return best;
    }
};

// ===== Approach 2: prefix sums minus the running minimum. Time O(n), Space O(1).
// sum(i..j) = P[j+1] - P[i], so the best subarray ending at j is P[j+1] minus the smallest prefix
// seen so far. Same complexity, and it is the form that survives the "return the indices" and
// "at most k elements" variants. minPrefix starts at 0 (the empty prefix), never at P[1].
class SolutionPrefix {
public:
    int maxSubArray(vector<int>& nums) {
        long long running = 0, minPrefix = 0;
        long long best = LLONG_MIN;
        for (int x : nums) {
            running += x;
            best = max(best, running - minPrefix);
            minPrefix = min(minPrefix, running);          // update AFTER, or you allow an empty subarray
        }
        return (int)best;
    }
};

// ===== Approach 3: divide and conquer. Time O(n log n), Space O(log n) stack. The follow-up.
// Split in half. The answer is the best in the left half, the best in the right half, or a
// subarray straddling the midpoint, which is (best suffix of left) + (best prefix of right).
class SolutionDivide {
    int go(vector<int>& a, int lo, int hi) {              // [lo, hi]
        if (lo == hi) return a[lo];
        int mid = lo + (hi - lo) / 2;
        int leftSuffix = INT_MIN, run = 0;
        for (int i = mid; i >= lo; --i) { run += a[i]; leftSuffix = max(leftSuffix, run); }
        int rightPrefix = INT_MIN;
        run = 0;
        for (int i = mid + 1; i <= hi; ++i) { run += a[i]; rightPrefix = max(rightPrefix, run); }
        return max({go(a, lo, mid), go(a, mid + 1, hi), leftSuffix + rightPrefix});
    }
public:
    int maxSubArray(vector<int>& nums) { return go(nums, 0, (int)nums.size() - 1); }
};

#ifndef LEETCODE_SUBMIT
// Every start, extend to every end. O(n^2), obviously right, used only to check the fast ones.
static int bruteRef(const vector<int>& nums) {
    int best = INT_MIN;
    for (size_t i = 0; i < nums.size(); ++i) {
        int run = 0;
        for (size_t j = i; j < nums.size(); ++j) { run += nums[j]; best = max(best, run); }
    }
    return best;
}
static void check(vector<int> nums, int want) {
    assert(bruteRef(nums) == want);
    assert(Solution().maxSubArray(nums) == want);
    assert(SolutionPrefix().maxSubArray(nums) == want);
    assert(SolutionDivide().maxSubArray(nums) == want);
}
int main() {
    check({-2, 1, -3, 4, -1, 2, 1, -5, 4}, 6);            // sample 1, [4,-1,2,1]
    check({1}, 1);                                        // sample 2, single element
    check({5, 4, -1, 7, 8}, 23);                          // sample 3, the whole array
    check({-1}, -1);                                      // single negative: answer is negative
    check({-3, -1, -2}, -1);                              // all negative: the largest element.
                                                          // best = 0 seeding returns 0 here
    check({-2, -1}, -1);
    check({0}, 0);
    check({-10000, 10000, -10000}, 10000);                // value bounds from the constraints
    check({2, -1, 2, -1, 2}, 4);                          // dips worth crossing, restart is wrong
    {                                                     // 300 random arrays cross-checked against
        mt19937 rng(7);                                   // the O(n^2) oracle
        for (int t = 0; t < 300; ++t) {
            vector<int> a(1 + rng() % 40);
            for (int& x : a) x = (int)(rng() % 41) - 20;
            check(a, bruteRef(a));
        }
    }
    {                                                     // stress: 1e5 elements, the stated max.
        vector<int> a(100000);                            // Fast three only. The oracle is O(n^2)
        mt19937 rng(11);                                  // = 1e10 here and would hang.
        long long best = LLONG_MIN, cur = 0;
        for (int i = 0; i < 100000; ++i) {
            a[i] = (int)(rng() % 20001) - 10000;
            cur = max<long long>(a[i], cur + a[i]);
            best = max(best, cur);
        }
        assert(Solution().maxSubArray(a) == (int)best);
        assert(SolutionPrefix().maxSubArray(a) == (int)best);
        assert(SolutionDivide().maxSubArray(a) == (int)best);
    }
    {                                                     // all 1e5 elements at +10000: the sum is
        vector<int> a(100000, 10000);                     // 1e9, still inside int, but one more
        assert(Solution().maxSubArray(a) == 1000000000);  // digit of n would overflow. Prefix uses
        assert(SolutionPrefix().maxSubArray(a) == 1000000000);   // long long for exactly this reason.
    }
    puts("maximum-subarray: ok");
}
#endif
