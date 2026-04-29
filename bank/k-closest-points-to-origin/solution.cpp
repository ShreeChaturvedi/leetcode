// k-closest-points-to-origin | LC 973 | Medium | https://leetcode.com/problems/k-closest-points-to-origin/
// Approaches: 1) nth_element (quickselect) on squared distance, O(n) expected  <- primary
//             2) quickselect written out, random pivot + three-way partition, to show the mechanics
//             3) max-heap capped at k, O(n log k), the version to reach for when k is tiny or the
//                points arrive as a stream
//
// Two decisions carry this problem.
//
// NO SQUARE ROOT. sqrt is monotone on non-negative reals, so ordering by x^2 + y^2 is the same
// ordering as by sqrt(x^2 + y^2). With |x|, |y| <= 10^4 the squared distance is at most
// 2 * 10^8 < 2^31, so it fits in a plain int with room to spare and every comparison is exact.
// Taking the root would swap exact integer comparisons for doubles and pay a transcendental per point
// for nothing.
//
// SELECTION, NOT SORTING. The answer may be returned in any order, so the k closest points do not
// need to be ordered among themselves. That is a selection problem, not a sort: quickselect is O(n)
// expected against O(n log n) for a sort and O(n log k) for a bounded heap. std::nth_element is
// exactly this primitive, and libstdc++ implements it as introselect (quickselect that falls back to
// heapselect after too many bad pivots), so the O(n^2) adversarial case is handled for you. After the
// call, everything in [begin, begin + k) compares <= everything after it, which is the whole answer;
// resize and return.
//
// "The answer is guaranteed to be unique (except for the order that it is in)", so there is no tie at
// the boundary distance and the arbitrary way quickselect breaks ties cannot produce a wrong set. If
// ties were possible, any of the tied points would be equally acceptable anyway.
//
// n <= 10^4, k <= n, k >= 1, so no empty input and no k > n guard.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: nth_element on squared distance. Time O(n) expected, Space O(1). PRIMARY.
class Solution {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        auto d2 = [](const vector<int>& p) { return p[0] * p[0] + p[1] * p[1]; };   // <= 2e8, fits int
        nth_element(points.begin(), points.begin() + k, points.end(),
                    [&](const vector<int>& a, const vector<int>& b) { return d2(a) < d2(b); });
        points.resize(k);
        return points;
    }
};

// ===== Approach 2: quickselect by hand. Time O(n) expected, Space O(1).
// Three-way (Dutch flag) partition on a random pivot distance, so a stack of identical distances is
// consumed in one pass instead of degenerating. lt = first index equal to the pivot, gt = one past the
// last. If k <= lt recurse left, if k >= gt recurse right, otherwise the boundary falls inside the
// equal block and the first k elements are already the answer.
class SolutionQuickselect {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        mt19937 rng(12345);
        int lo = 0, hi = points.size();               // half-open [lo, hi)
        auto d2 = [](const vector<int>& p) { return p[0] * p[0] + p[1] * p[1]; };
        while (lo < hi) {
            int pivot = d2(points[lo + rng() % (hi - lo)]);
            int lt = lo, i = lo, gt = hi;
            while (i < gt) {
                int d = d2(points[i]);
                if (d < pivot)      swap(points[lt++], points[i++]);
                else if (d > pivot) swap(points[i], points[--gt]);
                else                ++i;
            }
            if (k <= lt) hi = lt;
            else if (k >= gt) lo = gt;
            else break;                                // boundary is inside the equal block: done
        }
        points.resize(k);
        return points;
    }
};

// ===== Approach 3: max-heap capped at k. Time O(n log k), Space O(k).
// The heap holds the best k seen so far keyed by squared distance, with the WORST of them on top so
// it is the one evicted. Worth having when k << n, when the points stream in, or in a language whose
// standard library has no nth_element.
class SolutionHeap {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        priority_queue<pair<int, int>> pq;             // (squared distance, index), max on top
        for (int i = 0; i < (int)points.size(); ++i) {
            int d = points[i][0] * points[i][0] + points[i][1] * points[i][1];
            pq.emplace(d, i);
            if ((int)pq.size() > k) pq.pop();          // drop the farthest
        }
        vector<vector<int>> out;
        out.reserve(k);
        while (!pq.empty()) { out.push_back(points[pq.top().second]); pq.pop(); }
        return out;
    }
};

// ===== WRONG: same heap, min on top, so every eviction throws away the CLOSEST point and what
// survives is the k farthest. Sample 1 separates it.
class SolutionMinHeapWRONG {
public:
    vector<vector<int>> kClosest(vector<vector<int>>& points, int k) {
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        for (int i = 0; i < (int)points.size(); ++i) {
            int d = points[i][0] * points[i][0] + points[i][1] * points[i][1];
            pq.emplace(d, i);
            if ((int)pq.size() > k) pq.pop();
        }
        vector<vector<int>> out;
        while (!pq.empty()) { out.push_back(points[pq.top().second]); pq.pop(); }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<int>> norm(vector<vector<int>> v) {   // answer is order-insensitive
    sort(v.begin(), v.end());
    return v;
}
static void check(vector<vector<int>> points, int k, vector<vector<int>> want) {
    { auto p = points; assert(norm(Solution().kClosest(p, k)) == norm(want)); }
    { auto p = points; assert(norm(SolutionQuickselect().kClosest(p, k)) == norm(want)); }
    { auto p = points; assert(norm(SolutionHeap().kClosest(p, k)) == norm(want)); }
}
int main() {
    check({{1, 3}, {-2, 2}}, 1, {{-2, 2}});                          // sample 1
    check({{3, 3}, {5, -1}, {-2, 4}}, 2, {{3, 3}, {-2, 4}});         // sample 2

    // Evicting the closest instead of the farthest, separated by sample 1.
    {
        vector<vector<int>> p{{1, 3}, {-2, 2}};
        assert((norm(SolutionMinHeapWRONG().kClosest(p, 1)) == norm({{1, 3}})));
    }

    check({{0, 0}}, 1, {{0, 0}});                                    // n = k = 1, the origin itself
    check({{1, 1}, {2, 2}, {3, 3}}, 3, {{1, 1}, {2, 2}, {3, 3}});    // k == n, everything survives
    check({{10000, 10000}, {0, 1}}, 1, {{0, 1}});                    // max squared distance, 2 * 10^8
    check({{-10000, -10000}, {10000, 10000}, {1, 0}}, 1, {{1, 0}});  // sign handling, squares only
    check({{0, 5}, {5, 0}, {0, 1}}, 1, {{0, 1}});                    // a genuine tie at distance 25
                                                                     // that is not in the answer set

    {   // 10^4 points, the stated limit, cross-checked against a full sort by the multiset of
        // squared distances so exact ties at the cut do not make the comparison ambiguous
        mt19937 rng(973);
        int n = 10000;
        vector<vector<int>> pts(n, vector<int>(2));
        for (auto& p : pts) {
            p[0] = (int)(rng() % 20001) - 10000;
            p[1] = (int)(rng() % 20001) - 10000;
        }
        auto dists = [](const vector<vector<int>>& v) {
            vector<long long> d;
            for (auto& p : v) d.push_back(1LL * p[0] * p[0] + 1LL * p[1] * p[1]);
            sort(d.begin(), d.end());
            return d;
        };
        auto sorted = pts;
        sort(sorted.begin(), sorted.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] * a[0] + a[1] * a[1] < b[0] * b[0] + b[1] * b[1];
        });
        for (int k : {1, 2, 37, 5000, n - 1, n}) {
            vector<vector<int>> want(sorted.begin(), sorted.begin() + k);
            auto a = pts, b = pts, c = pts;
            assert(dists(Solution().kClosest(a, k)) == dists(want));
            assert(dists(SolutionQuickselect().kClosest(b, k)) == dists(want));
            assert(dists(SolutionHeap().kClosest(c, k)) == dists(want));
        }
    }
    {   // adversarial for a naive quickselect: every distance identical. The three-way partition
        // finishes this in one pass; a two-way one would recurse n deep.
        int n = 10000;
        vector<vector<int>> pts(n, vector<int>{3, 4});
        auto a = pts, b = pts;
        assert((int)Solution().kClosest(a, 100).size() == 100);
        assert((int)SolutionQuickselect().kClosest(b, 100).size() == 100);
    }
    {   // randomized small cases against a brute-force sort, distances compared as multisets
        mt19937 rng(9730);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 8;
            int k = 1 + rng() % n;
            vector<vector<int>> pts(n, vector<int>(2));
            for (auto& p : pts) { p[0] = (int)(rng() % 7) - 3; p[1] = (int)(rng() % 7) - 3; }
            auto key = [](const vector<int>& p) { return p[0] * p[0] + p[1] * p[1]; };
            auto sorted = pts;
            sort(sorted.begin(), sorted.end(),
                 [&](const vector<int>& a, const vector<int>& b) { return key(a) < key(b); });
            vector<int> want;
            for (int i = 0; i < k; ++i) want.push_back(key(sorted[i]));
            sort(want.begin(), want.end());
            for (int which = 0; which < 3; ++which) {
                auto p = pts;
                auto got = which == 0 ? Solution().kClosest(p, k)
                         : which == 1 ? SolutionQuickselect().kClosest(p, k)
                                      : SolutionHeap().kClosest(p, k);
                vector<int> gd;
                for (auto& q : got) gd.push_back(key(q));
                sort(gd.begin(), gd.end());
                assert(gd == want);
            }
        }
    }
    puts("k-closest-points-to-origin: ok");
}
#endif
