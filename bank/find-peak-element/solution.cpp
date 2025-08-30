// find-peak-element | LC 162 | Medium | https://leetcode.com/problems/find-peak-element/
// Approaches: 1) binary search on the slope O(log n)  <- primary  2) linear scan O(n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search on the slope. Time O(log n), Space O(1). PRIMARY.
// nums[-1] = nums[n] = -inf and no two adjacent entries are equal, so from any index the uphill
// direction is guaranteed to contain a peak: keep the half you are climbing into and the invariant
// "a peak exists inside [lo, hi]" survives. Comparing mid with mid+1 only is enough, and lo < hi
// keeps mid+1 in range.
class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] < nums[mid + 1]) lo = mid + 1;  // uphill to the right
            else hi = mid;                                // mid may itself be the peak
        }
        return lo;
    }
};

// ===== Approach 2: linear scan. Time O(n), Space O(1). The baseline the O(log n) version beats.
// The first index that starts a descent is a peak, and if none exists the array only climbs, so the
// last index is the peak. Same one-comparison test as approach 1, applied left to right.
class SolutionScan {
public:
    int findPeakElement(vector<int>& nums) {
        for (int i = 0; i + 1 < (int)nums.size(); ++i)
            if (nums[i] > nums[i + 1]) return i;
        return (int)nums.size() - 1;
    }
};

#ifndef LEETCODE_SUBMIT
// Several answers are valid, so assert the property, not a specific index.
static bool isPeak(const vector<int>& a, int i) {
    if (i < 0 || i >= (int)a.size()) return false;
    bool leftOk = (i == 0) || a[i - 1] < a[i];
    bool rightOk = (i + 1 == (int)a.size()) || a[i + 1] < a[i];
    return leftOk && rightOk;
}
static void check(vector<int> a) {
    assert(isPeak(a, Solution().findPeakElement(a)));
    assert(isPeak(a, SolutionScan().findPeakElement(a)));
}
int main() {
    check({1, 2, 3, 1});                                  // sample 1, answer 2
    check({1, 2, 1, 3, 5, 6, 4});                         // sample 2, two valid answers
    check({1});                                           // single element
    check({1, 2});                                        // peak at the right edge
    check({2, 1});                                        // peak at the left edge
    check({1, 2, 3, 4, 5});                               // strictly increasing, peak is last
    check({5, 4, 3, 2, 1});                               // strictly decreasing, peak is first
    check({INT_MIN, INT_MIN + 1, INT_MIN});               // values at the stated lower bound
    {                                                     // large: n at the 1000 limit, no equal neighbours
        mt19937 rng(7);
        for (int trial = 0; trial < 200; ++trial) {
            vector<int> a;
            a.push_back((int)(rng() % 1000));
            while ((int)a.size() < 1000) {
                int nxt = (int)(rng() % 1000);
                if (nxt != a.back()) a.push_back(nxt);
            }
            check(a);
        }
    }
    puts("find-peak-element: ok");
}
#endif
