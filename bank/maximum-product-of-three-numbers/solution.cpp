// maximum-product-of-three-numbers | LC 628 | Easy | https://leetcode.com/problems/maximum-product-of-three-numbers/
// Approaches: 1) sort, compare the top three against the bottom two plus the top one, O(n log n)
//             2) one pass tracking the three largest and the two smallest, O(n)  <- primary
// Only two candidates can ever win. The product of three is largest either when all three are the
// biggest values, or when two of them are the most negative values (their product is a large
// positive) multiplied by the single biggest value. Any other combination is dominated: a mix of
// one negative and two positives is negative, and three negatives is negative.
// No overflow: |nums[i]| <= 1000, so |product| <= 1000^3 = 1e9 < INT_MAX = 2147483647. Plain int
// arithmetic is safe here, which is why the return type can be int at all.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: one pass, five running extremes. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int maximumProduct(vector<int>& nums) {
        int max1 = INT_MIN, max2 = INT_MIN, max3 = INT_MIN;   // max1 >= max2 >= max3
        int min1 = INT_MAX, min2 = INT_MAX;                   // min1 <= min2
        for (int v : nums) {
            if (v > max1)      { max3 = max2; max2 = max1; max1 = v; }
            else if (v > max2) { max3 = max2; max2 = v; }
            else if (v > max3) { max3 = v; }
            if (v < min1)      { min2 = min1; min1 = v; }
            else if (v < min2) { min2 = v; }
        }
        return max(max1 * max2 * max3, min1 * min2 * max1);
    }
};

// ===== Approach 1: sort. Time O(n log n), Space O(1). The obvious version, same two candidates.
class SolutionSort {
public:
    int maximumProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        return max(nums[n - 1] * nums[n - 2] * nums[n - 3], nums[0] * nums[1] * nums[n - 1]);
    }
};

// ===== WRONG on purpose: sort and multiply the three largest. This passes every official sample,
// including nums = [-1,-2,-3] where the three largest ARE the whole array, so nothing in the
// statement's examples exercises the negative-pair case. It loses on [-10,-10,1,2,3]: the answer is
// (-10)*(-10)*3 = 300, this returns 1*2*3 = 6.
class SolutionTopThreeWRONG {
public:
    int maximumProduct(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        return nums[n - 1] * nums[n - 2] * nums[n - 3];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    { auto a = nums; assert(Solution().maximumProduct(a) == want); }
    { auto a = nums; assert(SolutionSort().maximumProduct(a) == want); }
}
int main() {
    check({1, 2, 3}, 6);                    // sample 1, n at the minimum
    check({1, 2, 3, 4}, 24);                // sample 2
    check({-1, -2, -3}, -6);                // sample 3: all negative, the least negative three win
    check({-10, -10, 1, 2, 3}, 300);        // the whole point: two big negatives beat three positives
    check({-10, -10, 1, 2, 30}, 3000);      // same, and the third factor is the single largest
    check({-4, -3, -2, -1}, -6);            // all negative, n > 3: (-1)*(-2)*(-3), not (-4)*(-3)*(-1)
    check({-1, 0, 1}, 0);                   // zero is the best available
    check({-5, -4, 0, 1}, 20);              // negative pair times a positive beats anything with 0
    check({0, 0, 0, 0}, 0);                 // all same
    check({1000, 1000, 1000}, 1000000000);  // largest representable answer, 1e9, still fits in int
    check({-1000, -1000, -1000}, -1000000000);
    check({-1000, -1000, -1000, 1000}, 1000000000);   // most negative pair times the largest value

    // The three-largest shortcut agrees on all three official samples and only breaks with a
    // dominant negative pair.
    { vector<int> a{1, 2, 3};   assert(SolutionTopThreeWRONG().maximumProduct(a) == 6); }
    { vector<int> a{1, 2, 3, 4}; assert(SolutionTopThreeWRONG().maximumProduct(a) == 24); }
    { vector<int> a{-1, -2, -3}; assert(SolutionTopThreeWRONG().maximumProduct(a) == -6); }
    { vector<int> a{-10, -10, 1, 2, 3}; assert(SolutionTopThreeWRONG().maximumProduct(a) == 6); }  // want 300

    {   // n at the stated limit, 10^4 values, with the winning pair buried in the middle
        vector<int> a(10000);
        for (int i = 0; i < 10000; ++i) a[i] = i % 7;      // values 0..6
        a[5000] = -1000; a[5001] = -999; a[9999] = 6;
        check(a, 1000 * 999 * 6);
    }
    puts("maximum-product-of-three-numbers: ok");
}
#endif
