// move-zeroes | LC 283 | Easy | https://leetcode.com/problems/move-zeroes/
// Approaches: 1) write pointer, compact then pad O(n)  <- primary  2) swap in one pass O(n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: write pointer. Time O(n), Space O(1). PRIMARY.
// Copy every non-zero forward to the next free slot, then zero the tail.
// Relative order of the non-zeros is preserved because the copy is left to right.
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int w = 0;                                        // next slot to write
        for (int x : nums)
            if (x != 0) nums[w++] = x;
        while (w < (int)nums.size()) nums[w++] = 0;
    }
};

// ===== Approach 2: swap in one pass. Time O(n), Space O(1). Same complexity, one loop instead of two.
// Every swap trades a non-zero at r with the zero at l, so the zeros drift right in order. It writes
// more than approach 1 on zero-heavy input (two stores per non-zero) but never touches the tail twice.
class SolutionSwap {
public:
    void moveZeroes(vector<int>& nums) {
        int l = 0;
        for (int r = 0; r < (int)nums.size(); ++r)
            if (nums[r] != 0) swap(nums[l++], nums[r]);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    vector<int> copy = nums;
    Solution().moveZeroes(nums);
    assert(nums == want);
    SolutionSwap().moveZeroes(copy);
    assert(copy == want);
}
int main() {
    check({0, 1, 0, 3, 12}, {1, 3, 12, 0, 0});            // sample
    check({0}, {0});                                      // single zero
    check({1}, {1});                                      // single non-zero
    check({1, 2, 3}, {1, 2, 3});                          // nothing to move
    check({0, 0, 0}, {0, 0, 0});                          // all zeros
    check({0, 0, 1}, {1, 0, 0});                          // zeros lead
    check({1, 0, 0}, {1, 0, 0});                          // zeros already trail
    check({4, 2, 4, 0, 0, 3, 0, 5, 1, 0}, {4, 2, 4, 3, 5, 1, 0, 0, 0, 0});  // order kept
    {                                                     // large: n at the stated 10^4 limit
        vector<int> a(10000, 0);
        for (int i = 0; i < 10000; i += 3) a[i] = i + 1;
        vector<int> want;
        for (int i = 0; i < 10000; i += 3) want.push_back(i + 1);
        want.resize(10000, 0);
        vector<int> b = a;
        Solution().moveZeroes(a);
        assert(a == want);
        SolutionSwap().moveZeroes(b);
        assert(b == want);
    }
    puts("move-zeroes: ok");
}
#endif
