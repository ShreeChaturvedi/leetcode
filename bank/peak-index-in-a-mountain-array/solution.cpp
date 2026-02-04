// peak-index-in-a-mountain-array | LC 852 | Medium | https://leetcode.com/problems/peak-index-in-a-mountain-array/
// Approaches: 1) binary search on the slope, O(log n)  <- primary  2) linear scan, O(n), rejected by the statement
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search on the sign of the slope. Time O(log n), Space O(1). PRIMARY.
//
// You cannot binary search on the values (they are not monotonic), you binary search on the
// predicate "arr[mid] < arr[mid+1]", which IS monotonic: true on the whole ascent, false from the
// peak onward. The first false is the peak.
//
// Two guarantees from the statement do real work here:
//   - "arr is guaranteed to be a mountain array", so a peak exists and the search never has to
//     report failure. Combined with n >= 3 and the mountain definition (arr[0] < ... < arr[i] >
//     ... > arr[n-1], strictly, with i strictly interior), the peak is never at index 0 or n-1.
//     So the search range can start at lo = 1, hi = n - 2 instead of 0, n - 1. That is not just a
//     micro-optimization: it is what makes `mid + 1` and `mid - 1` always in bounds, so the
//     "return mid if it beats both neighbours" form of this loop is safe here and is NOT safe on
//     find-peak-element, where the peak can sit at an end.
//   - Strictly increasing then strictly decreasing means no plateaus, so `arr[mid] < arr[mid+1]`
//     is never a tie and the two branches cover everything. A plateau would break the invariant
//     and force a linear fallback (that is the mountain variant of the equal-elements problem).
//
// n <= 10^5, so lo + hi cannot come near INT_MAX and the classic `(lo + hi) / 2` overflow is not
// live here. `lo + (hi - lo) / 2` is written anyway because it costs nothing and the habit is
// what saves you at 10^9.
class Solution {
public:
    int peakIndexInMountainArray(vector<int>& arr) {
        int lo = 1, hi = (int)arr.size() - 2;   // the peak is strictly interior, guaranteed
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (arr[mid] < arr[mid + 1]) lo = mid + 1;   // still climbing, peak is to the right
            else hi = mid;                               // mid may itself be the peak
        }
        return lo;
    }
};

// ===== Approach 2: walk up the ascent until it stops. Time O(n), Space O(1). Kept only for the
// derivation and as the test oracle: the statement explicitly demands O(log n), so this is the
// answer that gets rejected. It is also the clearest statement of what the peak is, which is why
// the binary search above is checked against it on every random case.
class SolutionLinear {
public:
    int peakIndexInMountainArray(vector<int>& arr) {
        int i = 0;
        while (arr[i] < arr[i + 1]) ++i;
        return i;
    }
};

#ifndef LEETCODE_SUBMIT
// Instrumented copy of the primary, used only to prove the step count is logarithmic.
static int peakSteps(const vector<int>& arr) {
    int lo = 1, hi = (int)arr.size() - 2, steps = 0;
    while (lo < hi) {
        ++steps;
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] < arr[mid + 1]) lo = mid + 1;
        else hi = mid;
    }
    return steps;
}

// A mountain of length n peaking at index p, values inside 0 <= arr[i] <= 10^6.
static vector<int> mountain(int n, int p) {
    assert(n >= 3 && p >= 1 && p <= n - 2);
    vector<int> a(n);
    for (int i = 0; i <= p; ++i) a[i] = i;
    for (int i = p + 1; i < n; ++i) a[i] = a[i - 1] - 1;
    // left side rises 0..p, right side falls; make sure the right side stays >= 0 by lifting
    int lift = 0;
    for (int i = p + 1; i < n; ++i) lift = max(lift, -a[i]);
    if (lift) for (int& x : a) x += lift;
    return a;
}

int main() {
    {   // the three examples from the statement
        vector<int> a{0, 1, 0};
        assert(Solution().peakIndexInMountainArray(a) == 1);
        vector<int> b{0, 2, 1, 0};
        assert(Solution().peakIndexInMountainArray(b) == 1);
        vector<int> c{0, 10, 5, 2};
        assert(Solution().peakIndexInMountainArray(c) == 1);
    }
    {   // n = 3, the minimum length: the only legal peak index is 1, both ends excluded
        vector<int> a{0, 1000000, 0};
        assert(Solution().peakIndexInMountainArray(a) == 1);
    }
    {   // peak at the leftmost legal index (1) and at the rightmost legal index (n - 2), the two
        // positions where a search over [0, n-1] with a `mid +/- 1` probe walks off the array
        vector<int> left{0, 9, 8, 7, 6, 5, 4};
        assert(Solution().peakIndexInMountainArray(left) == 1);
        vector<int> right{0, 1, 2, 3, 4, 5, 0};
        assert(Solution().peakIndexInMountainArray(right) == (int)right.size() - 2);
    }
    {   // the stated value bounds: 0 at both feet, 10^6 at the peak
        vector<int> a{0, 500000, 1000000, 999999, 1};
        assert(Solution().peakIndexInMountainArray(a) == 2);
    }
    {   // exhaustive over every legal (n, p) for small n, cross-checked against the linear oracle
        for (int n = 3; n <= 60; ++n) {
            for (int p = 1; p <= n - 2; ++p) {
                vector<int> a = mountain(n, p);
                assert(SolutionLinear().peakIndexInMountainArray(a) == p);
                assert(Solution().peakIndexInMountainArray(a) == p);
            }
        }
    }
    {   // n at the stated limit, 10^5, peak swept across the array. Every case is checked against
        // the linear oracle, and the step count is asserted to stay under 2*log2(n) ~ 34, which is
        // the part a linear or "scan then binary search" answer would fail.
        const int n = 100000;
        for (int p : {1, 2, 17, n / 4, n / 2, n - 3, n - 2}) {
            vector<int> a = mountain(n, p);
            assert(SolutionLinear().peakIndexInMountainArray(a) == p);
            assert(Solution().peakIndexInMountainArray(a) == p);
            assert(peakSteps(a) <= 34);
        }
    }
    {   // randomized mountains with irregular (still strict) slopes, so the answer does not depend
        // on the arithmetic-progression shape the generator above happens to produce
        mt19937 rng(852);
        for (int t = 0; t < 2000; ++t) {
            int n = 3 + (int)(rng() % 200);
            int p = 1 + (int)(rng() % (n - 2));
            vector<int> a(n);
            a[p] = 1000000;
            for (int i = p - 1; i >= 0; --i) a[i] = a[i + 1] - 1 - (int)(rng() % 50);
            for (int i = p + 1; i < n; ++i) a[i] = a[i - 1] - 1 - (int)(rng() % 50);
            int lift = 0;
            for (int x : a) lift = max(lift, -x);
            if (lift) for (int& x : a) x += lift;
            for (int i = 0; i < p; ++i) assert(a[i] < a[i + 1]);       // strictly increasing
            for (int i = p; i + 1 < n; ++i) assert(a[i] > a[i + 1]);   // strictly decreasing
            assert(Solution().peakIndexInMountainArray(a) == p);
        }
    }

    puts("peak-index-in-a-mountain-array: ok");
}
#endif
