// non-overlapping-intervals | LC 435 | Medium | https://leetcode.com/problems/non-overlapping-intervals/
// Approaches: 1) greedy, sort by END O(n log n)  <- primary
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

#ifndef LEETCODE_SUBMIT
using VV = vector<vector<int>>;
static void check(VV intervals, int want) {
    { VV a = intervals; assert(Solution().eraseOverlapIntervals(a) == want); }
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
        VV a;
        for (int i = 0; i < 100000; ++i) a.push_back({i, i + 1});
        assert(Solution().eraseOverlapIntervals(a) == 0);
    }
    {                                                        // 10^5 all overlapping: keep exactly one
        VV a;
        for (int i = 0; i < 100000; ++i) a.push_back({0, i + 1});
        assert(Solution().eraseOverlapIntervals(a) == 99999);
    }
    puts("non-overlapping-intervals: ok");
}
#endif
