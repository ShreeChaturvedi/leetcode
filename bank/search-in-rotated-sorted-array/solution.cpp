// search-in-rotated-sorted-array | LC 33 | Medium | https://leetcode.com/problems/search-in-rotated-sorted-array/
// Approaches: 1) one-pass binary search on the sorted half <- primary  2) find the pivot, then a plain binary search
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: single binary search. Time O(log n), Space O(1). PRIMARY.
// Key fact: for any mid, at least one of [lo, mid] and [mid, hi] is fully sorted. Identify which by
// comparing nums[lo] to nums[mid], then decide whether target lies inside that sorted half. Values are
// distinct, so the comparisons are strict and there is no ambiguous case (that is LC 81, not this one).
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[lo] <= nums[mid]) {                        // left half [lo, mid] is sorted
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {                                            // right half [mid, hi] is sorted
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return -1;
    }
};

// ===== Approach 2: locate the rotation pivot first, then binary search the correct segment.
// Two passes of O(log n). Slower in constant factor but the reasoning splits into two easy pieces, and
// the pivot search is exactly LC 153. Kept because it is the derivation of approach 1.
class SolutionPivot {
public:
    int search(vector<int>& nums, int target) {
        int n = nums.size();
        int lo = 0, hi = n - 1;
        while (lo < hi) {                                       // pivot = index of the minimum
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] > nums[hi]) lo = mid + 1;
            else hi = mid;
        }
        int pivot = lo;
        auto bsearch = [&](int l, int r) {
            while (l <= r) {
                int mid = l + (r - l) / 2;
                if (nums[mid] == target) return mid;
                if (nums[mid] < target) l = mid + 1;
                else r = mid - 1;
            }
            return -1;
        };
        int hit = bsearch(0, pivot - 1);
        return hit != -1 ? hit : bsearch(pivot, n - 1);
    }
};
