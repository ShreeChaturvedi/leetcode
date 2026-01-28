// build-array-from-permutation | LC 1920 | Easy | https://leetcode.com/problems/build-array-from-permutation/
// Approaches: 1) in-place base-n encoding, two passes, no scratch array  <- primary (the follow-up)
//             2) the obvious ans[i] = nums[nums[i]] into a fresh vector
// ans[i] = nums[nums[i]] is one line. The only interesting part is the stated follow-up: do it with
// O(1) extra memory. The returned vector is required output, not "extra space", so the trick is to
// build the answer inside nums itself and return nums.
//
// The encoding: pack two numbers into one slot as old + n * new. Both old and new live in [0, n),
// so `x % n` recovers the old value and `x / n` recovers the new one, and nothing is ever lost.
// This works precisely because the value range equals the index range, which is what "nums is a
// permutation of 0..n-1" buys you. The only limit is that the packed value n*(n-1) + (n-1) = n^2 - 1
// must fit the element type. Here n <= 1000, so n^2 - 1 <= 999999, nowhere near INT_MAX. At
// n > 46340 an int would overflow and the trick would need a wider type.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: encode both values in one slot, then decode. Time O(n), Space O(1) extra. PRIMARY.
// Pass 1 must read the OLD value at nums[i], and nums[nums[i]] may already have been encoded by an
// earlier iteration. Hence `% n` on the read: it strips any new value that got packed on top.
class Solution {
public:
    vector<int> buildArray(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; ++i)
            nums[i] += n * (nums[nums[i]] % n);   // low digit stays old, high digit is the answer
        for (int i = 0; i < n; ++i)
            nums[i] /= n;                          // drop the old value, keep the answer
        return nums;
    }
};

// ===== Approach 2: the direct read. Time O(n), Space O(n) for the output.
// What everyone writes first. Correct, and fine unless the follow-up is asked.
class SolutionDirect {
public:
    vector<int> buildArray(vector<int>& nums) {
        int n = nums.size();
        vector<int> ans(n);
        for (int i = 0; i < n; ++i) ans[i] = nums[nums[i]];
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    vector<int> a = nums, b = nums;
    assert(Solution().buildArray(a) == want);
    assert(SolutionDirect().buildArray(b) == want);
}

int main() {
    check({0,2,1,5,3,4}, {0,1,2,4,5,3});                 // sample 1
    check({5,0,1,2,3,4}, {4,5,0,1,2,3});                 // sample 2
    check({0}, {0});                                     // n == 1, the only 1-permutation
    check({1,0}, {0,1});                                 // the swap: nums[nums[i]] == i, an involution
    check({1,2,3,4,0}, {2,3,4,0,1});                     // a single 5-cycle, every slot moves
    check({0,1,2,3}, {0,1,2,3});                         // identity: encoding must survive nums[i] == i

    {   // in-place encode must be immune to read order: an already-encoded slot is read back with % n.
        // A reversal is the worst case, every i reads a slot on the other side of the array.
        int n = 1000;                                     // the stated upper bound
        vector<int> nums(n);
        for (int i = 0; i < n; ++i) nums[i] = n - 1 - i;
        vector<int> want(n);
        for (int i = 0; i < n; ++i) want[i] = nums[nums[i]];
        vector<int> a = nums;
        assert(Solution().buildArray(a) == want);
    }
    {   // random permutations cross-checked against the direct read, at the stated limit.
        mt19937 rng(1920);
        for (int trial = 0; trial < 200; ++trial) {
            int n = 1 + (int)(rng() % 1000);
            vector<int> nums(n);
            iota(nums.begin(), nums.end(), 0);
            shuffle(nums.begin(), nums.end(), rng);
            vector<int> a = nums, b = nums;
            assert(Solution().buildArray(a) == SolutionDirect().buildArray(b));
        }
    }
    puts("build-array-from-permutation: ok");
}
#endif
