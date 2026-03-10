// block-placement-queries | LC 3161 | Hard | https://leetcode.com/problems/block-placement-queries/
// Type 1 plants an obstacle at x; type 2 asks whether a block of length sz fits inside [0, x] without
// crossing an obstacle (touching is allowed).
// Approaches: 1) keep the obstacles in a sorted set and rescan the gaps per query, O(q * n)
//             2) segment tree of max gap over obstacle positions + a set for predecessor/successor,
//                O(q log n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: max-gap segment tree keyed by the RIGHT end of each gap. Time O(q log n). PRIMARY.
// Treat the origin as a permanent obstacle at 0, so the free space is a partition into gaps. Store
// gap[p] = p - prev(p) at the position of each obstacle p, i.e. index a gap by its right endpoint.
// That indexing is the whole trick: a gap stored at p lies entirely inside [0, x] exactly when
// p <= x, so a type 2 query is a prefix max over [0, x] plus the one trailing piece the tree cannot
// hold, x - pred(x), which is free space with no obstacle closing it. The block fits iff
//     max(segtree.query(0, x), x - pred(x)) >= sz.
// Inserting an obstacle at p touches two entries only: the successor q of p sees its gap shrink from
// q - prev to q - p, and p itself gains gap p - prev. Both are point updates, so a std::set for
// pred/succ plus a max segment tree is enough, and the whole thing stays online (no need to read the
// queries ahead of time).
// Positions are bounded by min(5*10^4, 3*q), so the tree is sized off the largest x actually seen.
class Solution {
public:
    vector<bool> getResults(vector<vector<int>>& queries) {
        int maxX = 1;
        for (auto& q : queries) maxX = max(maxX, q[1]);
        int size = maxX + 1;
        vector<int> tree(4 * size, 0);

        // point assign: gap[pos] = val
        function<void(int, int, int, int, int)> update = [&](int node, int lo, int hi, int pos, int val) {
            if (lo == hi) { tree[node] = val; return; }
            int mid = (lo + hi) / 2;
            if (pos <= mid) update(2 * node, lo, mid, pos, val);
            else             update(2 * node + 1, mid + 1, hi, pos, val);
            tree[node] = max(tree[2 * node], tree[2 * node + 1]);
        };
        // max over [0, r]
        function<int(int, int, int, int)> query = [&](int node, int lo, int hi, int r) {
            if (hi <= r) return tree[node];
            int mid = (lo + hi) / 2;
            int best = query(2 * node, lo, mid, r);
            if (r > mid) best = max(best, query(2 * node + 1, mid + 1, hi, r));
            return best;
        };

        set<int> obstacles{0};                        // the origin blocks the left side forever
        vector<bool> results;
        for (auto& q : queries) {
            if (q[0] == 1) {
                int x = q[1];
                auto it = obstacles.insert(x).first;
                int prev = *std::prev(it);
                update(1, 0, size - 1, x, x - prev);              // the new gap ending at x
                auto nextIt = std::next(it);
                if (nextIt != obstacles.end())
                    update(1, 0, size - 1, *nextIt, *nextIt - x); // the split gap ending at succ(x)
            } else {
                int x = q[1], sz = q[2];
                int best = query(1, 0, size - 1, x);              // gaps fully inside [0, x]
                int prev = *std::prev(obstacles.upper_bound(x));  // last obstacle at or before x
                results.push_back(max(best, x - prev) >= sz);     // trailing free run, open on the right
            }
        }
        return results;
    }
};

// ===== Approach 1: sorted set of obstacles, walk the gaps on every type 2 query. O(q * n) worst case.
// 1.5*10^5 queries against 1.5*10^5 obstacles is ~10^10 steps, so this TLEs, but it is the definition
// of the answer and the reference the segment tree is checked against.
class SolutionBrute {
public:
    vector<bool> getResults(vector<vector<int>>& queries) {
        set<int> obstacles{0};
        vector<bool> results;
        for (auto& q : queries) {
            if (q[0] == 1) {
                obstacles.insert(q[1]);
            } else {
                int x = q[1], sz = q[2], prev = 0, best = 0;
                for (int p : obstacles) {
                    if (p > x) break;
                    best = max(best, p - prev);                   // gap closed on both sides
                    prev = p;
                }
                best = max(best, x - prev);                       // trailing run up to x
                results.push_back(best >= sz);
            }
        }
        return results;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> queries, vector<bool> want) {
    assert(Solution().getResults(queries) == want);
    assert(SolutionBrute().getResults(queries) == want);
}
int main() {
    check({{1, 2}, {2, 3, 3}, {2, 3, 1}, {2, 2, 2}}, {false, true, true});          // sample 1
    check({{1, 7}, {2, 7, 6}, {1, 2}, {2, 7, 5}, {2, 7, 6}}, {true, true, false});  // sample 2
    check({{2, 5, 5}}, {true});                       // no obstacle at all: [0, 5] is free
    check({{2, 1, 1}}, {true});                       // smallest query, block exactly fills [0, 1]
    check({{1, 1}, {2, 1, 1}}, {true});               // block may touch an obstacle on both sides
    check({{1, 1}, {2, 1, 2}}, {false});              // ... but not cross it
    check({{1, 3}, {2, 5, 2}}, {true});               // fits in the trailing run [3, 5]
    check({{1, 3}, {1, 4}, {2, 5, 2}}, {true});       // gaps 3, 1 and a trailing 1: the 3 still fits
    check({{1, 1}, {1, 3}, {2, 4, 3}}, {false});      // gaps 1, 2 and a trailing 1: nothing holds 3
    check({{1, 5}, {1, 3}, {1, 1}, {2, 5, 2}}, {true});   // inserts arriving right to left
    check({{1, 1}, {1, 3}, {1, 5}, {2, 4, 2}}, {true});   // query x between two obstacles
    check({{1, 4}, {2, 3, 3}}, {true});               // an obstacle beyond x must not shrink the answer
    {                                                 // randomized cross-check against the brute force
        mt19937 rng(12345);
        for (int trial = 0; trial < 200; ++trial) {
            int lim = 1 + (int)(rng() % 30);
            vector<vector<int>> queries;
            set<int> placed;
            for (int i = 0; i < 60; ++i) {
                int x = 1 + (int)(rng() % lim);
                if (rng() % 2 == 0 && !placed.count(x)) { placed.insert(x); queries.push_back({1, x}); }
                else queries.push_back({2, x, 1 + (int)(rng() % (lim + 1))});
            }
            queries.push_back({2, lim, 1});
            assert(Solution().getResults(queries) == SolutionBrute().getResults(queries));
        }
    }
    {                                                 // stress at the limits: 1.5*10^5 queries, x up to
        const int Q = 150000, X = 50000;              // 5*10^4, half of them insertions
        vector<vector<int>> queries;
        vector<int> perm(X);
        iota(perm.begin(), perm.end(), 1);
        mt19937 rng(7);
        shuffle(perm.begin(), perm.end(), rng);
        size_t next = 0;
        for (int i = 0; i < Q; ++i) {
            if (i % 2 == 0 && next < perm.size()) queries.push_back({1, perm[next++]});
            else queries.push_back({2, X, 1 + (int)(rng() % 8)});
        }
        queries.push_back({2, X, 1});                 // every position 1..X now holds an obstacle, so
        queries.push_back({2, X, 2});                 // the gaps are all exactly 1 wide
        vector<bool> got = Solution().getResults(queries);
        assert(got.size() == (size_t)count_if(queries.begin(), queries.end(),
                                              [](const vector<int>& q) { return q[0] == 2; }));
        assert(got.front() == true);                  // early on the line is nearly empty
        assert(got[got.size() - 2] == true && got.back() == false);
    }
    {                                                 // a single huge gap: everything fits up to its size
        vector<vector<int>> queries{{1, 40000}};
        for (int sz = 39998; sz <= 40002; ++sz) queries.push_back({2, 40000, sz});
        check(queries, {true, true, true, false, false});
    }
    puts("block-placement-queries: ok");
}
#endif
