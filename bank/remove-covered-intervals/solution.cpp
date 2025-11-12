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
    check({{1, 10}, {1, 4}, {1, 7}}, 1);              // equal starts: only the longest survives
    check({{1, 4}, {2, 4}, {3, 4}}, 1);               // equal ends: only the earliest start survives
    check({{1, 2}, {3, 4}, {5, 6}}, 3);               // disjoint, nothing is covered
    check({{1, 4}, {2, 8}, {3, 6}, {0, 9}}, 1);       // one interval swallows everything
    check({{0, 100000}, {1, 99999}}, 1);              // the stated value bounds
    check({{1, 4}, {4, 5}}, 2);                       // touching endpoints, neither covers the other
    {                                                 // random cross-check against the brute force
        mt19937 rng(3);
        for (int t = 0; t < 400; ++t) {
            set<pair<int, int>> uniq;                 // "all the given intervals are unique"
            int n = 1 + rng() % 9;
            while ((int)uniq.size() < n) {
                int l = rng() % 12, r = l + 1 + rng() % 12;
                uniq.insert({l, r});
            }
            vector<vector<int>> iv;
            for (auto& p : uniq) iv.push_back({p.first, p.second});
            shuffle(iv.begin(), iv.end(), rng);       // input order must not matter
            auto a = iv, b = iv;
            assert(Solution().removeCoveredIntervals(a) == SolutionBrute().removeCoveredIntervals(b));
        }
    }
    {                                                 // n at the stated limit, a nested chain
        vector<vector<int>> iv;
        for (int i = 0; i < 1000; ++i) iv.push_back({i, 100000 - i});
        assert(Solution().removeCoveredIntervals(iv) == 1);
    }
    puts("remove-covered-intervals: ok");
}
#endif
