// interval-list-intersections | LC 986 | Medium | https://leetcode.com/problems/interval-list-intersections/
// Approaches: 1) two pointers, one sweep O(n + m)  <- primary  2) every pair O(n * m)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers over both sorted lists. Time O(n + m), Space O(1) extra. PRIMARY.
// Two closed intervals overlap on [max(starts), min(ends)], and that range is empty exactly when
// lo > hi, so one comparison decides both "do they touch" and "what is the overlap". Single points
// count: [5,5] is a valid intersection, so the test is lo <= hi, not lo < hi.
// Which pointer to advance: the interval that ends first can never intersect anything later in the
// other list, since both lists are sorted and disjoint. Advancing the larger end instead would skip
// intersections, because one long interval can cover several short ones.
class Solution {
public:
    vector<vector<int>> intervalIntersection(vector<vector<int>>& firstList,
                                             vector<vector<int>>& secondList) {
        vector<vector<int>> res;
        size_t i = 0, j = 0;
        while (i < firstList.size() && j < secondList.size()) {
            int lo = max(firstList[i][0], secondList[j][0]);
            int hi = min(firstList[i][1], secondList[j][1]);
            if (lo <= hi) res.push_back({lo, hi});
            if (firstList[i][1] < secondList[j][1]) ++i;     // this one is exhausted
            else ++j;
        }
        return res;
    }
};

// ===== Approach 2: test every pair. Time O(n * m), Space O(1) extra.
// Correct and the reason the pointer rule is believable, but it re-scans the whole second list for
// each first interval. With both lists at 1000 that is 10^6 pairs, fine here, hopeless if the
// bounds grew. Its output is already sorted because the outer loop walks firstList in order.
class SolutionBrute {
public:
    vector<vector<int>> intervalIntersection(vector<vector<int>>& firstList,
                                             vector<vector<int>>& secondList) {
        vector<vector<int>> res;
        for (auto& a : firstList)
            for (auto& b : secondList) {
                int lo = max(a[0], b[0]), hi = min(a[1], b[1]);
                if (lo <= hi) res.push_back({lo, hi});
            }
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1, including the single-point intersections [5,5], [24,24], [25,25]
        vector<vector<int>> a{{0,2},{5,10},{13,23},{24,25}}, b{{1,5},{8,12},{15,24},{25,26}};
        vector<vector<int>> want{{1,2},{5,5},{8,10},{15,23},{24,24},{25,25}};
        assert(Solution().intervalIntersection(a, b) == want);
    }
    {   // sample 2, one list empty
        vector<vector<int>> a{{1,3},{5,9}}, b{};
        assert(Solution().intervalIntersection(a, b).empty());
        assert(Solution().intervalIntersection(b, a).empty());
    }
    {   // one long interval swallowing several short ones: the pointer must stay on the long one
        vector<vector<int>> a{{0,100}}, b{{1,2},{5,6},{20,30},{99,101}};
        vector<vector<int>> want{{1,2},{5,6},{20,30},{99,100}};
        assert(Solution().intervalIntersection(a, b) == want);
        assert(Solution().intervalIntersection(b, a) == want);   // symmetric
    }
    {   // no overlap at all, and touching-at-a-point which does count
        vector<vector<int>> a{{0,1},{4,5}}, b{{2,3},{6,7}};
        assert(Solution().intervalIntersection(a, b).empty());
        vector<vector<int>> c{{0,2}}, d{{2,4}};
        vector<vector<int>> want{{2,2}};
        assert(Solution().intervalIntersection(c, d) == want);
    }
    {   // coordinates at the stated limit
        vector<vector<int>> a{{0,1000000000}}, b{{999999999,1000000000}};
        vector<vector<int>> want{{999999999,1000000000}};
        assert(Solution().intervalIntersection(a, b) == want);
    }
    {   // cross-check the sweep against every-pair on random disjoint sorted lists
        mt19937 rng(986);
        auto build = [&](int cnt) {
            vector<vector<int>> v;
            int t = 0;
            for (int i = 0; i < cnt; ++i) {
                t += rng() % 4;                              // gap, may be 0 -> intervals touch
                int s = t, e = s + rng() % 4;
                v.push_back({s, e});
                t = e + 1;                                   // endi < start(i+1)
            }
            return v;
        };
        for (int t = 0; t < 500; ++t) {
            auto a = build(1 + rng() % 8), b = build(1 + rng() % 8);
            assert(Solution().intervalIntersection(a, b) == SolutionBrute().intervalIntersection(a, b));
        }
        // both lists at the stated limit, 1000 each, fully interleaved
        vector<vector<int>> big1, big2;
        for (int i = 0; i < 1000; ++i) { big1.push_back({4*i, 4*i+2}); big2.push_back({4*i+1, 4*i+3}); }
        auto got = Solution().intervalIntersection(big1, big2);
        assert(got.size() == 1000 && got[0] == vector<int>({1,2}) && got[999] == vector<int>({3997,3998}));
    }
    puts("interval-list-intersections: ok");
}
#endif
