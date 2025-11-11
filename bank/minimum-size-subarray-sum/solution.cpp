// minimum-size-subarray-sum | LC 209 | Medium | https://leetcode.com/problems/minimum-size-subarray-sum/
// Approaches: 1) sliding window O(n)  <- primary  2) prefix sums + binary search O(n log n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sliding window. Time O(n), Space O(1). PRIMARY.
// All values are positive, so extending right only grows the sum and shrinking left only shrinks it.
// That monotonicity is what makes the window valid; with negatives allowed this approach breaks and
// the problem becomes the much harder LC 862.
// Each index enters and leaves the window once, so the nested while is still O(n) total.
class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int n = nums.size(), best = INT_MAX, l = 0;
        long long sum = 0;                                 // 1e5 * 1e4 = 1e9 fits int, but only just
        for (int r = 0; r < n; ++r) {
            sum += nums[r];
            while (sum >= target) {                        // shrink while still valid
                best = min(best, r - l + 1);
                sum -= nums[l++];
            }
        }
        return best == INT_MAX ? 0 : best;                 // 0 when no subarray reaches target
    }
};

// ===== Approach 2: prefix sums + binary search. Time O(n log n), Space O(n). The stated follow-up.
// pre[i] = sum of the first i elements. Positive values make pre strictly increasing, so for each
// start i the smallest valid end is lower_bound(pre, pre[i] + target). That sortedness is the only
// reason binary search applies here at all.
class SolutionPrefix {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int n = nums.size(), best = INT_MAX;
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; ++i) pre[i + 1] = pre[i] + nums[i];
        for (int i = 0; i < n; ++i) {
            auto it = lower_bound(pre.begin() + i + 1, pre.end(), pre[i] + target);
            if (it == pre.end()) break;                // sums only grow: no later start can work
            best = min(best, (int)(it - pre.begin()) - i);
        }
        return best == INT_MAX ? 0 : best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{2,3,1,2,4,3}; assert(Solution().minSubArrayLen(7, a) == 2); }    // sample: [4,3]
    { vector<int> a{1,4,4};       assert(Solution().minSubArrayLen(4, a) == 1); }    // sample
    { vector<int> a{1,1,1,1,1,1,1,1}; assert(Solution().minSubArrayLen(11, a) == 0); }  // sample: impossible
    { vector<int> a{1};           assert(Solution().minSubArrayLen(1, a) == 1); }    // single element, exact
    { vector<int> a{1};           assert(Solution().minSubArrayLen(2, a) == 0); }    // single element, short
    { vector<int> a{5,1,1,1,5};   assert(Solution().minSubArrayLen(10, a) == 5); }   // answer is the whole array
    { vector<int> a{1,2,3,4,5};   assert(Solution().minSubArrayLen(15, a) == 5); }
    {   // randomized: the window must match the prefix + binary search answer
        mt19937 rng(17);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + rng() % 30;
            vector<int> a(n);
            for (int& x : a) x = 1 + rng() % 20;
            int target = 1 + rng() % 120;
            assert(Solution().minSubArrayLen(target, a) == SolutionPrefix().minSubArrayLen(target, a));
        }
    }
    {   // n at the stated limit with a large target: 1e5 ones, target 1e9 is unreachable -> 0
        vector<int> a(100000, 1);
        assert(Solution().minSubArrayLen(1000000000, a) == 0);
        assert(Solution().minSubArrayLen(100000, a) == 100000);
        a[99999] = 10000;
        assert(Solution().minSubArrayLen(10000, a) == 1);
    }
    puts("minimum-size-subarray-sum: ok");
}
#endif
