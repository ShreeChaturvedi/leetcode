// remove-covered-intervals | LC 1288 | Medium | https://leetcode.com/problems/remove-covered-intervals/
// Approaches: 1) compare every pair O(n^2)  2) sort, then one sweep O(n log n)  <- primary
// [a,b) is covered by [c,d) iff c <= a and b <= d. Constraints: n <= 1000, 0 <= l < r <= 10^5,
// all intervals distinct (so no two are identical, but two can share a start or an end).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sort by start ascending, end DESCENDING, then sweep. Time O(n log n), Space O(1).
// PRIMARY. After that sort every later interval has a start >= the current one, so "covered" reduces
// to "its end is <= the largest end seen so far". The tie-break is the whole trick: with equal
// starts the longer interval must come first, otherwise [1,4] is scanned before [1,10] and gets
// counted as surviving even though [1,10] covers it.
class Solution {
public:
    int removeCoveredIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
        });
        int kept = 0, maxEnd = INT_MIN;
        for (const auto& iv : intervals)
            if (iv[1] > maxEnd) { ++kept; maxEnd = iv[1]; }
        return kept;
    }
};

// ===== Approach 1: brute force. Time O(n^2), Space O(1). The definition, written out.
// Drop interval i when some other j covers it. The self-comparison guard matters: without it every
// interval covers itself and the answer is 0.
class SolutionBrute {
public:
    int removeCoveredIntervals(vector<vector<int>>& intervals) {
        int n = (int)intervals.size(), kept = 0;
        for (int i = 0; i < n; ++i) {
            bool covered = false;
            for (int j = 0; j < n && !covered; ++j)
                if (j != i && intervals[j][0] <= intervals[i][0] && intervals[i][1] <= intervals[j][1])
                    covered = true;
            if (!covered) ++kept;
        }
        return kept;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> intervals, int want) {
    auto a = intervals, b = intervals;
    assert(Solution().removeCoveredIntervals(a) == want);
    assert(SolutionBrute().removeCoveredIntervals(b) == want);
}
int main() {
    check({{1, 4}, {3, 6}, {2, 8}}, 2);               // sample 1: [3,6] sits inside [2,8]
    check({{1, 4}, {2, 3}}, 1);                       // sample 2
    check({{1, 2}}, 1);                               // single interval survives itself
    puts("remove-covered-intervals: ok");
}
#endif
