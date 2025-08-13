// maximum-average-subarray-i | LC 643 | Easy | https://leetcode.com/problems/maximum-average-subarray-i/
// Approaches: 1) recompute each window O(n*k)  2) sliding window sum O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: fixed-size sliding window. Time O(n), Space O(1). PRIMARY.
// Maximize the SUM in integers and divide once at the end. Comparing running averages in double
// invites rounding noise, and n*max|value| = 1e5 * 1e4 = 1e9 fits in a long long with room.
class Solution {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        long long sum = 0;
        for (int i = 0; i < k; ++i) sum += nums[i];
        long long best = sum;
        for (int i = k; i < (int)nums.size(); ++i) {
            sum += nums[i] - nums[i - k];       // add the entering element, drop the leaving one
            best = max(best, sum);
        }
        return (double)best / k;
    }
};

// ===== Approach 1: recompute every window from scratch. Time O(n*k), Space O(1).
// TLEs at n = 1e5, k = 5e4. Kept because the window update is exactly the redundant work removed.
class SolutionBrute {
public:
    double findMaxAverage(vector<int>& nums, int k) {
        long long best = LLONG_MIN;
        for (int i = 0; i + k <= (int)nums.size(); ++i) {
            long long sum = 0;
            for (int j = i; j < i + k; ++j) sum += nums[j];
            best = max(best, sum);
        }
        return (double)best / k;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int k, double want) {
    assert(fabs(Solution().findMaxAverage(nums, k) - want) < 1e-9);
    assert(fabs(SolutionBrute().findMaxAverage(nums, k) - want) < 1e-9);
}
int main() {
    check({1, 12, -5, -6, 50, 3}, 4, 12.75);                        // sample
    check({5}, 1, 5.0);                                             // n == k == 1
    check({-1, -2, -3, -4}, 2, -1.5);                               // all negative, answer < 0
    check({0, 4, 0, 3, 2}, 5, 1.8);                                 // k == n, one window only
    check({-10000, 10000}, 1, 10000.0);                             // value bounds
    check({3, 3, 3, 3, 3}, 3, 3.0);                                 // all equal
    {                                                               // large: sliding window only
        vector<int> a(100000, 1);
        a[99999] = 10000;
        assert(fabs(Solution().findMaxAverage(a, 2) - 5000.5) < 1e-9);
    }
    puts("maximum-average-subarray-i: ok");
}
#endif
