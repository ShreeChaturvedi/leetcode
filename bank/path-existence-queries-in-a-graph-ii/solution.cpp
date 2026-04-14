// path-existence-queries-in-a-graph-ii | LC 3534 | Hard | https://leetcode.com/problems/path-existence-queries-in-a-graph-ii/
// Approaches: 1) sort + two pointers + binary lifting on "farthest reachable", O((n + q) log n) <- primary
//             2) the same greedy walked one hop at a time, O(n) per query. Correct, too slow, and
//                the thing binary lifting compresses.
//             3) explicit O(n^2) graph + BFS per query. Oracle only.
//
// Difference from part I (LC 3532): there `nums` was given sorted and only connectivity was asked,
// so a single scan for component ids answered everything. Here `nums` is UNSORTED and the question
// is the actual shortest distance, so the values have to be sorted first and every index mapped to
// its rank. Getting that mapping wrong is the whole trap: index order carries no meaning at all.
//
// After sorting, node k is adjacent to exactly the contiguous rank window [lo(k), hi(k)] where
// hi(k) is the last rank with v[hi] - v[k] <= maxDiff. Both endpoints are monotone in k, so two
// pointers build them in O(n). The graph is never materialised: it has up to n^2/2 edges.
//
// Greedy lemma. To move right from rank a to rank b, the set of ranks reachable in at most t hops
// is a contiguous interval whose right end is hi^t(a). Proof sketch: hi is nondecreasing, so from
// any k <= hi(a) the next hop reaches at most hi(hi(a)); jumping to the current rightmost rank is
// therefore never worse than jumping short. So the distance is the least t with hi^t(a) >= b, and
// the query is a "how many times do I apply hi" question, which is exactly binary lifting.
// Symmetry handles a > b: swap the endpoints, since the graph is undirected and lo is the mirror of
// hi. Unreachable is a separate check: components are maximal runs of ranks with adjacent gap
// <= maxDiff, the same one-pass fact as part I, and that also guarantees the lifting terminates.
//
// u == v answers 0 (sample 3). Two DIFFERENT indices holding equal values answer 1, since maxDiff
// is at least 0 so an edge always exists between them.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary lifting over hi(). Time O((n + q) log n), Space O(n log n). PRIMARY.
class Solution {
public:
    vector<int> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return nums[a] < nums[b]; });
        vector<int> pos(n), v(n);
        for (int k = 0; k < n; ++k) { pos[order[k]] = k; v[k] = nums[order[k]]; }

        vector<int> comp(n, 0);
        for (int k = 1; k < n; ++k) comp[k] = comp[k - 1] + (v[k] - v[k - 1] > maxDiff);

        int LOG = 1;
        while ((1 << LOG) < n) ++LOG;
        ++LOG;                                          // one spare level so the descent can't stall
        vector<vector<int>> up(LOG, vector<int>(n));
        for (int k = 0, j = 0; k < n; ++k) {            // up[0][k] = hi(k), by two pointers
            if (j < k) j = k;
            while (j + 1 < n && v[j + 1] - v[k] <= maxDiff) ++j;
            up[0][k] = j;
        }
        for (int b = 1; b < LOG; ++b)
            for (int k = 0; k < n; ++k) up[b][k] = up[b - 1][up[b - 1][k]];

        vector<int> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) {
            int a = pos[q[0]], b = pos[q[1]];
            if (a == b) { ans.push_back(0); continue; }
            if (a > b) swap(a, b);
            if (comp[a] != comp[b]) { ans.push_back(-1); continue; }
            int steps = 0, cur = a;
            for (int e = LOG - 1; e >= 0; --e)
                if (up[e][cur] < b) { cur = up[e][cur]; steps += 1 << e; }
            ans.push_back(steps + 1);                   // one more hop now covers b
        }
        return ans;
    }
};

// ===== Approach 2: the same greedy, one hop per iteration. Time O(n) per query, Space O(n).
// This is what binary lifting is compressing. Kept because the lemma is much easier to see here:
// stand at the farthest rank reached so far and jump to hi of it. At n = q = 10^5 it is 10^10 steps
// in the worst case, so it is a derivation step, not a submission.
class SolutionGreedy {
public:
    vector<int> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return nums[a] < nums[b]; });
        vector<int> pos(n), v(n), hi(n);
        for (int k = 0; k < n; ++k) { pos[order[k]] = k; v[k] = nums[order[k]]; }
        for (int k = 0, j = 0; k < n; ++k) {
            if (j < k) j = k;
            while (j + 1 < n && v[j + 1] - v[k] <= maxDiff) ++j;
            hi[k] = j;
        }
        vector<int> ans;
        for (const auto& q : queries) {
            int a = pos[q[0]], b = pos[q[1]];
            if (a > b) swap(a, b);
            int cur = a, steps = 0;
            while (cur < b) {
                int nx = hi[cur];
                if (nx == cur) { steps = -1; break; }   // stuck: different components
                cur = nx;
                ++steps;
            }
            ans.push_back(steps);
        }
        return ans;
    }
};

// ===== Approach 3: build every edge, BFS per query. Time O(n^2 + q * n^2), Space O(n^2). Oracle.
// The definition transcribed literally, with no use of sorting. It exists to prove the greedy on
// small inputs.
class SolutionBrute {
public:
    vector<int> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        vector<vector<int>> adj(n);
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (abs(nums[i] - nums[j]) <= maxDiff) { adj[i].push_back(j); adj[j].push_back(i); }
        vector<int> ans;
        for (const auto& q : queries) {
            vector<int> d(n, -1);
            d[q[0]] = 0;
            queue<int> bq;
            bq.push(q[0]);
            while (!bq.empty()) {
                int u = bq.front();
                bq.pop();
                for (int w : adj[u]) if (d[w] < 0) { d[w] = d[u] + 1; bq.push(w); }
            }
            ans.push_back(d[q[1]]);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, vector<int> nums, int maxDiff, vector<vector<int>> queries, vector<int> want) {
    auto a = nums, b = nums, c = nums;
    assert(Solution().pathExistenceQueries(n, a, maxDiff, queries) == want);
    assert(SolutionGreedy().pathExistenceQueries(n, b, maxDiff, queries) == want);
    assert(SolutionBrute().pathExistenceQueries(n, c, maxDiff, queries) == want);
}
int main() {
    check(5, {1, 8, 3, 4, 2}, 3, {{0, 3}, {2, 4}}, {1, 1});                       // sample 1
    check(5, {5, 3, 1, 9, 10}, 2, {{0, 1}, {0, 2}, {2, 3}, {4, 3}}, {1, 2, -1, 1});  // sample 2
    check(3, {3, 6, 1}, 1, {{0, 0}, {0, 1}, {1, 2}}, {0, -1, -1});                // sample 3

    check(1, {0}, 0, {{0, 0}}, {0});                          // n == 1
    check(2, {7, 7}, 0, {{0, 1}, {1, 0}}, {1, 1});            // equal values, maxDiff 0: adjacent
    check(4, {0, 100000, 0, 100000}, 100000, {{0, 1}, {0, 2}}, {1, 1});   // value range at the limit
    check(4, {10, 20, 30, 40}, 10, {{0, 3}, {3, 0}, {1, 2}}, {3, 3, 1});  // a chain, symmetric
    check(4, {40, 30, 20, 10}, 10, {{0, 3}, {3, 0}}, {3, 3});  // descending input: index order is
                                                               // meaningless, only the rank order is
    check(5, {0, 0, 0, 0, 0}, 0, {{0, 4}, {2, 2}}, {1, 0});    // all equal: a clique
    check(5, {0, 50, 100, 150, 200}, 0, {{0, 1}, {0, 4}}, {-1, -1});   // maxDiff 0, all distinct

    {   // random unsorted inputs vs the explicit-graph BFS. Duplicates, zero maxDiff, and rank
        // collisions are all in the generator on purpose.
        mt19937 rng(3534);
        for (int trial = 0; trial < 800; ++trial) {
            int n = 1 + (int)(rng() % 12);
            vector<int> nums(n);
            for (int& x : nums) x = rng() % 15;
            int maxDiff = rng() % 5;
            vector<vector<int>> qs;
            for (int i = 0; i < 12; ++i) qs.push_back({(int)(rng() % n), (int)(rng() % n)});
            auto c = nums;
            auto want = SolutionBrute().pathExistenceQueries(n, c, maxDiff, qs);
            auto a = nums, b = nums;
            assert(Solution().pathExistenceQueries(n, a, maxDiff, qs) == want);
            assert(SolutionGreedy().pathExistenceQueries(n, b, maxDiff, qs) == want);
        }
    }

    {   // n and q at the stated limits, 10^5 each, shuffled so the rank mapping is actually needed.
        // maxDiff 10 over values 0..n-1 makes the far corners exactly ceil(99999 / 10) = 10000 hops.
        const int n = 100000;
        vector<int> nums(n);
        iota(nums.begin(), nums.end(), 0);
        shuffle(nums.begin(), nums.end(), mt19937(11));
        vector<int> where(n);
        for (int i = 0; i < n; ++i) where[nums[i]] = i;      // where[value] = its index
        vector<vector<int>> qs;
        qs.reserve(100000);
        qs.push_back({where[0], where[n - 1]});
        qs.push_back({where[0], where[10]});
        qs.push_back({where[0], where[11]});
        qs.push_back({where[5], where[5]});
        while ((int)qs.size() < 100000) qs.push_back({where[qs.size() % n], where[(qs.size() * 7 + 3) % n]});
        auto a = nums;
        auto got = Solution().pathExistenceQueries(n, a, 10, qs);
        assert(got.size() == 100000);
        assert(got[0] == 10000);
        assert(got[1] == 1);
        assert(got[2] == 2);
        assert(got[3] == 0);
    }

    {   // 10^5 nodes split into disconnected blocks: every cross-block query must be -1 and the
        // binary lifting must not spin when it cannot advance.
        const int n = 100000;
        vector<int> nums(n);
        for (int i = 0; i < n; ++i) nums[i] = (i / 1000) * 100 + (i % 1000) % 3;   // gap 97 between blocks
        vector<vector<int>> qs;
        for (int i = 0; i < 100000; ++i) qs.push_back({i % n, (i + 1500) % n});
        auto a = nums;
        auto got = Solution().pathExistenceQueries(n, a, 5, qs);
        assert(got.size() == 100000);
        assert(got[0] == -1);                             // node 0 and node 1500 are two blocks apart
        for (int x : got) assert(x == -1 || x >= 0);
    }
    puts("path-existence-queries-in-a-graph-ii: ok");
}
#endif
