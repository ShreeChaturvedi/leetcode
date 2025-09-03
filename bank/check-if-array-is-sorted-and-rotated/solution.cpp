// check-if-array-is-sorted-and-rotated | LC 1752 | Easy
// https://leetcode.com/problems/check-if-array-is-sorted-and-rotated/
// Approaches: 1) try all n rotations O(n^2)  2) count the wrap-around descents O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: count descents on the circle. Time O(n), Space O(1). PRIMARY.
// A non-decreasing array rotated by k has exactly one place on the circle where the value drops,
// at the seam (zero drops if k == 0 or every element is equal). Two or more drops cannot come from
// any rotation. Comparing nums[i] > nums[(i+1)%n] over the whole circle counts the seam too, which
// is exactly what you want: it also rejects things like [2,1,3,4] where the wrap makes a second drop.
// Duplicates are handled for free because only a strict > counts.
class Solution {
public:
    bool check(vector<int>& nums) {
        int n = nums.size(), drops = 0;
        for (int i = 0; i < n; ++i)
            if (nums[i] > nums[(i + 1) % n]) ++drops;
        return drops <= 1;
    }
};

// ===== Approach 1: brute force over every rotation. Time O(n^2), Space O(1). The derivation.
// Test each of the n rotation offsets for sortedness. n <= 100 so it passes, but it hides the fact
// that a single circular descent already characterizes the answer.
class SolutionBrute {
public:
    bool check(vector<int>& nums) {
        int n = nums.size();
        for (int k = 0; k < n; ++k) {
            bool ok = true;
            for (int i = 0; i + 1 < n && ok; ++i)
                if (nums[(k + i) % n] > nums[(k + i + 1) % n]) ok = false;
            if (ok) return true;
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check_both(vector<int> nums, bool want) {
    assert(Solution().check(nums) == want);
    assert(SolutionBrute().check(nums) == want);
}
int main() {
    check_both({3, 4, 5, 1, 2}, true);                 // sample 1, rotated by 3
    check_both({2, 1, 3, 4}, false);                   // sample 2, two circular drops
    check_both({1, 2, 3}, true);                       // sample 3, zero rotation
    check_both({1}, true);                             // single element
    check_both({2, 1}, true);                          // rotation of [1,2]
    check_both({7, 7, 7, 7}, true);                    // all same, zero drops
    check_both({1, 1, 1, 0, 1}, true);                 // rotation of [0,1,1,1,1]; equal ends, no drop
    check_both({6, 10, 6}, true);                      // duplicates on both sides of the seam
    check_both({3, 5, 1, 2, 3}, true);                 // wrap compares 3 > 3, which is not a drop
    check_both({100, 1, 2, 3, 100}, true);             // equal first and last, still one seam
    check_both({5, 6, 7, 1, 2, 3, 4}, true);           // classic rotated sorted
    check_both({1, 2, 3, 4, 5, 6, 7}, true);
    check_both({1, 3, 2}, false);                      // interior drop plus the wrap drop
    check_both({1, 2, 3, 1, 2}, false);                // looks rotated locally, two circular drops
    check_both({3, 1, 2, 1}, false);                   // duplicate value in the wrong place
    check_both({7, 6, 5, 4, 3, 2, 1}, false);          // strictly decreasing, n-1 drops
    {                                                  // n at the limit: rotated by 1
        vector<int> a;
        for (int v = 2; v <= 100; ++v) a.push_back(v);
        a.push_back(1);
        assert((int)a.size() == 100);
        check_both(a, true);
    }
    puts("check-if-array-is-sorted-and-rotated: ok");
}
#endif
