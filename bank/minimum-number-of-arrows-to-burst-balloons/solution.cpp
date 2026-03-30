// minimum-number-of-arrows-to-burst-balloons | LC 452 | Medium | https://leetcode.com/problems/minimum-number-of-arrows-to-burst-balloons/
// Approaches: 1) sort by right endpoint, greedy sweep O(n log n) <- primary  2) sort by left endpoint,
// carry the running min of ends  3) WRONG: sort by left endpoint and shoot at the first balloon's end
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort by xend, shoot at the earliest end still unburst. Time O(n log n), Space
// O(log n) for the sort. PRIMARY.
//
// Restated, this is "minimum number of points that stab every interval". The exchange argument: take
// the balloon with the smallest xend. Some arrow must burst it, and every legal position for that
// arrow lies in [xstart, xend]. Moving that arrow right to exactly xend can only add balloons to what
// it hits (any balloon it hit at position p <= xend has xend_other >= xend by the sort, and
// xstart_other <= p <= xend, so it still contains xend). So there is an optimal solution with an
// arrow at the smallest xend. Fire it, delete everything it burst, recurse. That is exactly the loop.
//
// arrow is the x of the last arrow fired. `points[i][0] > arrow` is the whole decision: strict,
// because touching endpoints count (xstart <= x <= xend is inclusive), so [1,2] and [2,3] share the
// arrow at x = 2. Using >= here would over-count on sample 3.
//
// THE INTEGER TRAP. Constraints are -2^31 <= xstart < xend <= 2^31 - 1, i.e. the FULL int32 range is
// in play. The comparator must be a `<` on the values. The idiomatic-looking
//     sort(..., [](auto& a, auto& b){ return a[1] - b[1] < 0; })
// overflows for a pair like (INT_MAX, INT_MIN) and is UB, not merely a wrong order: std::sort with a
// comparator that violates strict weak ordering can walk off the array. Same for a Java-style
// `Integer.compare` written as subtraction. No arithmetic is done on coordinates anywhere below, only
// comparisons, so int is the right storage type and nothing needs to be widened.
class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        sort(points.begin(), points.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int arrows = 0;
        int arrow = 0;                                      // value is unused until arrows > 0
        for (const vector<int>& p : points) {
            if (arrows == 0 || p[0] > arrow) {              // this balloon starts after the last arrow
                ++arrows;
                arrow = p[1];                               // fire at its right end: furthest that still hits it
            }
        }
        return arrows;
    }
};

// ===== Approach 2: sort by xstart and carry the running minimum of the group's ends. Time O(n log n),
// Space O(log n). Kept because it is the version that generalises to "merge overlapping intervals"
// style sweeps, and because the difference from approach 3 below is the entire lesson.
// With balloons sorted by start, a group can share one arrow iff the next start is <= the MINIMUM end
// seen so far in the group, not the first end. Shrinking `reach` on every balloon is what keeps the
// intersection of the whole group non-empty.
class SolutionSortByStart {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        sort(points.begin(), points.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[0] != b[0] ? a[0] < b[0] : a[1] < b[1];
             });
        int arrows = 1;
        int reach = points[0][1];                           // min end over the current group
        for (size_t i = 1; i < points.size(); ++i) {
            if (points[i][0] > reach) {                     // no common point left, start a new group
                ++arrows;
                reach = points[i][1];
            } else {
                reach = min(reach, points[i][1]);           // dropping this line is approach 3
            }
        }
        return arrows;
    }
};

// ===== Approach 3: WRONG. Sort by xstart, then keep extending the group while the next start is <=
// the FIRST balloon's end. Kept because it passes all three official examples and fails in the shape
// interviewers actually test: one wide balloon covering two disjoint narrow ones.
// [[1,10],[2,3],[4,5]] -> this says 1 arrow, but [1,10] n [2,3] n [4,5] is empty, so 2 are needed.
class SolutionWrong {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        sort(points.begin(), points.end());
        int arrows = 1;
        int reach = points[0][1];
        for (size_t i = 1; i < points.size(); ++i)
            if (points[i][0] > reach) { ++arrows; reach = points[i][1]; }
        return arrows;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: minimum set cover over candidate arrow positions, exact, exponential in n. Every optimal
// arrow can be slid right to some balloon's xend without losing coverage, so the endpoints are a
// sufficient candidate set. Only used for n <= 12.
static int refMinArrows(const vector<vector<int>>& pts) {
    int n = pts.size();
    vector<long long> cand;
    for (const auto& p : pts) cand.push_back(p[1]);
    sort(cand.begin(), cand.end());
    cand.erase(unique(cand.begin(), cand.end()), cand.end());
    vector<int> mask;                                       // which balloons each candidate x bursts
    for (long long x : cand) {
        int m = 0;
        for (int i = 0; i < n; ++i)
            if ((long long)pts[i][0] <= x && x <= (long long)pts[i][1]) m |= 1 << i;
        mask.push_back(m);
    }
    int full = (1 << n) - 1;
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;
    for (int s = 0; s < full; ++s) {
        if (dp[s] == INT_MAX) continue;
        for (int m : mask) {
            int t = s | m;
            if (t != s && dp[t] > dp[s] + 1) dp[t] = dp[s] + 1;
        }
    }
    return dp[full];
}
static void check(vector<vector<int>> pts, int want) {
    vector<vector<int>> a = pts, b = pts;
    assert(Solution().findMinArrowShots(a) == want);
    assert(SolutionSortByStart().findMinArrowShots(b) == want);
    if (pts.size() <= 12) assert(refMinArrows(pts) == want);
}
int main() {
    check({{10, 16}, {2, 8}, {1, 6}, {7, 12}}, 2);          // sample 1
    check({{1, 2}, {3, 4}, {5, 6}, {7, 8}}, 4);             // sample 2: nothing overlaps
    check({{1, 2}, {2, 3}, {3, 4}, {4, 5}}, 2);             // sample 3: touching endpoints DO share an arrow
    check({{1, 2}}, 1);                                     // n == 1, the stated minimum
    check({{1, 2}, {1, 2}, {1, 2}}, 1);                     // identical balloons
    check({{1, 100}, {2, 3}, {50, 60}}, 2);                 // nested + disjoint inside the wide one

    // The separating case. All three official samples give the same answer for Solution and
    // SolutionWrong, so they do NOT expose the "compare against the first end instead of the running
    // min" bug. This input does.
    {
        vector<vector<int>> sep{{1, 10}, {2, 3}, {4, 5}};
        vector<vector<int>> a = sep, b = sep, c = sep;
        assert(Solution().findMinArrowShots(a) == 2);
        assert(SolutionSortByStart().findMinArrowShots(b) == 2);
        assert(SolutionWrong().findMinArrowShots(c) == 1);  // documents the bug, not an endorsement
        assert(refMinArrows(sep) == 2);
        for (const auto& s : {vector<vector<int>>{{10, 16}, {2, 8}, {1, 6}, {7, 12}},
                              vector<vector<int>>{{1, 2}, {3, 4}, {5, 6}, {7, 8}},
                              vector<vector<int>>{{1, 2}, {2, 3}, {3, 4}, {4, 5}}}) {
            vector<vector<int>> x = s, y = s;               // and here the two agree, which is the point
            assert(Solution().findMinArrowShots(x) == SolutionWrong().findMinArrowShots(y));
        }
    }

    // Full int32 span. xstart may be INT_MIN and xend may be INT_MAX; any subtraction-based comparator
    // is UB on these, and any accumulation into an int would wrap.
    check({{INT_MIN, INT_MAX}}, 1);
    check({{INT_MIN, INT_MIN + 1}, {INT_MAX - 1, INT_MAX}}, 2);
    check({{INT_MIN, INT_MAX}, {INT_MIN, INT_MIN + 1}, {INT_MAX - 1, INT_MAX}}, 2);
    check({{INT_MIN, 0}, {0, INT_MAX}}, 1);                 // meet at exactly 0
    check({{INT_MIN, -1}, {0, INT_MAX}}, 2);                // miss by one

    for (int t = 0; t < 3000; ++t) {                        // randomised cross-check against set cover
        mt19937 rng(31337 + t);
        int n = (int)(rng() % 8) + 1;
        int span = (t % 3 == 0) ? 6 : 20;                   // narrow span forces shared endpoints
        vector<vector<int>> pts;
        for (int i = 0; i < n; ++i) {
            int lo = (int)(rng() % span) - (int)(span / 2);
            int len = (int)(rng() % 5) + 1;                 // xstart < xend is guaranteed, so len >= 1
            pts.push_back({lo, lo + len});
        }
        int want = refMinArrows(pts);
        vector<vector<int>> a = pts, b = pts;
        assert(Solution().findMinArrowShots(a) == want);
        assert(SolutionSortByStart().findMinArrowShots(b) == want);
    }
    {                                                       // n at the stated limit, 10^5
        int n = 100000;
        vector<vector<int>> disjoint(n), same(n), chain(n);
        for (int i = 0; i < n; ++i) {
            disjoint[i] = {2 * i, 2 * i + 1};               // nothing overlaps: n arrows
            same[i] = {-1000000, 1000000};                  // all identical: 1 arrow
            chain[i] = {i, i + 1};                          // [i, i+1]: arrows at 1, 3, 5, ...
        }
        vector<vector<int>> a = disjoint, b = same, c = chain;
        assert(Solution().findMinArrowShots(a) == n);
        assert(Solution().findMinArrowShots(b) == 1);
        assert(Solution().findMinArrowShots(c) == (n + 1) / 2);
        vector<vector<int>> d = disjoint, e = same, f = chain;
        assert(SolutionSortByStart().findMinArrowShots(d) == n);
        assert(SolutionSortByStart().findMinArrowShots(e) == 1);
        assert(SolutionSortByStart().findMinArrowShots(f) == (n + 1) / 2);
    }
    puts("minimum-number-of-arrows-to-burst-balloons: ok");
}
#endif
