// minimum-absolute-difference | LC 1200 | Easy | https://leetcode.com/problems/minimum-absolute-difference/
// Approaches: 1) sort + adjacent scan O(n log n)  <- primary   2) bucket over the value range O(n + R)
// C++ only: the Python is the same sort and the same two loops.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort, then two passes over adjacent pairs. Time O(n log n), Space O(1) extra. PRIMARY.
// The whole problem is the hint: in a SORTED array the minimum difference is always between two
// neighbours. Proof in one line: if a < c are not adjacent then some b sits between them, and
// b - a < c - a, so a non-adjacent pair is never the unique minimum. That collapses O(n^2) pairs to
// n - 1 candidates.
//
// Pass 1 finds the minimum, pass 2 collects every neighbour pair achieving it. Two passes and not one
// because the minimum can appear late (see SolutionNoClear below).
//
// Output order is free: the statement wants pairs in ascending order and sorted-array order already
// gives exactly that, since consecutive pairs are emitted left to right and each pair is [smaller,
// larger] by construction. No sort of the result is needed.
//
// arr is stated distinct, so the answer is never empty (n >= 2) and the minimum difference is >= 1.
// arr[i] - arr[i-1] on the sorted array is in [1, 2 * 10^6]: no int overflow, and no need for abs().
class Solution {
public:
    vector<vector<int>> minimumAbsDifference(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int best = INT_MAX;
        for (size_t i = 1; i < arr.size(); ++i) best = min(best, arr[i] - arr[i - 1]);
        vector<vector<int>> out;
        for (size_t i = 1; i < arr.size(); ++i)
            if (arr[i] - arr[i - 1] == best) out.push_back({arr[i - 1], arr[i]});
        return out;
    }
};

// ===== Approach 2: mark values in a bitset over the value range, walk it. Time O(n + R), Space O(R),
// R = 2 * 10^6 + 1. Kept because the value range is stated and small, which is the standard cue to
// replace a comparison sort with a counting one.
//
// Honest tradeoff: R is 20x n at the stated limits, so this is usually SLOWER than approach 1 despite
// the better asymptotics. It wins only when n approaches R. It is here to show the reasoning, not
// because it is the answer to submit.
//
// vector<bool> and not vector<char>: 2 * 10^6 bits is 250 KB, a char array would be 2 MB.
class SolutionBucket {
public:
    vector<vector<int>> minimumAbsDifference(vector<int>& arr) {
        const int OFF = 1000000;                     // shift [-10^6, 10^6] into [0, 2 * 10^6]
        vector<bool> seen(2 * OFF + 1, false);
        int lo = INT_MAX, hi = INT_MIN;
        for (int v : arr) { seen[v + OFF] = true; lo = min(lo, v); hi = max(hi, v); }

        int best = INT_MAX;
        bool have = false;
        int prev = 0;
        for (int v = lo; v <= hi; ++v) {
            if (!seen[v + OFF]) continue;
            if (have) best = min(best, v - prev);
            prev = v; have = true;
        }
        vector<vector<int>> out;
        have = false;
        for (int v = lo; v <= hi; ++v) {
            if (!seen[v + OFF]) continue;
            if (have && v - prev == best) out.push_back({prev, v});
            prev = v; have = true;
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// ===== WRONG on purpose: one pass that pushes on `<=` but never clears what it already collected.
// This is the natural "why walk the array twice?" refactor, and it survives every official sample
// because in all three of them the minimum difference happens to sit at the FIRST adjacent pair:
//   [1,2,3,4]                    diffs 1,1,1            min at index 1
//   [1,3,6,10,15]                diffs 2,3,4,5          min at index 1
//   [-14,-10,-4,3,8,19,23,27]    diffs 4,6,7,5,11,4,4   min at index 1
// Nothing already collected ever has to be thrown away, so the missing clear is invisible.
// [1,5,6] separates it: diffs are 4 then 1, so [1,5] is collected before [5,6] proves it worthless.
class SolutionNoClear {
public:
    vector<vector<int>> minimumAbsDifference(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int best = INT_MAX;
        vector<vector<int>> out;
        for (size_t i = 1; i < arr.size(); ++i) {
            int d = arr[i] - arr[i - 1];
            if (d <= best) { best = d; out.push_back({arr[i - 1], arr[i]}); }   // no out.clear()
        }
        return out;
    }
};

using VV = vector<vector<int>>;

static void check(vector<int> arr, const VV& want) {
    vector<int> a = arr, b = arr;
    assert(Solution().minimumAbsDifference(a) == want);
    assert(SolutionBucket().minimumAbsDifference(b) == want);
}

int main() {
    check({4, 2, 1, 3}, VV{{1, 2}, {2, 3}, {3, 4}});                      // sample 1
    check({1, 3, 6, 10, 15}, VV{{1, 3}});                                 // sample 2
    check({3, 8, -10, 23, 19, -4, -14, 27},                               // sample 3, negatives
          VV{{-14, -10}, {19, 23}, {23, 27}});
    check({7, 2}, VV{{2, 7}});                                            // n = 2, the stated minimum
    check({1, 5, 6}, VV{{5, 6}});                                         // minimum appears LAST
    check({-1000000, 1000000}, VV{{-1000000, 1000000}});                  // both value bounds, diff 2e6
    check({5, 4, 3, 2, 1}, VV{{1, 2}, {2, 3}, {3, 4}, {4, 5}});           // reverse sorted, every pair ties

    {   // the separating case, stated as an assertion so the bug cannot quietly come back
        vector<int> a{1, 5, 6};
        assert((SolutionNoClear().minimumAbsDifference(a) == VV{{1, 5}, {5, 6}}));   // WRONG
        vector<int> b{4, 2, 1, 3};
        assert((SolutionNoClear().minimumAbsDifference(b) == VV{{1, 2}, {2, 3}, {3, 4}}));  // sample passes
    }

    {   // n at the stated limit, 10^5 distinct values, minimum difference 1 at the very end.
        // O(n^2) over pairs would be 5 * 10^9 comparisons and never finish.
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = -1000000 + 10 * i;   // spacing 10 ...
        a[n - 1] = a[n - 2] + 1;                                // ... except the last gap, which is 1
        VV want{{a[n - 2], a[n - 1]}};
        assert(Solution().minimumAbsDifference(a) == want);
        vector<int> b = a;
        assert(SolutionBucket().minimumAbsDifference(b) == want);
    }
    puts("minimum-absolute-difference: ok");
}
#endif
