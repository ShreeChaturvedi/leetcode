// merge-intervals | LC 56 | Medium | https://leetcode.com/problems/merge-intervals/
// Approaches: 1) sort by start, sweep and extend O(n log n)  <- primary  2) difference array over
// the coordinate range, since 0 <= start <= end <= 1e4 makes the range small enough to bucket.
// Touching counts as overlapping: [1,4] and [4,5] merge into [1,5]. The comparison is `<=`, not `<`.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort by start, then one pass. Time O(n log n), Space O(n) output. PRIMARY.
// After sorting, any interval that overlaps the one being built must start at or before its end,
// so a single "does this start touch the current end" test is enough. Extend with max(end, ...):
// the next interval can be fully contained ([1,10] then [2,3]), and taking its end would shrink
// the merged block. That max is the bug people ship.
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());          // lexicographic = by start, then end
        vector<vector<int>> out;
        for (auto& iv : intervals) {
            if (!out.empty() && iv[0] <= out.back()[1])    // <= : [1,4],[4,5] overlap
                out.back()[1] = max(out.back()[1], iv[1]);
            else
                out.push_back(iv);
        }
        return out;
    }
};

// ===== Approach 2: difference array over the value range. Time O(n + V), Space O(V).
// delta[start]++, delta[end+1]--; the prefix sum is how many intervals cover each point, and every
// maximal run of positive coverage is one merged interval. Beats the sort when n dwarfs the
// coordinate range, and it is the shape that answers "max concurrent meetings" (the running max
// of `cover`) without any extra work.
// The catch: on the raw integer grid, [1,2] and [3,4] leave no uncovered integer between them and
// would fuse, but they do not overlap. Doubling every coordinate opens a gap at every half-integer
// while keeping genuinely touching intervals like [1,4] and [4,5] adjacent. Halve on the way out.
class SolutionDiff {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        const int V = 2 * 10000 + 3;                       // doubled 0..10000, plus room for end+1
        vector<int> delta(V + 1, 0);
        for (auto& iv : intervals) { ++delta[2 * iv[0]]; --delta[2 * iv[1] + 1]; }
        vector<vector<int>> out;
        int cover = 0, start = -1;
        for (int x = 0; x < V; ++x) {
            cover += delta[x];
            if (cover > 0 && start < 0) start = x;         // a run opens at x
            if (cover == 0 && start >= 0) {                // ...and its last covered point is x-1
                out.push_back({start / 2, (x - 1) / 2});
                start = -1;
            }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> in, vector<vector<int>> want) {
    auto a = in, b = in;
    assert(Solution().merge(a) == want);                   // both emit sorted by start
    assert(SolutionDiff().merge(b) == want);
}
int main() {
    check({{1, 3}, {2, 6}, {8, 10}, {15, 18}}, {{1, 6}, {8, 10}, {15, 18}});   // sample 1
    check({{1, 4}, {4, 5}}, {{1, 5}});                     // sample 2, touching endpoints merge
    check({{4, 7}, {1, 4}}, {{1, 7}});                     // sample 3, input not sorted
    check({{1, 4}}, {{1, 4}});                             // single interval
    check({{1, 1}}, {{1, 1}});                             // degenerate point interval
    check({{1, 10}, {2, 3}, {4, 5}}, {{1, 10}});           // fully contained: max(end) matters, or
                                                           // the answer collapses to [1,3]
    check({{1, 2}, {3, 4}, {5, 6}}, {{1, 2}, {3, 4}, {5, 6}});   // a gap of 1 does NOT merge
    check({{1, 4}, {0, 4}}, {{0, 4}});                     // same end, earlier start
    check({{0, 0}, {0, 10000}}, {{0, 10000}});             // both coordinate bounds
    check({{2, 3}, {2, 2}, {3, 3}, {1, 3}, {5, 7}, {2, 2}}, {{1, 3}, {5, 7}});  // duplicates and points
    {                                                      // stress: 1e4 intervals, the stated max.
        vector<vector<int>> in;                            // Each [i, i] with i even -> no merges.
        for (int i = 0; i <= 9998; i += 2) in.push_back({i, i});
        auto got = Solution().merge(in);
        assert(got.size() == 5000u);
        auto got2 = SolutionDiff().merge(in);
        assert(got2 == got);
    }
    {                                                      // 300 random small cases, both approaches
        mt19937 rng(5);                                    // against a set-of-covered-halves oracle
        for (int t = 0; t < 300; ++t) {
            int n = 1 + rng() % 8;
            vector<vector<int>> in;
            for (int i = 0; i < n; ++i) {
                int s = rng() % 15, e = s + rng() % 5;
                in.push_back({s, e});
            }
            set<int> covered;                              // doubled grid again, as the oracle
            for (auto& iv : in)
                for (int x = 2 * iv[0]; x <= 2 * iv[1]; ++x) covered.insert(x);
            vector<vector<int>> want;
            for (auto it = covered.begin(); it != covered.end(); ) {
                int s = *it, last = *it;
                while (it != covered.end() && *it == last) { ++it; ++last; }
                want.push_back({s / 2, (last - 1) / 2});
            }
            auto a = in, b = in;
            assert(Solution().merge(a) == want);
            assert(SolutionDiff().merge(b) == want);
        }
    }
    {                                                      // stress: 1e4 nested intervals, all
        vector<vector<int>> in;                            // collapsing into one
        for (int i = 0; i < 5000; ++i) in.push_back({i, 10000 - i});
        auto got = Solution().merge(in);
        assert((got == vector<vector<int>>{{0, 10000}}));
        assert(SolutionDiff().merge(in) == got);
    }
    puts("merge-intervals: ok");
}
#endif
