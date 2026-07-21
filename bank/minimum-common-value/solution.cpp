// minimum-common-value | LC 2540 | Easy | https://leetcode.com/problems/minimum-common-value/
// Approaches: 1) two pointers, advance whichever side is smaller, O(n+m)  <- primary
//             2) binary search each value of the shorter array in the longer one, O(min log max)
// Both arrays are sorted non-decreasing, so the first value the two walks agree on is automatically
// the smallest common one: nothing smaller can appear later on either side. Advancing the smaller
// side is safe because that value cannot be matched by anything still ahead in the other array.
// Non-decreasing means duplicates are allowed, but runs of equal values do not need special
// handling: the walk hits the first copy and returns.
// The two official samples both HAVE a common value, so the -1 path is completely untested by the
// statement. Values are 1..1e9, so 0 is not a legal answer and cannot double as the sentinel.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers. Time O(n+m), Space O(1). PRIMARY.
class Solution {
public:
    int getCommon(vector<int>& nums1, vector<int>& nums2) {
        size_t i = 0, j = 0;
        while (i < nums1.size() && j < nums2.size()) {
            if (nums1[i] == nums2[j]) return nums1[i];
            if (nums1[i] < nums2[j]) ++i;
            else ++j;
        }
        return -1;
    }
};

// ===== Approach 2: binary search. Time O(min(n,m) * log max(n,m)), Space O(1).
// Worth it when the arrays are wildly different sizes: 5 values against 100000 is 5 searches, not
// 100005 steps. Scanning the SHORTER array in increasing order still yields the minimum, because
// the first hit in sorted order is the smallest common value either way.
class SolutionBinarySearch {
public:
    int getCommon(vector<int>& nums1, vector<int>& nums2) {
        const vector<int>& a = nums1.size() <= nums2.size() ? nums1 : nums2;
        const vector<int>& b = nums1.size() <= nums2.size() ? nums2 : nums1;
        for (int v : a)
            if (binary_search(b.begin(), b.end(), v)) return v;   // equality checked, not just "found a slot"
        return -1;
    }
};

// ===== WRONG on purpose: returns 0 instead of -1 when the arrays share nothing. Passes both
// official samples, since neither has an empty intersection, and passes any test whose answer is a
// real value. Separating input: nums1 = [1,2], nums2 = [3,4] wants -1 and this returns 0.
// (The other tempting bug, using lower_bound and treating "not end()" as a hit without comparing
// the value, is already separated by sample 1: it would return 1 for [1,2,3] vs [2,4].)
class SolutionZeroSentinelWRONG {
public:
    int getCommon(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> s(nums1.begin(), nums1.end());
        for (int v : nums2)
            if (s.count(v)) return v;
        return 0;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> a, vector<int> b, int want) {
    assert(Solution().getCommon(a, b) == want);
    assert(SolutionBinarySearch().getCommon(a, b) == want);
}
int main() {
    check({1, 2, 3}, {2, 4}, 2);              // sample 1
    check({1, 2, 3, 6}, {2, 3, 4, 5}, 2);     // sample 2: two common values, the smaller one wins
    check({1, 2}, {3, 4}, -1);                // disjoint, ranges do not even overlap
    check({5, 6}, {1, 2, 3}, -1);             // disjoint the other way, nums1 entirely above nums2
    check({1}, {1}, 1);                       // both at the minimum length, and they match
    check({1}, {2}, -1);                      // both length 1, no match
    check({1, 1, 1, 2}, {1, 1}, 1);           // duplicates on both sides
    check({2, 2, 2}, {1, 2, 3}, 2);           // a run of equal values in nums1
    check({1, 2, 3, 4, 5}, {5}, 5);           // the match is the last element of nums1
    check({1000000000}, {1, 1000000000}, 1000000000);   // value at the stated maximum

    // The 0-instead-of--1 version agrees on both official samples.
    { vector<int> a{1, 2, 3}, b{2, 4};        assert(SolutionZeroSentinelWRONG().getCommon(a, b) == 2); }
    { vector<int> a{1, 2, 3, 6}, b{2, 3, 4, 5}; assert(SolutionZeroSentinelWRONG().getCommon(a, b) == 2); }
    { vector<int> a{1, 2}, b{3, 4};           assert(SolutionZeroSentinelWRONG().getCommon(a, b) == 0); }  // want -1

    {   // both arrays at the stated limit, 10^5 each, with the only common value at the very end.
        // O(n*m) would be 10^10 comparisons here.
        int n = 100000;
        vector<int> a(n), b(n);
        for (int i = 0; i < n; ++i) { a[i] = 2 * i + 1; b[i] = 2 * i + 2; }   // odds vs evens
        check(a, b, -1);
        b[n - 1] = a[n - 1];                                                  // one shared value, the largest
        check(a, b, 2 * n - 1);
    }
    puts("minimum-common-value: ok");
}
#endif
