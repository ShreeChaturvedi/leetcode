// magnetic-force-between-two-balls | LC 1552 | Medium |
// https://leetcode.com/problems/magnetic-force-between-two-balls/
// Approaches: 1) every m-subset of the baskets, O(C(n,m) * m), definition only
//             2) binary search on the answer with a greedy feasibility check, O(n log n + n log V)  <- primary
//
// Maximise the minimum pairwise force. Balls sit in baskets and force is |x - y|, so once the baskets
// are SORTED the minimum pairwise distance is the minimum of the ADJACENT distances of the chosen
// baskets; no non-adjacent pair can be smaller. Sorting is not a convenience here, it is the step that
// makes that true, and the statement hands you an unsorted array on purpose: sample 2 is
// [5,4,3,2,1,1000000000], where skipping the sort gives 999999995 instead of 999999999.
//
// Feasibility is monotone: if the balls can be spread so every gap is >= d, the same placement works
// for any smaller d. So binary search d over [1, maxPos - minPos] and ask "can I place m balls with
// all gaps >= d". Greedy answers that: take the leftmost basket, then every basket at least d past the
// last one taken. Placing the first ball anywhere other than the leftmost basket only moves every
// later ball right or leaves it, so the greedy count is the maximum possible count.
//
// Bounds: d >= 1 is always achievable because the positions are distinct and m >= 2, and d can be at
// most maxPos - minPos, so the search never touches 0 and the answer is always positive. Positions
// reach 10^9 and differences stay under 2^31, so int is enough; the count must not be, if you ever
// switch to summing distances.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: binary search on the answer. Time O(n log n + n log V), Space O(1). PRIMARY.
class Solution {
    // greedy: how many balls fit if every gap must be at least d
    static int fit(const vector<int>& p, int d) {
        int cnt = 1, last = p[0];
        for (size_t i = 1; i < p.size(); ++i)
            if (p[i] - last >= d) {
                ++cnt;
                last = p[i];
            }
        return cnt;
    }

public:
    int maxDistance(vector<int>& position, int m) {
        sort(position.begin(), position.end());
        int lo = 1, hi = position.back() - position.front();
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;  // bias up: lo is the last known-feasible d
            if (fit(position, mid) >= m)
                lo = mid;
            else
                hi = mid - 1;
        }
        return lo;
    }
};

// ===== Approach 1: try every choice of m baskets. Time O(C(n,m) * m), Space O(1).
// Only usable for tiny n, and only here to cross-check the greedy. It is the statement read literally:
// distribute the balls, score the placement by its minimum pairwise force, maximise.
class SolutionSubsets {
public:
    int maxDistance(vector<int>& position, int m) {
        vector<int> p = position;
        sort(p.begin(), p.end());
        int n = p.size(), best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (__builtin_popcount(mask) != m) continue;
            int prev = -1, worst = INT_MAX;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) {
                    if (prev >= 0) worst = min(worst, p[i] - prev);
                    prev = p[i];
                }
            best = max(best, worst);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // sample 1: baskets 1, 4, 7
        vector<int> p{1, 2, 3, 4, 7};
        assert(Solution().maxDistance(p, 3) == 3);
    }
    {  // sample 2: unsorted input, and the two extremes are the answer
        vector<int> p{5, 4, 3, 2, 1, 1000000000};
        assert(Solution().maxDistance(p, 2) == 999999999);
    }
    {  // smallest input: two baskets, two balls
        vector<int> p{1, 5};
        assert(Solution().maxDistance(p, 2) == 4);
    }
    {  // m == n: every basket is used, so the answer is the smallest adjacent gap
        vector<int> p{9, 1, 4, 3};  // sorted: 1 3 4 9, gaps 2 1 5
        assert(Solution().maxDistance(p, 4) == 1);
    }
    {  // m == 2 always spans the extremes
        vector<int> p{7, 3, 100, 42, 1};
        assert(Solution().maxDistance(p, 2) == 99);
    }
    {  // evenly spaced, m divides the span exactly
        vector<int> p{1, 2, 3, 4, 5, 6, 7, 8, 9};
        assert(Solution().maxDistance(p, 3) == 4);  // 1, 5, 9
    }
    {  // a tight cluster plus one far basket: two balls must land in the cluster, so the answer is
        // the best gap inside it, not anything near 1000
        vector<int> p{1, 2, 3, 1000};
        assert(Solution().maxDistance(p, 3) == 2);  // 1, 3, 1000
    }
    {  // positions at the value limits
        vector<int> p{1, 1000000000};
        assert(Solution().maxDistance(p, 2) == 999999999);
    }

    // randomised cross-check against the exhaustive subset search, unsorted inputs and distinct values
    {
        mt19937 rng(1552);
        for (int t = 0; t < 2000; ++t) {
            int n = 2 + (int)(rng() % 9);
            set<int> vals;
            while ((int)vals.size() < n) vals.insert(1 + (int)(rng() % 40));
            vector<int> p(vals.begin(), vals.end());
            shuffle(p.begin(), p.end(), rng);
            int m = 2 + (int)(rng() % (n - 1));
            auto a = p, b = p;
            assert(Solution().maxDistance(a, m) == SolutionSubsets().maxDistance(b, m));
        }
    }

    // n at the stated limit. 100000 baskets at 1..100000: with m balls the answer is
    // floor(99999 / (m - 1)), which the binary search has to land on exactly.
    {
        vector<int> big(100000);
        iota(big.begin(), big.end(), 1);
        auto a = big;
        assert(Solution().maxDistance(a, 100000) == 1);
        auto b = big;
        assert(Solution().maxDistance(b, 2) == 99999);
        auto c = big;
        assert(Solution().maxDistance(c, 1000) == 99999 / 999);
        auto d = big;
        assert(Solution().maxDistance(d, 3) == 99999 / 2);
    }
    {  // n at the limit with positions spread over the full 10^9 range, so d is large
        vector<int> big(100000);
        for (int i = 0; i < 100000; ++i) big[i] = 1 + i * 10000;  // last is 999990001
        reverse(big.begin(), big.end());
        auto a = big;
        assert(Solution().maxDistance(a, 2) == 999990000);
        auto b = big;
        assert(Solution().maxDistance(b, 100000) == 10000);
    }

    puts("magnetic-force-between-two-balls: ok");
}
#endif
