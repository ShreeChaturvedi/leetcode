// median-of-two-sorted-arrays | LC 4 | Hard | https://leetcode.com/problems/median-of-two-sorted-arrays/
// Approaches: 1) merge and index O(m+n)  2) binary search the partition O(log min(m,n))  <- primary
// The problem demands O(log(m+n)), so the merge is only the reference you check against.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: binary search the partition point. Time O(log min(m,n)), Space O(1). PRIMARY.
// Do not search for the median value, search for where to CUT. Take i elements from nums1 and
// j = (m+n+1)/2 - i from nums2 into the left half; j is forced, so there is one unknown. The cut
// is correct when every left element is <= every right element, which reduces to two checks:
// left1 <= right2 and left2 <= right1. Then the median reads straight off the four border values.
// Binary search the SHORTER array so i stays in range and j cannot fall outside [0, n].
// The +1 in (m+n+1)/2 puts the extra element on the left when the total is odd, so the odd-case
// median is max(left1, left2) with no special casing of which array it came from.
// The sentinels are the whole trick for the empty-side cases: a missing left neighbour is -inf
// (never blocks) and a missing right neighbour is +inf (never blocks).
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() > nums2.size()) return findMedianSortedArrays(nums2, nums1);
        int m = nums1.size(), n = nums2.size(), lo = 0, hi = m;
        while (lo <= hi) {
            int i = lo + (hi - lo) / 2;
            int j = (m + n + 1) / 2 - i;
            long long left1  = i == 0 ? LLONG_MIN : nums1[i - 1];
            long long right1 = i == m ? LLONG_MAX : nums1[i];
            long long left2  = j == 0 ? LLONG_MIN : nums2[j - 1];
            long long right2 = j == n ? LLONG_MAX : nums2[j];
            if (left1 > right2) hi = i - 1;              // took too many from nums1
            else if (left2 > right1) lo = i + 1;         // took too few
            else if ((m + n) % 2) return (double)max(left1, left2);
            else return (max(left1, left2) + min(right1, right2)) / 2.0;
        }
        return 0.0;                                      // unreachable for sorted inputs
    }
};

// ===== Approach 1: merge the two arrays, read the middle. Time O(m+n), Space O(m+n).
// Passes the judge (m + n <= 2000) but not the stated complexity bound.
class SolutionMerge {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        vector<int> all;
        all.reserve(nums1.size() + nums2.size());
        merge(nums1.begin(), nums1.end(), nums2.begin(), nums2.end(), back_inserter(all));
        int k = all.size();
        return k % 2 ? all[k / 2] : (all[k / 2 - 1] + all[k / 2]) / 2.0;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> a, vector<int> b, double want) {
    assert(fabs(Solution().findMedianSortedArrays(a, b) - want) < 1e-9);
    assert(fabs(Solution().findMedianSortedArrays(b, a) - want) < 1e-9);   // argument order must not matter
    assert(fabs(SolutionMerge().findMedianSortedArrays(a, b) - want) < 1e-9);
}
int main() {
    check({1, 3}, {2}, 2.0);                       // sample, odd total
    check({1, 2}, {3, 4}, 2.5);                    // sample, even total
    check({}, {1}, 1.0);                           // one array empty (m == 0 is allowed)
    check({}, {2, 3}, 2.5);
    check({1}, {1}, 1.0);                          // duplicates across arrays
    check({0, 0}, {0, 0}, 0.0);                    // all equal
    check({1, 2, 3}, {4, 5, 6}, 3.5);              // disjoint ranges, left array first
    check({4, 5, 6}, {1, 2, 3}, 3.5);              // ...and reversed
    check({-1000000, 1000000}, {-1000000, 1000000}, 0.0);   // value range limits
    check({1, 1, 1, 1, 1}, {1, 1, 2}, 1.0);        // heavy ties: the partition must not stall
    check({1, 3, 5, 7, 9}, {2}, 4.0);              // very lopsided sizes

    mt19937 rng(3);                                // agree with the merge reference
    for (int trial = 0; trial < 20000; ++trial) {
        int m = rng() % 8, n = rng() % 8;
        if (m + n == 0) continue;                  // the constraints guarantee m + n >= 1
        vector<int> a(m), b(n);
        for (int& v : a) v = (int)(rng() % 12) - 6;
        for (int& v : b) v = (int)(rng() % 12) - 6;
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        double want = SolutionMerge().findMedianSortedArrays(a, b);
        assert(fabs(Solution().findMedianSortedArrays(a, b) - want) < 1e-9);
    }
    {                                              // m = n = 1000, the size limit
        vector<int> a(1000), b(1000);
        for (int i = 0; i < 1000; ++i) { a[i] = 2 * i; b[i] = 2 * i + 1; }
        check(a, b, 999.5);                        // merged is 0..1999, median (999+1000)/2
    }
    puts("median-of-two-sorted-arrays: ok");
}
#endif
