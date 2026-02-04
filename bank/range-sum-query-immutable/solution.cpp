// range-sum-query-immutable | LC 303 | Easy | https://leetcode.com/problems/range-sum-query-immutable/
// Approaches: 1) re-sum per query O(n)  2) prefix sums, O(n) build + O(1) query  <- primary
//
// "Immutable" is the whole hint: nums never changes after the constructor, so pay once. Build
// pre[i+1] = nums[0..i], then sumRange(l, r) = pre[r+1] - pre[l]. The off-by-one that bites is
// using pre[r] - pre[l]; the +1 offset exists so that l == 0 needs no branch.
//
// Overflow: 1e4 elements of magnitude 1e5 gives |sum| <= 1e9, inside int32 (2.147e9). int prefix
// sums are safe here. They would not be at 1e5 elements, which is why 304/307 restate the bound.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: prefix sums. Build O(n), query O(1), Space O(n). PRIMARY.
class NumArray {
    vector<int> pre;  // pre[i] = sum of the first i elements; pre[0] = 0

public:
    NumArray(vector<int>& nums) : pre(nums.size() + 1, 0) {
        for (size_t i = 0; i < nums.size(); ++i) pre[i + 1] = pre[i] + nums[i];
    }

    int sumRange(int left, int right) { return pre[right + 1] - pre[left]; }
};

// ===== Approach 1: keep the array, add up the window each call. Build O(1), query O(n).
// 1e4 queries over 1e4 elements is 1e8 adds, which is the point: it is the version that motivates
// precomputing. Kept for the derivation.
class NumArrayBrute {
    vector<int> a;

public:
    NumArrayBrute(vector<int>& nums) : a(nums) {}

    int sumRange(int left, int right) {
        int s = 0;
        for (int i = left; i <= right; ++i) s += a[i];
        return s;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // the sample operation sequence, asserting each return
        vector<int> nums{-2, 0, 3, -5, 2, -1};
        NumArray obj(nums);
        assert(obj.sumRange(0, 2) == 1);
        assert(obj.sumRange(2, 5) == -1);
        assert(obj.sumRange(0, 5) == -3);
        NumArrayBrute b(nums);
        assert(b.sumRange(0, 2) == 1);
        assert(b.sumRange(2, 5) == -1);
        assert(b.sumRange(0, 5) == -3);
    }
    {  // single element (nums.length >= 1), and left == right generally
        vector<int> nums{5};
        NumArray obj(nums);
        assert(obj.sumRange(0, 0) == 5);
        vector<int> neg{-100000};
        NumArray o2(neg);
        assert(o2.sumRange(0, 0) == -100000);
    }
    {  // left == right on every index of a mixed array: catches pre[r] - pre[l] off by one
        vector<int> nums{4, -3, 0, 9, -9};
        NumArray obj(nums);
        for (int i = 0; i < 5; ++i) assert(obj.sumRange(i, i) == nums[i]);
    }
    {  // the extreme totals: 1e4 * 1e5 = 1e9 either sign, still int32
        vector<int> hi(10000, 100000);
        NumArray a(hi);
        assert(a.sumRange(0, 9999) == 1000000000);
        vector<int> lo(10000, -100000);
        NumArray b(lo);
        assert(b.sumRange(0, 9999) == -1000000000);
        assert(b.sumRange(9999, 9999) == -100000);
    }
    {  // stress at the stated limits: 1e4 elements, 1e4 queries, cross-checked against the brute
        mt19937 rng(303);
        int n = 10000;
        vector<int> nums(n);
        for (int& x : nums) x = (int)(rng() % 200001) - 100000;
        NumArray fast(nums);
        NumArrayBrute slow(nums);
        for (int q = 0; q < 10000; ++q) {
            int l = rng() % n, r = rng() % n;
            if (l > r) swap(l, r);
            assert(fast.sumRange(l, r) == slow.sumRange(l, r));
        }
    }
    puts("range-sum-query-immutable: ok");
}
#endif
