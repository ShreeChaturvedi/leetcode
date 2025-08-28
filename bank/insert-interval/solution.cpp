// insert-interval | LC 57 | Medium | https://leetcode.com/problems/insert-interval/
// Approaches: 1) three-phase linear scan O(n)  <- primary  2) append + sort + merge O(n log n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one pass, three phases. Time O(n), Space O(n) output only. PRIMARY.
// intervals is given sorted by start and disjoint, so it splits cleanly into three runs:
// strictly before newInterval, overlapping it, strictly after. Only the middle run collapses.
class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> out;
        int n = intervals.size(), i = 0;
        while (i < n && intervals[i][1] < newInterval[0]) out.push_back(intervals[i++]);
        int lo = newInterval[0], hi = newInterval[1];
        while (i < n && intervals[i][0] <= hi) {     // touching (start == hi) still merges
            lo = min(lo, intervals[i][0]);
            hi = max(hi, intervals[i][1]);
            ++i;
        }
        out.push_back({lo, hi});
        while (i < n) out.push_back(intervals[i++]);
        return out;
    }
};

// ===== Approach 2: push it on the end and re-run merge-intervals. Time O(n log n), Space O(n).
// Shorter to remember and it reuses LC 56 verbatim, but it throws away the fact that the input was
// already sorted. Worth knowing because the same code handles an UNSORTED input, which phase 1 cannot.
class SolutionMerge {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> all = intervals;
        all.push_back(newInterval);
        sort(all.begin(), all.end());
        vector<vector<int>> out;
        for (const auto& iv : all)
            if (!out.empty() && iv[0] <= out.back()[1]) out.back()[1] = max(out.back()[1], iv[1]);
            else out.push_back(iv);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
using VV = vector<vector<int>>;
static void check(VV intervals, vector<int> ni, VV want) {
    { VV a = intervals; vector<int> b = ni; assert(Solution().insert(a, b) == want); }
    { VV a = intervals; vector<int> b = ni; assert(SolutionMerge().insert(a, b) == want); }
}
int main() {
    check({{1, 3}, {6, 9}}, {2, 5}, {{1, 5}, {6, 9}});                       // sample 1
    check({{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}}, {4, 8},
          {{1, 2}, {3, 10}, {12, 16}});                                      // sample 2, swallows three
    check({}, {5, 7}, {{5, 7}});                                             // empty input
    check({{1, 5}}, {2, 3}, {{1, 5}});                                       // new interval sits inside
    check({{1, 5}}, {5, 7}, {{1, 7}});                                       // touching endpoints merge
    check({{3, 5}, {7, 9}}, {0, 1}, {{0, 1}, {3, 5}, {7, 9}});               // before everything
    check({{3, 5}, {7, 9}}, {11, 12}, {{3, 5}, {7, 9}, {11, 12}});           // after everything
    check({{1, 2}, {5, 6}}, {3, 4}, {{1, 2}, {3, 4}, {5, 6}});               // fits in the gap
    {                                                                        // 10^4 intervals, new one spans all
        VV a;
        for (int i = 0; i < 10000; ++i) a.push_back({4 * i, 4 * i + 1});
        vector<int> ni{0, 100000};
        assert((Solution().insert(a, ni) == VV{{0, 100000}}));
        assert((SolutionMerge().insert(a, ni) == VV{{0, 100000}}));
    }
    puts("insert-interval: ok");
}
#endif
