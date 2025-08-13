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
