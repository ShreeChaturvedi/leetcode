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

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int target, int want) {
    assert(Solution().search(nums, target) == want);
    assert(SolutionPivot().search(nums, target) == want);
}
int main() {
    check({4,5,6,7,0,1,2}, 0, 4);                 // sample 1
    check({4,5,6,7,0,1,2}, 3, -1);                // sample 2: absent
    check({1}, 0, -1);                            // sample 3
    check({1}, 1, 0);                             // single element, present
    check({1,3}, 3, 1);                           // two elements, not rotated
    check({3,1}, 1, 1);                           // two elements, rotated
    check({1,2,3,4,5}, 5, 4);                     // not rotated at all
    check({5,1,2,3,4}, 5, 0);                     // pivot at index 0, target is the max
    check({4,5,6,7,0,1,2}, 2, 6);                 // last element
    check({4,5,6,7,0,1,2}, 4, 0);                 // first element
    {                                             // every rotation of every array up to n = 12,
        for (int n = 1; n <= 12; ++n) {           // every target including two misses
            vector<int> base(n);
            for (int i = 0; i < n; ++i) base[i] = 2 * i;         // even values, so odds are absent
            for (int k = 0; k < n; ++k) {
                vector<int> r(base.begin() + k, base.end());
                r.insert(r.end(), base.begin(), base.begin() + k);
                for (int t = -1; t <= 2 * n; ++t) {
                    auto it = find(r.begin(), r.end(), t);
                    int want = it == r.end() ? -1 : (int)(it - r.begin());
                    check(r, t, want);
                }
            }
        }
    }
    {                                             // large: O(n) would still pass here, but this pins
        vector<int> a(200000);                    // the pivot arithmetic at scale
        for (int i = 0; i < 200000; ++i) a[i] = i;
        rotate(a.begin(), a.begin() + 123457, a.end());
        check(a, 199999, (200000 - 123457) - 1);
        check(a, 0, 200000 - 123457);
    }
    puts("search-in-rotated-sorted-array: ok");
}
#endif
