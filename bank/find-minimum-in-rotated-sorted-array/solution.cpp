// find-minimum-in-rotated-sorted-array | LC 153 | Medium | https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/
// Approaches: 1) binary search against nums[hi] <- primary  2) binary search against nums[0] with an early exit
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: compare mid to the RIGHT end. Time O(log n), Space O(1). PRIMARY.
// Invariant: the minimum is always inside [lo, hi]. If nums[mid] > nums[hi] the minimum is strictly
// right of mid; otherwise mid is itself a candidate, so hi = mid (never mid - 1). Loop is `lo < hi`
// and never touches nums[lo], which is why the non-rotated array falls out for free.
// Comparing to nums[lo] instead does NOT work without a special case: on a non-rotated array
// nums[mid] >= nums[lo] would send the search right, away from the answer.
class Solution {
public:
    int findMin(vector<int>& nums) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] > nums[hi]) lo = mid + 1;    // minimum is in (mid, hi]
            else hi = mid;                             // minimum is in [lo, mid]
        }
        return nums[lo];
    }
};

// ===== Approach 2: compare to nums[0], with the not-rotated case handled up front.
// Shows why approach 1 prefers the right end: this one needs the explicit `nums[0] <= nums[n-1]` guard.
class SolutionLeftAnchor {
public:
    int findMin(vector<int>& nums) {
        int n = nums.size();
        if (nums[0] <= nums[n - 1]) return nums[0];     // not rotated (or rotated n times)
        int lo = 0, hi = n - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] >= nums[0]) lo = mid + 1;     // still on the high (left) run
            else hi = mid;
        }
        return nums[lo];
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().findMin(nums) == want);
    assert(SolutionLeftAnchor().findMin(nums) == want);
}
int main() {
    check({3,4,5,1,2}, 1);                        // sample 1
    check({4,5,6,7,0,1,2}, 0);                    // sample 2
    check({11,13,15,17}, 11);                     // sample 3: not rotated
    check({1}, 1);                                // single element
    check({2,1}, 1);                              // two elements, rotated
    check({1,2}, 1);                              // two elements, sorted
    check({2,3,4,5,1}, 1);                        // minimum is last
    check({5,1,2,3,4}, 1);                        // minimum is second
    check({-5000,-1,0,4999}, -5000);              // negatives, stated value range
    {                                             // every rotation of every array up to n = 20
        for (int n = 1; n <= 20; ++n) {
            vector<int> base(n);
            iota(base.begin(), base.end(), -n / 2);
            for (int k = 0; k < n; ++k) {
                vector<int> r(base.begin() + k, base.end());
                r.insert(r.end(), base.begin(), base.begin() + k);
                check(r, base[0]);
            }
        }
    }
    {                                             // large, pivot near the end
        vector<int> a(5000);
        iota(a.begin(), a.end(), 0);
        rotate(a.begin(), a.begin() + 4999, a.end());
        check(a, 0);
    }
    puts("find-minimum-in-rotated-sorted-array: ok");
}
#endif
