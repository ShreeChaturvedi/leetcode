// assign-cookies | LC 455 | Easy | https://leetcode.com/problems/assign-cookies/
// Approaches: 1) sort both + two pointers, ascending O(n log n + m log m)  <- primary
//             2) same greedy walked from the largest cookie down, for the exchange-argument view
// g.length <= 3e4, s.length may be 0, values in [1, 2^31-1] so a single value fits in int but
// never add two of them. Nothing here sums, so int is safe throughout.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort both, two pointers. Time O(n log n + m log m), Space O(1) beyond the sort. PRIMARY.
// Greedy: hand the smallest cookie that satisfies the least greedy unserved child to that child.
// Exchange argument: if an optimal assignment gives child i a cookie larger than the smallest that
// fits, swapping in the smaller one keeps it valid and frees the larger one, so the greedy never loses.
// Only the child pointer advances on a miss: a cookie too small for the least greedy child is too
// small for everyone left.
class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());
        size_t i = 0, j = 0;            // i over children, j over cookies
        while (i < g.size() && j < s.size()) {
            if (s[j] >= g[i]) ++i;      // cookie j contents child i, both consumed
            ++j;                        // cookie j is spent either way
        }
        return (int)i;
    }
};

// ===== Approach 2: sort both, walk from the largest. Time O(n log n + m log m), Space O(1).
// Mirror image: give the biggest cookie to the greediest child it can satisfy. Same count, and it
// is the version where the exchange argument is easiest to see, so it doubles as a cross-check.
class SolutionDesc {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());
        int i = (int)g.size() - 1, j = (int)s.size() - 1, cnt = 0;
        while (i >= 0 && j >= 0) {
            if (s[j] >= g[i]) { ++cnt; --j; }   // biggest cookie left fits the greediest child left
            --i;                                // that child is either served or unservable
        }
        return cnt;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> g{1,2,3}, s{1,1};   assert(Solution().findContentChildren(g, s) == 1); }
    { vector<int> g{1,2}, s{1,2,3};   assert(Solution().findContentChildren(g, s) == 2); }

    // no cookies at all: s.length may be 0.
    { vector<int> g{1,2,3}, s{};      assert(Solution().findContentChildren(g, s) == 0); }

    // every cookie too small.
    { vector<int> g{5,6,7}, s{1,2,3}; assert(Solution().findContentChildren(g, s) == 0); }

    // the case that breaks "pair them up in input order without sorting": unsorted input where the
    // index-wise pairing gives 1 but the answer is 2.
    { vector<int> g{2,1}, s{1,2};     assert(Solution().findContentChildren(g, s) == 2); }

    // duplicates on both sides.
    { vector<int> g{1,1,1}, s{1,1};   assert(Solution().findContentChildren(g, s) == 2); }

    // boundary values: greed and size both at 2^31-1.
    { vector<int> g{INT_MAX, 1}, s{INT_MAX}; assert(Solution().findContentChildren(g, s) == 1); }

    // randomized cross-check of the two directions against an O(n*m) matching-free reference.
    {
        mt19937 rng(455);
        for (int t = 0; t < 500; ++t) {
            int n = (int)(rng() % 8), m = (int)(rng() % 8);
            vector<int> g(n), s(m);
            for (int& x : g) x = (int)(rng() % 6) + 1;
            for (int& x : s) x = (int)(rng() % 6) + 1;
            vector<int> a = g, b = s, c = g, d = s;
            int r1 = Solution().findContentChildren(a, b);
            int r2 = SolutionDesc().findContentChildren(c, d);
            assert(r1 == r2);
            // reference: sorted multisets, greedily consume.
            sort(g.begin(), g.end()); sort(s.begin(), s.end());
            multiset<int> pool(s.begin(), s.end());
            int ref = 0;
            for (int need : g) {
                auto it = pool.lower_bound(need);
                if (it != pool.end()) { pool.erase(it); ++ref; }
            }
            assert(r1 == ref);
        }
    }

    // n at the stated limit, 3e4 each.
    {
        vector<int> g(30000), s(30000);
        for (int i = 0; i < 30000; ++i) { g[i] = i + 1; s[i] = 30000 - i; }
        assert(Solution().findContentChildren(g, s) == 30000);
    }

    puts("assign-cookies: ok");
}
#endif
