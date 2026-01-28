// maximum-building-height | LC 1840 | Hard | https://leetcode.com/problems/maximum-building-height/
// Approaches: 1) relax every building, two passes over all n  2) relax only the restricted
//             buildings, then close-form the peak inside each gap  <- primary
//
// n reaches 1e9 so you cannot touch every building, but restrictions.length is only 1e5. The
// height of an unrestricted building is fully determined by its restricted neighbours, so the
// whole problem lives on the restriction list plus the sentinel (1, 0).
//
// Two facts do the work:
//   1. A stated maxHeight is only an upper bound, and it is not necessarily reachable: the
//      |h[i] - h[i+1]| <= 1 rule propagates a low restriction outward in both directions. So relax
//      left to right (h[i] = min(h[i], h[i-1] + gap)) and then right to left. One pass is not
//      enough; a restriction only constrains its right neighbours in the forward pass.
//   2. Between two consecutive restricted buildings at (p, hp) and (q, hq) the tallest reachable
//      building is floor((hp + hq + (q - p)) / 2): walk up from both ends until the two ramps
//      meet. After relaxation |hp - hq| <= q - p, so the meeting point really is between them.
//   3. Past the last restriction nothing caps the climb, so add (n - lastId) to its height. This
//      is the term people forget, and it is the whole answer when restrictions is empty.
//
// Overflow: n and maxHeight both reach 1e9, so hp + hq + gap reaches 3e9. Do the arithmetic in
// long long. The answer itself is at most n - 1, which fits in int.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: relax the restriction list only. Time O(m log m), Space O(m). PRIMARY.
class Solution {
public:
    int maxBuilding(int n, vector<vector<int>>& restrictions) {
        vector<pair<long long, long long>> r;
        r.reserve(restrictions.size() + 1);
        r.push_back({1, 0});  // building 1 is pinned at height 0 and never appears in restrictions
        for (const auto& x : restrictions) r.push_back({x[0], x[1]});
        sort(r.begin(), r.end());

        int m = r.size();
        for (int i = 1; i < m; ++i)
            r[i].second = min(r[i].second, r[i - 1].second + (r[i].first - r[i - 1].first));
        for (int i = m - 2; i >= 0; --i)
            r[i].second = min(r[i].second, r[i + 1].second + (r[i + 1].first - r[i].first));

        long long best = r[m - 1].second + (n - r[m - 1].first);  // free climb after the last one
        for (int i = 0; i + 1 < m; ++i) {
            long long gap = r[i + 1].first - r[i].first;
            best = max(best, (r[i].second + r[i + 1].second + gap) / 2);
        }
        return (int)best;
    }
};

// ===== Approach 1: materialize all n buildings and relax both directions.
// Time O(n + m), Space O(n). Only viable for small n, but it is the definition of the answer and
// the cross-check in main().
class SolutionBrute {
public:
    int maxBuilding(int n, vector<vector<int>>& restrictions) {
        const long long INF = (long long)4e18;
        vector<long long> h(n + 1, INF);  // 1-indexed
        h[1] = 0;
        for (const auto& x : restrictions) h[x[0]] = min(h[x[0]], (long long)x[1]);
        for (int i = 2; i <= n; ++i) h[i] = min(h[i], h[i - 1] + 1);
        for (int i = n - 1; i >= 1; --i) h[i] = min(h[i], h[i + 1] + 1);
        return (int)*max_element(h.begin() + 1, h.end());
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto both = [](int n, vector<vector<int>> restrictions) {
        int x = Solution().maxBuilding(n, restrictions);
        int y = SolutionBrute().maxBuilding(n, restrictions);
        assert(x == y);
        return x;
    };

    // the three samples
    assert(both(5, {{2, 1}, {4, 1}}) == 2);
    assert(both(6, {}) == 5);
    assert(both(10, {{5, 3}, {2, 5}, {7, 4}, {10, 3}}) == 5);

    // smallest n, with and without a restriction
    assert(both(2, {}) == 1);
    assert(both(2, {{2, 0}}) == 0);
    assert(both(2, {{2, 5}}) == 1);  // maxHeight above what the slope allows is not reachable

    // a zero restriction in the middle pins its neighbourhood down in both directions
    assert(both(9, {{5, 0}}) == 4);

    // input is unsorted and a late restriction has to propagate backwards
    // input is unsorted; heights are [0,1,2,3,4,3,2,1,0,1], so the 8 on building 3 never binds
    assert(both(10, {{9, 0}, {3, 8}}) == 4);

    // the case that fails without the backward pass: building 5's own limit of 10 is irrelevant,
    // its neighbour's 0 caps it at 1. Forward-only leaves h[5] = 4 and reports 4 instead of 2.
    assert(both(6, {{5, 10}, {6, 0}}) == 2);

    // restriction on the last building, so the tail term contributes nothing
    assert(both(8, {{8, 2}}) == 4);

    // restrictions that never bind: the free ramp already stays under them
    assert(both(10, {{4, 100}, {7, 100}}) == 9);

    // randomized cross-check against the O(n) definition
    mt19937 rng(1840);
    for (int t = 0; t < 500; ++t) {
        int n = 2 + rng() % 60;
        int m = rng() % min(n - 1, 8);
        vector<int> ids;
        for (int i = 2; i <= n; ++i) ids.push_back(i);
        shuffle(ids.begin(), ids.end(), rng);
        ids.resize(m);
        vector<vector<int>> rs;
        for (int id : ids) rs.push_back({id, (int)(rng() % (n + 3))});
        both(n, rs);
    }

    // stated limits: n = 1e9 with no restrictions, and n = 1e9 with 1e5 of them.
    // Approach 1 would need a 1e9-entry vector, so only the primary runs here.
    {
        vector<vector<int>> none;
        assert(Solution().maxBuilding(1000000000, none) == 999999999);
    }
    {
        int n = 1000000000, m = 100000;
        vector<vector<int>> rs;
        rs.reserve(m);
        set<int> used;
        while ((int)rs.size() < m) {
            int id = 2 + (int)(rng() % (n - 1));
            if (used.insert(id).second) rs.push_back({id, (int)(rng() % 1000000000)});
        }
        int got = Solution().maxBuilding(n, rs);
        assert(got >= 0 && got <= n - 1);
    }

    // heights near 1e9 on both sides of a wide gap: (hp + hq + gap) overflows int32
    {
        vector<vector<int>> rs{{2, 1000000000}, {1000000000, 1000000000}};
        int got = Solution().maxBuilding(1000000000, rs);
        // building 1 is 0, so building 2 relaxes to 1 and the far one to 999999999; the peak
        // between them is (1 + 999999999 + 999999998) / 2, whose numerator does not fit in int32
        assert(got == 999999999);
    }

    puts("maximum-building-height: ok");
}
#endif
