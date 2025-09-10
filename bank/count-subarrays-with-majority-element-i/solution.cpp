// count-subarrays-with-majority-element-i | LC 3737 | Medium | https://leetcode.com/problems/count-subarrays-with-majority-element-i/
// Approaches: 1) +1/-1 balance, all O(n^2) starts  <- primary  2) prefix balance + BIT, O(n log n)
// Count subarrays where `target` occurs STRICTLY more than half the time.
// Constraints: 1 <= nums.length <= 1000, 1 <= nums[i] <= 1e9, 1 <= target <= 1e9.
// n <= 1000 means at most 500500 subarrays, so the answer fits in int and O(n^2) is 1e6 steps.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: rewrite each element as +1 (== target) or -1, then count positive-sum windows.
// Time O(n^2), Space O(1). PRIMARY at these constraints.
// "target appears more than half the time" is exactly "the +1/-1 balance of the window is > 0".
// Fixing the left end and extending right keeps the balance in one running counter.
class Solution {
public:
    int countMajoritySubarrays(vector<int>& nums, int target) {
        int n = nums.size(), ans = 0;
        for (int i = 0; i < n; ++i) {
            int bal = 0;
            for (int j = i; j < n; ++j) {
                bal += (nums[j] == target) ? 1 : -1;
                if (bal > 0) ++ans;
            }
        }
        return ans;
    }
};

// ===== Approach 2: prefix balance + Fenwick tree. Time O(n log n), Space O(n).
// With pre[k] = balance of the first k elements, the window (i, j] is valid iff pre[j] - pre[i] > 0,
// i.e. pre[i] < pre[j]. So the answer counts inversions-in-reverse over the prefix array: at each j,
// how many earlier prefixes are strictly smaller. Balances live in [-n, n], shifted by n to index.
// This is the version that survives the "II" variant where n goes to 1e5.
class SolutionBIT {
    vector<int> bit;
    int m = 0;
    void add(int i) { for (++i; i <= m; i += i & -i) ++bit[i]; }        // i is 0-based
    int  cnt(int i) { int s = 0; for (++i; i > 0; i -= i & -i) s += bit[i]; return s; }  // sum of [0..i]
public:
    int countMajoritySubarrays(vector<int>& nums, int target) {
        int n = nums.size();
        m = 2 * n + 2;
        bit.assign(m + 1, 0);
        long long ans = 0;
        int pre = 0;
        add(pre + n);                                   // pre[0] = 0
        for (int j = 0; j < n; ++j) {
            pre += (nums[j] == target) ? 1 : -1;
            ans += cnt(pre + n - 1);                    // earlier prefixes strictly below pre
            add(pre + n);
        }
        return (int)ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int target, int want) {
    assert(Solution().countMajoritySubarrays(nums, target) == want);
    assert(SolutionBIT().countMajoritySubarrays(nums, target) == want);
}
int main() {
    check({1, 2, 2, 3}, 2, 5);            // sample 1: [2],[2],[2,2],[1,2,2],[2,2,3]
    check({1, 1, 1, 1}, 1, 10);           // sample 2: every one of the 10 subarrays qualifies
    check({1, 2, 3}, 4, 0);               // sample 3: target absent
    check({5}, 5, 1);                     // n = 1, hit
    check({5}, 7, 0);                     // n = 1, miss
    check({2, 1, 2}, 2, 3);               // [2],[2] and... [2,1,2] is 2 of 3, majority. Not [2,1] (tie).
    check({2, 1}, 2, 1);                  // a tie is NOT a majority: [2,1] does not count
    check({1000000000, 1000000000}, 1000000000, 3);      // values at the upper bound
    check({1, 1000000000, 1}, 1000000000, 1);            // target is the rare element

    {   // n at the stated limit, all equal to target: every subarray counts, 1000*1001/2
        vector<int> a(1000, 7);
        check(a, 7, 500500);
    }
    {   // n at the limit, target absent: zero, and the BIT must not overcount
        vector<int> a(1000, 7);
        check(a, 8, 0);
    }
    {   // randomized cross-check of the Fenwick version against the O(n^2) scan
        mt19937 rng(3737);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + (int)(rng() % 40);
            vector<int> a(n);
            for (int& v : a) v = 1 + (int)(rng() % 4);
            int target = 1 + (int)(rng() % 4);
            assert(Solution().countMajoritySubarrays(a, target)
                   == SolutionBIT().countMajoritySubarrays(a, target));
        }
    }
    puts("count-subarrays-with-majority-element-i: ok");
}
#endif
