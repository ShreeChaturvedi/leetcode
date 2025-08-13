// binary-search | LC 704 | Easy | https://leetcode.com/problems/binary-search/
// Approaches: 1) half-open [lo, hi) binary search O(log n) <- primary  2) closed [lo, hi] variant
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: half-open interval [lo, hi). Time O(log n), Space O(1). PRIMARY.
// The invariant is "the answer, if any, lies in [lo, hi)". hi starts at n (one past the end), never
// n - 1, so the loop condition is lo < hi and neither branch can skip the answer: mid is discarded
// only when nums[mid] != target. mid = lo + (hi - lo) / 2 instead of (lo + hi) / 2 avoids the
// overflow you get once lo + hi exceeds INT_MAX; the constraints here (n <= 1e4) do not, but the
// habit is the point.
class Solution {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = nums.size();
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[mid] < target) lo = mid + 1;        // target is strictly right of mid
            else hi = mid;                               // mid is already too big, exclude it
        }
        return -1;
    }
};

// ===== Approach 2: closed interval [lo, hi]. Time O(log n), Space O(1).
// Same search, different bookkeeping: hi is a valid index, so the loop runs while lo <= hi and both
// branches must move past mid. Writing hi = mid here is the classic infinite loop.
class SolutionClosed {
public:
    int search(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return mid;
            if (nums[mid] < target) lo = mid + 1;
            else hi = mid - 1;
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int target, int want) {
    assert(Solution().search(nums, target) == want);
    assert(SolutionClosed().search(nums, target) == want);
}
int main() {
    check({-1, 0, 3, 5, 9, 12}, 9, 4);                   // sample 1
    check({-1, 0, 3, 5, 9, 12}, 2, -1);                  // sample 2, absent
    check({5}, 5, 0);                                    // single element, hit
    check({5}, -5, -1);                                  // single element, miss
    check({1, 2, 3, 4}, 1, 0);                           // first slot
    check({1, 2, 3, 4}, 4, 3);                           // last slot
    check({1, 2, 3, 4}, 0, -1);                          // below the range
    check({1, 2, 3, 4}, 5, -1);                          // above the range
    check({-10000, 9999}, -10000, 0);                    // boundary values from the constraints
    {                                                    // large: every index found in O(log n)
        vector<int> a(10000);
        for (int i = 0; i < 10000; ++i) a[i] = 2 * i - 10000;
        for (int i = 0; i < 10000; ++i) assert(Solution().search(a, 2 * i - 10000) == i);
        for (int i = 0; i < 10000; ++i) assert(Solution().search(a, 2 * i - 9999) == -1);
    }
    puts("binary-search: ok");
}
#endif
