// maximum-total-subarray-value-i | LC 3689 | Medium | https://leetcode.com/problems/maximum-total-subarray-value-i/
// Approaches: 1) k * (global max - global min), one pass. O(n) time, O(1) space <- primary
//             2) brute force over all subarrays, O(n^2), used only to prove the claim on small n
// The k choices are independent and repeats are allowed, so the answer is k times the best single
// subarray value. For any subarray, max(sub) <= max(nums) and min(sub) >= min(nums), so its value
// is at most max(nums) - min(nums); the whole array attains that bound. Pick it k times.
// Overflow: k <= 10^5 and the spread is up to 10^9, so the product reaches 10^14. It must be
// long long, and the multiplication must be done in 64 bits (cast before multiplying, not after).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: k copies of the whole array. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    long long maxTotalValue(vector<int>& nums, int k) {
        int lo = *min_element(nums.begin(), nums.end());
        int hi = *max_element(nums.begin(), nums.end());
        return (long long)k * (hi - lo);
    }
};

// ===== Approach 2: best value over every subarray, times k. Time O(n^2), Space O(1).
// Not needed on the judge, but it is the statement taken literally, so it is what the fast answer
// is checked against.
class SolutionBrute {
public:
    long long maxTotalValue(vector<int>& nums, int k) {
        long long best = 0;
        int n = (int)nums.size();
        for (int l = 0; l < n; ++l) {
            int mx = nums[l], mn = nums[l];
            for (int r = l; r < n; ++r) {
                mx = max(mx, nums[r]);
                mn = min(mn, nums[r]);
                best = max(best, (long long)(mx - mn));
            }
        }
        return (long long)k * best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // samples
        vector<int> a{1, 3, 2};
        assert(Solution().maxTotalValue(a, 2) == 4);
        vector<int> b{4, 2, 5, 1};
        assert(Solution().maxTotalValue(b, 3) == 12);
    }
    {  // single element: every subarray has value 0
        vector<int> a{7};
        assert(Solution().maxTotalValue(a, 100000) == 0);
    }
    {  // all equal: spread 0
        vector<int> a(1000, 42);
        assert(Solution().maxTotalValue(a, 99999) == 0);
    }
    {  // k = 1
        vector<int> a{5, 0, 9, 3};
        assert(Solution().maxTotalValue(a, 1) == 9);
    }
    {  // overflow boundary: spread 10^9 times k = 10^5 is 10^14, past 32 bits
        vector<int> a{0, 1000000000};
        assert(Solution().maxTotalValue(a, 100000) == 100000000000000LL);
    }
    {  // random cross-check against the literal reading of the statement
        mt19937 rng(3689);
        for (int t = 0; t < 300; ++t) {
            int n = (int)(rng() % 12) + 1;
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 50);
            int k = (int)(rng() % 6) + 1;
            assert(Solution().maxTotalValue(a, k) == SolutionBrute().maxTotalValue(a, k));
        }
    }
    {  // n at the stated limit with the extreme value range
        int n = 50000;
        vector<int> a(n);
        mt19937 rng(1);
        for (int i = 0; i < n; ++i) a[i] = (int)(rng() % 1000000000u);
        a[n / 2] = 0;
        a[0] = 1000000000;
        assert(Solution().maxTotalValue(a, 100000) == 100000000000000LL);
    }
    puts("maximum-total-subarray-value-i: ok");
}
#endif
