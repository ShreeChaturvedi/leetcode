// merge-sorted-array | LC 88 | Easy | https://leetcode.com/problems/merge-sorted-array/
// Approaches: 1) copy then sort O((m+n)log(m+n))  2) merge backwards O(m+n) in place  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: three pointers, walking backwards. Time O(m+n), Space O(1). PRIMARY.
// Merging forwards would overwrite nums1's unread elements. The tail of nums1 is the free
// space, so write the LARGEST remaining value there and move inward; the write cursor is
// always at or ahead of the read cursor, so nothing is clobbered.
// Only nums2's leftovers need a cleanup loop: if nums1's are left they are already in place.
class Solution {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        int i = m - 1, j = n - 1, w = m + n - 1;
        while (j >= 0)                                   // i running out is fine, j is not
            nums1[w--] = (i >= 0 && nums1[i] > nums2[j]) ? nums1[i--] : nums2[j--];
    }
};

// ===== Approach 1: overwrite the tail and sort. Time O((m+n)log(m+n)), Space O(1) extra.
// Throws away the fact that both halves are already sorted. Fine for m+n <= 200, but it is
// the answer the follow-up ("can you do it in O(m+n)?") is asking you to beat.
class SolutionSort {
public:
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        for (int j = 0; j < n; ++j) nums1[m + j] = nums2[j];
        sort(nums1.begin(), nums1.end());
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums1, int m, vector<int> nums2, vector<int> want) {
    int n = nums2.size();
    for (int which = 0; which < 2; ++which) {
        vector<int> a = nums1, b = nums2;
        if (which) SolutionSort().merge(a, m, b, n); else Solution().merge(a, m, b, n);
        assert(a == want);
    }
}
int main() {
    check({1, 2, 3, 0, 0, 0}, 3, {2, 5, 6}, {1, 2, 2, 3, 5, 6});   // sample
    check({1}, 1, {}, {1});                                        // sample: n == 0
    check({0}, 0, {1}, {1});                                       // sample: m == 0
    check({4, 5, 6, 0, 0, 0}, 3, {1, 2, 3}, {1, 2, 3, 4, 5, 6});   // all of nums2 goes first
    check({1, 2, 3, 0, 0, 0}, 3, {4, 5, 6}, {1, 2, 3, 4, 5, 6});   // all of nums1 goes first
    check({2, 2, 0, 0}, 2, {2, 2}, {2, 2, 2, 2});                  // ties everywhere
    check({-1, 0, 0, 0}, 2, {-3, 1}, {-3, -1, 0, 1});              // negatives
    {                                                              // m + n = 200, the limit
        vector<int> a(200, 0), b(100), want(200);
        for (int i = 0; i < 100; ++i) { a[i] = 2 * i; b[i] = 2 * i + 1; }
        for (int i = 0; i < 200; ++i) want[i] = i;
        check(a, 100, b, want);
    }
    puts("merge-sorted-array: ok");
}
#endif
