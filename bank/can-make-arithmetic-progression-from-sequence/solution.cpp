// can-make-arithmetic-progression-from-sequence | LC 1502 | Easy | https://leetcode.com/problems/can-make-arithmetic-progression-from-sequence/
// Approaches: 1) sort, then check every adjacent gap O(n log n)  <- primary
//             2) min/max + a hash set, no sort, O(n)
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort and check gaps. Time O(n log n), Space O(1) extra. PRIMARY.
// "Can be rearranged" is the only wrinkle. An arithmetic progression read in either direction is
// still one, so a valid rearrangement exists if and only if the SORTED order is arithmetic: any
// other permutation of a set that forms an AP would have to jump around, breaking monotonicity that
// a nonzero common difference forces.
//
// n >= 2 is guaranteed, so arr[1] - arr[0] always exists and every 2-element array is trivially an
// AP. d == 0 needs no special case: it just means all elements are equal.
//
// Subtraction cannot overflow: |arr[i]| <= 1e6, so a gap fits in int with room to spare.
class Solution {
public:
    bool canMakeArithmeticProgression(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int d = arr[1] - arr[0];
        for (size_t i = 2; i < arr.size(); ++i)
            if (arr[i] - arr[i - 1] != d) return false;
        return true;
    }
};

// ===== Approach 2: min, max, and a set. Time O(n), Space O(n).
// Drops the sort. If the values form an AP then, with n terms, max - min = (n - 1) * d, so d is
// forced. From there the AP is fully determined and membership is all that is left to check.
//
// Three guards the sorted version gets for free:
//   - (max - min) % (n - 1) != 0: no integer d exists, so reject.
//   - max == min: d is 0 and every element is equal, which is a valid AP. Early return, because the
//     stride loop below would spin forever on d == 0.
//   - any duplicate with d != 0 is fatal, and a set silently swallows duplicates. Comparing
//     seen.size() to n catches it, which is why the set is built before the membership walk.
class SolutionNoSort {
public:
    bool canMakeArithmeticProgression(vector<int>& arr) {
        int n = arr.size();
        auto [mn, mx] = minmax_element(arr.begin(), arr.end());
        long long lo = *mn, hi = *mx;
        if (lo == hi) return true;                      // all equal, d = 0
        if ((hi - lo) % (n - 1) != 0) return false;     // d would not be an integer
        long long d = (hi - lo) / (n - 1);
        unordered_set<int> seen(arr.begin(), arr.end());
        if ((int)seen.size() != n) return false;        // a repeat with d != 0 cannot be an AP
        for (long long v = lo; v <= hi; v += d)
            if (!seen.count((int)v)) return false;
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static bool both(vector<int> a) {
    vector<int> b = a;
    bool x = Solution().canMakeArithmeticProgression(a);
    bool y = SolutionNoSort().canMakeArithmeticProgression(b);
    assert(x == y);
    return x;
}

int main() {
    assert(both({3, 5, 1}) == true);                    // sample 1
    assert(both({1, 2, 4}) == false);                   // sample 2
    assert(both({7, 3}) == true);                       // n == 2, the stated minimum, always true
    assert(both({5, 5, 5, 5}) == true);                 // d == 0, all equal
    assert(both({1, 1, 2}) == false);                   // a duplicate with a nonzero span
    assert(both({0, 0, 0, 1}) == false);                // span 1 over 3 gaps, d is not an integer
    assert(both({-1000000, 0, 1000000}) == true);       // full value range, d = 1e6
    assert(both({1000000, -1000000}) == true);          // extremes, n = 2
    assert(both({9, 6, 3, 0, -3}) == true);             // negative d once sorted, still an AP
    {   // the case that breaks "check gaps without sorting first": already-AP values in the wrong
        // order. Unsorted gaps are 2, -6, 4; sorted they are all 2.
        assert(both({3, 5, -1, 1}) == true);
    }
    {   // randomized cross-check of the two approaches against a permutation brute force
        auto brute = [](vector<int> a) {
            sort(a.begin(), a.end());
            do {
                bool ok = true;
                for (size_t i = 2; i < a.size() && ok; ++i)
                    if (a[i] - a[i - 1] != a[1] - a[0]) ok = false;
                if (ok) return true;
            } while (next_permutation(a.begin(), a.end()));
            return false;
        };
        mt19937 rng(1502);
        for (int t = 0; t < 800; ++t) {
            int n = 2 + rng() % 5;
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 9) - 4;
            assert(both(a) == brute(a));
        }
    }
    {   // stress at the stated limit: n = 1000, a shuffled genuine AP
        int n = 1000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = -1000 + 2 * i;
        shuffle(a.begin(), a.end(), mt19937(11));
        assert(both(a) == true);
        a[0] += 1;                                       // one perturbed term breaks it
        assert(both(a) == false);
    }
    puts("can-make-arithmetic-progression-from-sequence: ok");
}
#endif
