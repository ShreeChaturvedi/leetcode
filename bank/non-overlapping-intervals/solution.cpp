// non-overlapping-intervals | LC 435 | Medium | https://leetcode.com/problems/non-overlapping-intervals/
// Approaches: 1) greedy, sort by END O(n log n)  <- primary  2) greedy, sort by start, keep the
// shorter end  3) DP longest chain O(n^2), too slow for n = 10^5 but it is where the greedy comes from
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: greedy by earliest end time. Time O(n log n), Space O(1). PRIMARY.
// Removing the fewest == keeping the most, which is activity selection: among intervals that
// still fit, always keep the one that ends first, because it leaves the most room for the rest.
// Sorting by start instead needs a fixup step (see SolutionSortByStart); sorting by end does not.
class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int kept = 0, lastEnd = INT_MIN;
        for (const auto& iv : intervals)
            if (iv[0] >= lastEnd) { ++kept; lastEnd = iv[1]; }   // [1,2] and [2,3] do not overlap
        return (int)intervals.size() - kept;
    }
};

// ===== Approach 2: greedy by start, with a fixup. Time O(n log n), Space O(1).
// Sorted by start, an overlap means one of the two must go; drop the one that ends LATER, which is
// the same exchange argument as approach 1. Needed when the input arrives sorted by start already.
class SolutionSortByStart {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        sort(intervals.begin(), intervals.end());
        int removed = 0, prevEnd = intervals[0][1];
        for (size_t i = 1; i < intervals.size(); ++i) {
            if (intervals[i][0] < prevEnd) { ++removed; prevEnd = min(prevEnd, intervals[i][1]); }
            else prevEnd = intervals[i][1];
        }
        return removed;
    }
};

// ===== Approach 3: DP, longest non-overlapping chain. Time O(n^2), Space O(n). TLEs at n = 10^5.
// This is weighted-interval-scheduling / LIS on intervals: dp[i] = longest chain ending at i.
// Kept because it is the derivation: the answer is n - (longest chain), and once you see that the
// chain is always extendable by the earliest-ending candidate, the O(n^2) search collapses to greedy.
class SolutionDP {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        sort(intervals.begin(), intervals.end());
        int n = intervals.size(), best = 1;
        vector<int> dp(n, 1);
        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < i; ++j)
                if (intervals[j][1] <= intervals[i][0]) dp[i] = max(dp[i], dp[j] + 1);
            best = max(best, dp[i]);
        }
        return n - best;
    }
};

#ifndef LEETCODE_SUBMIT
using VV = vector<vector<int>>;
static void check(VV intervals, int want) {
    { VV a = intervals; assert(Solution().eraseOverlapIntervals(a) == want); }
    { VV a = intervals; assert(SolutionSortByStart().eraseOverlapIntervals(a) == want); }
    { VV a = intervals; assert(SolutionDP().eraseOverlapIntervals(a) == want); }
}
int main() {
    check({{1, 2}, {2, 3}, {3, 4}, {1, 3}}, 1);              // sample 1
    check({{1, 2}, {1, 2}, {1, 2}}, 2);                      // sample 2, identical copies
    check({{1, 2}, {2, 3}}, 0);                              // sample 3, touching is not overlapping
    check({{1, 100}}, 0);                                    // single interval
    check({{1, 100}, {11, 22}, {1, 11}, {2, 12}}, 2);        // one long interval hides two short ones
    check({{-52, 31}, {-73, -26}, {82, 97}, {-65, -11}, {-62, -49}, {95, 99},
           {58, 95}, {-31, 49}, {66, 98}, {-63, 2}, {30, 47}, {-40, -26}}, 7);
    {                                                        // 10^5 disjoint: nothing to remove
        VV a;                                                // O(n^2) DP is deliberately not run here
        for (int i = 0; i < 100000; ++i) a.push_back({i, i + 1});
        assert(Solution().eraseOverlapIntervals(a) == 0);
        assert(SolutionSortByStart().eraseOverlapIntervals(a) == 0);
    }
    {                                                        // 10^5 all overlapping: keep exactly one
        VV a;
        for (int i = 0; i < 100000; ++i) a.push_back({0, i + 1});
        assert(Solution().eraseOverlapIntervals(a) == 99999);
        assert(SolutionSortByStart().eraseOverlapIntervals(a) == 99999);
    }
    {                                                        // random cross-check, greedy vs DP
        mt19937 rng(7);
        for (int t = 0; t < 300; ++t) {
            VV a;
            int n = 1 + rng() % 12;
            for (int i = 0; i < n; ++i) {
                int lo = (int)(rng() % 20), len = 1 + (int)(rng() % 6);
                a.push_back({lo, lo + len});
            }
            VV b = a, c = a;
            assert(Solution().eraseOverlapIntervals(a) == SolutionDP().eraseOverlapIntervals(b));
            assert(Solution().eraseOverlapIntervals(a) == SolutionSortByStart().eraseOverlapIntervals(c));
        }
    }
    puts("non-overlapping-intervals: ok");
}
#endif
