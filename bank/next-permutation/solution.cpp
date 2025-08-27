// next-permutation | LC 31 | Medium | https://leetcode.com/problems/next-permutation/
// Approaches: 1) pivot, successor swap, reverse the suffix  <- primary
// In place, O(1) extra memory, and the last permutation wraps to the first (sorted ascending).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: scan from the right for the pivot. Time O(n), Space O(1). PRIMARY.
// A suffix that is non-increasing is already the largest arrangement of its values, so nothing
// inside it can grow. Find the rightmost i with nums[i] < nums[i+1]: that is the only position
// whose value can be raised. Swap it with the smallest suffix value still greater than it (the
// rightmost such value, since the suffix is non-increasing), which keeps the suffix
// non-increasing. Reversing the suffix then makes it the smallest, giving the NEXT permutation
// rather than just a bigger one.
// No pivot means the whole array descends: it is the last permutation, so reverse it all.
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int n = nums.size(), i = n - 2;
        while (i >= 0 && nums[i] >= nums[i + 1]) --i;        // >= keeps duplicates out of the pivot
        if (i >= 0) {
            int j = n - 1;
            while (nums[j] <= nums[i]) --j;                  // rightmost value strictly above the pivot
            swap(nums[i], nums[j]);
        }
        reverse(nums.begin() + i + 1, nums.end());           // i == -1 reverses everything
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    Solution().nextPermutation(nums);
    assert(nums == want);
}
int main() {
    check({1, 2, 3}, {1, 3, 2});                    // sample
    check({3, 2, 1}, {1, 2, 3});                    // sample: last permutation wraps around
    check({1, 1, 5}, {1, 5, 1});                    // sample: duplicates
    check({1}, {1});                                // single element, n = 1
    check({1, 1}, {1, 1});                          // all equal: already the last permutation
    check({1, 3, 2}, {2, 1, 3});                    // pivot swap forces the suffix reversal
    check({2, 3, 1, 3, 3}, {2, 3, 3, 1, 3});        // successor must be the RIGHTMOST bigger value
    check({0, 0, 100, 100}, {0, 100, 0, 100});      // value range limits
    check({5, 4, 7, 5, 3, 2}, {5, 5, 2, 3, 4, 7});  // pivot at index 1, long descending suffix

    // Agree with std::next_permutation, which has the same wrap-to-sorted contract.
    mt19937 rng(7);
    for (int trial = 0; trial < 20000; ++trial) {
        int n = 1 + rng() % 7;
        vector<int> a(n);
        for (int& v : a) v = rng() % 4;             // small alphabet: lots of duplicates and ties
        vector<int> mine = a, want = a;
        Solution().nextPermutation(mine);
        next_permutation(want.begin(), want.end());
        assert(mine == want);
    }
    {                                               // n = 100, the stated limit
        vector<int> a(100);
        iota(a.begin(), a.end(), 0);
        vector<int> want = a;
        swap(want[98], want[99]);
        check(a, want);
    }
    puts("next-permutation: ok");
}
#endif
