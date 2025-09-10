// find-first-and-last-position-of-element-in-sorted-array | LC 34 | Medium | https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
// Approaches: 1) two lower-bound searches, hand rolled O(log n)  <- primary  2) std::equal_range O(log n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two lower_bound searches. Time O(log n), Space O(1). PRIMARY.
// firstGE(target) gives the left end. The right end is firstGE(target + 1) - 1: reusing the same
// primitive avoids writing a second, subtly different upper-bound loop. target + 1 is computed in
// long long so a target of INT_MAX cannot wrap.
class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int lo = firstGE(nums, target);
        if (lo == (int)nums.size() || nums[lo] != target) return {-1, -1};
        return {lo, firstGE(nums, (long long)target + 1) - 1};
    }

private:
    // smallest index i with nums[i] >= t, or nums.size() if none
    static int firstGE(const vector<int>& a, long long t) {
        int lo = 0, hi = (int)a.size();                   // hi is exclusive, so the "not found" answer is representable
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (a[mid] < t) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }
};

// ===== Approach 2: std::equal_range. Time O(log n), Space O(1). What to write when the library is allowed.
// equal_range returns [lower_bound, upper_bound); empty means absent, and the last index is second - 1.
class SolutionSTL {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        auto [lo, hi] = equal_range(nums.begin(), nums.end(), target);
        if (lo == hi) return {-1, -1};
        return {(int)(lo - nums.begin()), (int)(hi - nums.begin()) - 1};
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int target, vector<int> want) {
    assert(Solution().searchRange(nums, target) == want);
    assert(SolutionSTL().searchRange(nums, target) == want);
}
int main() {
    check({5, 7, 7, 8, 8, 10}, 8, {3, 4});                // sample 1
    check({5, 7, 7, 8, 8, 10}, 6, {-1, -1});              // sample 2, absent but in range
    check({}, 0, {-1, -1});                               // sample 3, empty array
    check({1}, 1, {0, 0});                                // single element, hit
    check({1}, 2, {-1, -1});                              // single element, miss
    check({2, 2, 2, 2}, 2, {0, 3});                       // every element matches
    check({1, 2, 3}, 0, {-1, -1});                        // below the whole array
    check({1, 2, 3}, 9, {-1, -1});                        // above the whole array
    check({-1000000000, 1000000000}, 1000000000, {1, 1}); // value bounds from the constraints
    {                                                     // target == INT_MAX, the target + 1 overflow trap
        vector<int> a{INT_MAX - 1, INT_MAX, INT_MAX};
        assert((Solution().searchRange(a, INT_MAX) == vector<int>{1, 2}));
        assert((SolutionSTL().searchRange(a, INT_MAX) == vector<int>{1, 2}));
    }
    {                                                     // large: n at the 10^5 limit, one long run
        vector<int> a(100000);
        for (int i = 0; i < 100000; ++i) a[i] = i / 1000;  // 100 values, 1000 copies each
        for (int v = 0; v < 100; ++v) {
            assert((Solution().searchRange(a, v) == vector<int>{v * 1000, v * 1000 + 999}));
            assert((SolutionSTL().searchRange(a, v) == vector<int>{v * 1000, v * 1000 + 999}));
        }
        assert((Solution().searchRange(a, 100) == vector<int>{-1, -1}));
    }
    puts("find-first-and-last-position-of-element-in-sorted-array: ok");
}
#endif
