// search-insert-position | LC 35 | Easy | https://leetcode.com/problems/search-insert-position/
// Approaches: 1) lower_bound binary search O(log n) <- primary  2) closed-interval variant returning lo
// This is LC 704 with the "not found" branch given a meaning: return where it would go, not -1.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: lower_bound, half-open [lo, hi). Time O(log n), Space O(1). PRIMARY.
// Never return early on a hit. The loop's invariant is "every index < lo has nums[i] < target and
// every index >= hi has nums[i] >= target", so when lo == hi that common value is both the index of
// target and the slot it would be inserted into. One loop covers both cases, which is why the
// distinct values in the constraints do not need a special case.
class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int lo = 0, hi = nums.size();                    // hi == n so the answer can be "past the end"
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }
};

// ===== Approach 2: closed interval [lo, hi]. Time O(log n), Space O(1).
// hi starts at n - 1 and both branches step past mid, so the loop ends with hi == lo - 1 and lo
// sitting on the first element not less than target. Same answer, and it shows why the early
// return in the plain-search version is what breaks the insert case.
class SolutionClosed {
public:
    int searchInsert(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < target) lo = mid + 1;
            else hi = mid - 1;
        }
        return lo;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int target, int want) {
    assert(Solution().searchInsert(nums, target) == want);
    assert(SolutionClosed().searchInsert(nums, target) == want);
    assert(want == (int)(lower_bound(nums.begin(), nums.end(), target) - nums.begin()));
}
int main() {
    check({1, 3, 5, 6}, 5, 2);                           // sample 1: present
    check({1, 3, 5, 6}, 2, 1);                           // sample 2: insert in the middle
    check({1, 3, 5, 6}, 7, 4);                           // sample 3: insert past the end
    check({1, 3, 5, 6}, 0, 0);                           // insert at the front
    check({1}, 1, 0);                                    // single element, hit
    check({1}, 0, 0);                                    // single element, insert before
    check({1}, 2, 1);                                    // single element, insert after
    check({-10000, 0, 10000}, -10000, 0);                // boundary values from the constraints
    check({-10000, 0, 10000}, 10000, 2);
    {                                                    // large: n = 1e4, every gap and every hit
        int n = 10000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = 2 * i;
        for (int i = 0; i < n; ++i) {
            assert(Solution().searchInsert(a, 2 * i) == i);
            assert(Solution().searchInsert(a, 2 * i - 1) == i);   // lands in the gap below
        }
        assert(Solution().searchInsert(a, 2 * n) == n);
    }
    puts("search-insert-position: ok");
}
#endif
