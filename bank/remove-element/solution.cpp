// remove-element | LC 27 | Easy | https://leetcode.com/problems/remove-element/
// Approaches: 1) slow/fast write pointer  <- primary  2) swap with the tail when val is rare
// Constraints: 0 <= n <= 100, 0 <= nums[i] <= 50, 0 <= val <= 100.
// Return k; the first k slots must hold the survivors in ANY order, the rest are ignored.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers, read fast / write slow. Time O(n), Space O(1). PRIMARY.
// The write index doubles as the answer: it counts exactly the elements that were kept.
class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        int k = 0;
        for (int v : nums)
            if (v != val) nums[k++] = v;
        return k;
    }
};

// ===== Approach 2: swap the matched slot with the last live element. Time O(n), Space O(1).
// Does at most one write per removal instead of one per survivor, so it wins when val is rare.
// It scrambles the order, which is only legal because the problem says order does not matter.
class SolutionSwapTail {
public:
    int removeElement(vector<int>& nums, int val) {
        int n = nums.size(), i = 0;
        while (i < n) {
            if (nums[i] == val) nums[i] = nums[--n];   // do NOT advance i, the pulled-in value is unchecked
            else ++i;
        }
        return n;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int val, vector<int> want) {   // want = survivors, sorted
    for (int which = 0; which < 2; ++which) {
        vector<int> a = nums;
        int k = which ? SolutionSwapTail().removeElement(a, val) : Solution().removeElement(a, val);
        assert(k == (int)want.size());
        vector<int> got(a.begin(), a.begin() + k);
        sort(got.begin(), got.end());                              // order beyond the count is free
        assert(got == want);
    }
}
int main() {
    check({3, 2, 2, 3}, 3, {2, 2});             // sample 1
    check({0, 1, 2, 2, 3, 0, 4, 2}, 2, {0, 0, 1, 3, 4});   // sample 2
    check({}, 0, {});                           // empty input, n = 0 is allowed
    check({1}, 1, {});                          // everything removed
    check({1}, 2, {1});                         // nothing removed
    check({4, 4, 4, 4}, 4, {});                 // all same, all match
    check({4, 4, 4, 4}, 5, {4, 4, 4, 4});       // all same, none match
    check({2, 1, 1, 1}, 2, {1, 1, 1});          // match at the front, the swap-tail case that needs i to stay put
    check({1, 1, 1, 2}, 2, {1, 1, 1});          // match at the very end
    {                                           // n at the stated limit, alternating
        vector<int> a(100);
        for (int i = 0; i < 100; ++i) a[i] = i % 2;
        check(a, 1, vector<int>(50, 0));
    }
    puts("remove-element: ok");
}
#endif
