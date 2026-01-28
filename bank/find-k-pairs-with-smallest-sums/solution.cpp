// find-k-pairs-with-smallest-sums | LC 373 | Medium
// https://leetcode.com/problems/find-k-pairs-with-smallest-sums/
// Approaches: 1) min-heap over a frontier of (i, j), seeded with column 0  <- primary
//             2) build all n1*n2 pairs, sort, take k (kept for the derivation, TLEs on the judge)
//
// The grid trick: think of sums[i][j] = nums1[i] + nums2[j] as a matrix whose rows and columns are
// both non-decreasing. The k smallest entries form a staircase. Keep one candidate per row (the
// leftmost unused column of that row) in a min-heap; popping (i, j) admits exactly one successor,
// (i, j + 1). Every cell is therefore pushed at most once, so no visited set is needed. Pushing
// both (i+1, j) and (i, j+1) is the version that DOES need dedup, and is the common bug.
//
// Seed only min(n1, k) rows: rows beyond the k-th can never contribute, and n1 is up to 1e5 while
// k is at most 1e4.
//
// Sums fit in int (2 * 1e9 < 2^31 - 1) but the heap stores them as long long anyway; there is no
// reason to sit one factor of two away from the boundary.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: frontier min-heap. Time O(min(n1,k) + k log min(n1,k)), Space O(min(n1,k)).
// PRIMARY.
class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        int n1 = (int)nums1.size(), n2 = (int)nums2.size();
        // (sum, i, j), smallest sum on top
        using Node = tuple<long long, int, int>;
        priority_queue<Node, vector<Node>, greater<Node>> pq;
        int rows = min<long long>(n1, k);
        for (int i = 0; i < rows; ++i)
            pq.emplace((long long)nums1[i] + nums2[0], i, 0);

        vector<vector<int>> res;
        res.reserve(k);
        while ((int)res.size() < k && !pq.empty()) {
            auto [s, i, j] = pq.top();
            pq.pop();
            res.push_back({nums1[i], nums2[j]});
            if (j + 1 < n2) pq.emplace((long long)nums1[i] + nums2[j + 1], i, j + 1);
        }
        return res;
    }
};

// ===== Approach 2: materialize every pair, sort by sum, keep the first k.
// Time O(n1 * n2 log(n1 * n2)), Space O(n1 * n2). With n1 = n2 = 1e5 that is 1e10 pairs, so this
// exists only to show what the heap is compressing. Test oracle.
class SolutionBrute {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        vector<pair<long long, pair<int, int>>> all;
        all.reserve(nums1.size() * nums2.size());
        for (int u : nums1)
            for (int v : nums2) all.push_back({(long long)u + v, {u, v}});
        stable_sort(all.begin(), all.end(),
                    [](const auto& a, const auto& b) { return a.first < b.first; });
        vector<vector<int>> res;
        for (int i = 0; i < k && i < (int)all.size(); ++i)
            res.push_back({all[i].second.first, all[i].second.second});
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<long long> sums(const vector<vector<int>>& ps) {
    vector<long long> s;
    for (const auto& p : ps) s.push_back((long long)p[0] + p[1]);
    sort(s.begin(), s.end());
    return s;
}

int main() {
    // sample 1
    {
        vector<int> a{1, 7, 11}, b{2, 4, 6};
        vector<vector<int>> want{{1, 2}, {1, 4}, {1, 6}};
        assert(Solution().kSmallestPairs(a, b, 3) == want);
    }
    // sample 2: duplicate values, tie on the smallest sum
    {
        vector<int> a{1, 1, 2}, b{1, 2, 3};
        vector<vector<int>> want{{1, 1}, {1, 1}};
        assert(Solution().kSmallestPairs(a, b, 2) == want);
    }
    // single element each, k = 1 (both stated lower bounds)
    {
        vector<int> a{5}, b{-5};
        vector<vector<int>> want{{5, -5}};
        assert(Solution().kSmallestPairs(a, b, 1) == want);
    }
    // k equals the full cross product: every pair must come out, ordered by sum
    {
        vector<int> a{1, 2}, b{3, 4};
        auto got = Solution().kSmallestPairs(a, b, 4);
        assert(got.size() == 4);
        assert(sums(got) == (vector<long long>{4, 5, 5, 6}));
    }
    // one array far longer than k: seeding all of nums1 would be wasteful, and the answer must
    // still only touch the first rows
    {
        vector<int> a(1000), b{0};
        for (int i = 0; i < 1000; ++i) a[i] = i;
        auto got = Solution().kSmallestPairs(a, b, 3);
        vector<vector<int>> want{{0, 0}, {1, 0}, {2, 0}};
        assert(got == want);
    }
    // extreme values: sums span -2e9 .. 2e9, the widest the constraints allow
    {
        vector<int> a{-1000000000, 1000000000}, b{-1000000000, 1000000000};
        auto got = Solution().kSmallestPairs(a, b, 4);
        assert(sums(got) == (vector<long long>{-2000000000LL, 0, 0, 2000000000LL}));
    }
    // all values identical: every sum ties, so the heap must still emit exactly k pairs
    {
        vector<int> a(20, 7), b(20, 7);
        auto got = Solution().kSmallestPairs(a, b, 50);
        assert(got.size() == 50);
        for (const auto& p : got) assert(p[0] == 7 && p[1] == 7);
    }
    // randomized cross-check against the exhaustive oracle, comparing sorted sums (pairs that tie
    // on the boundary sum are interchangeable, so the pair values themselves are not unique)
    {
        mt19937 rng(29);
        for (int t = 0; t < 400; ++t) {
            int n1 = 1 + (int)(rng() % 8), n2 = 1 + (int)(rng() % 8);
            vector<int> a(n1), b(n2);
            for (int& x : a) x = (int)(rng() % 21) - 10;
            for (int& x : b) x = (int)(rng() % 21) - 10;
            sort(a.begin(), a.end());
            sort(b.begin(), b.end());
            int k = 1 + (int)(rng() % (n1 * n2));
            auto got = Solution().kSmallestPairs(a, b, k);
            auto want = SolutionBrute().kSmallestPairs(a, b, k);
            assert((int)got.size() == k);
            assert(sums(got) == sums(want));
        }
    }
    // stress at the stated limits: n1 = n2 = 1e5, k = 1e4. Approach 2 would be 1e10 pairs.
    {
        int n = 100000;
        vector<int> a(n), b(n);
        for (int i = 0; i < n; ++i) { a[i] = i; b[i] = 2 * i; }
        auto got = Solution().kSmallestPairs(a, b, 10000);
        assert(got.size() == 10000);
        auto s = sums(got);
        assert(is_sorted(s.begin(), s.end()));
        assert(s.front() == 0);
    }
    puts("find-k-pairs-with-smallest-sums: ok");
}
#endif
