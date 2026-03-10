// number-of-ways-to-assign-edge-weights-ii | LC 3559 | Hard | https://leetcode.com/problems/number-of-ways-to-assign-edge-weights-ii/
// Each edge on the u-v path gets weight 1 or 2; count assignments making the path sum odd, mod 1e9+7.
// Approaches: 1) walk the path per query, count parities O(n) each  2) binary-lifting LCA for the
//             path length, closed form 2^(d-1)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: closed form + binary lifting LCA. Time O((n + q) log n), Space O(n log n). PRIMARY.
// The counting half collapses. On a path of d edges the sum is odd iff an odd number of edges got
// weight 1 (weight 2 never changes parity), so the count is sum_{k odd} C(d, k) = 2^(d-1) for d >= 1,
// and 0 for d = 0 (an empty path has cost 0, which is even; the [1,1] sample pins this down).
// Nothing about the tree's shape matters except d.
// So every query reduces to a distance: d = depth[u] + depth[v] - 2*depth[lca(u,v)]. Binary lifting
// gives the LCA in O(log n) after an O(n log n) build. The DFS is iterative because n = 10^5 in a
// straight chain would blow a recursive stack.
// Note the parity trick that does NOT suffice here: d is even iff depth[u] and depth[v] have the
// same parity, no LCA needed, but the answer needs d itself, not just its parity.
class Solution {
public:
    vector<int> assignEdgeWeights(vector<vector<int>>& edges, vector<vector<int>>& queries) {
        const long long MOD = 1'000'000'007;
        int n = (int)edges.size() + 1;
        vector<int> head(n + 1, -1), nxt(2 * (n - 1)), to(2 * (n - 1));
        int ec = 0;
        auto addEdge = [&](int u, int v) { to[ec] = v; nxt[ec] = head[u]; head[u] = ec++; };
        for (auto& e : edges) { addEdge(e[0], e[1]); addEdge(e[1], e[0]); }

        int LOG = 1;
        while ((1 << LOG) < n) ++LOG;
        vector<int> depth(n + 1, 0), order;
        vector<vector<int>> up(LOG + 1, vector<int>(n + 1, 0));   // up[k][v] = 2^k-th ancestor, 0 = none
        order.reserve(n);
        {                                                          // iterative DFS from the root, node 1
            vector<int> stk{1};
            vector<char> seen(n + 1, 0);
            seen[1] = 1;
            up[0][1] = 0;
            while (!stk.empty()) {
                int v = stk.back(); stk.pop_back();
                order.push_back(v);
                for (int e = head[v]; e != -1; e = nxt[e]) {
                    int w = to[e];
                    if (seen[w]) continue;
                    seen[w] = 1;
                    depth[w] = depth[v] + 1;
                    up[0][w] = v;
                    stk.push_back(w);
                }
            }
        }
        for (int k = 1; k <= LOG; ++k)                             // parents are filled in BFS/DFS order,
            for (int v : order) up[k][v] = up[k - 1][up[k - 1][v]];// so up[k-1][v] is already correct

        vector<long long> pow2(n + 1);
        pow2[0] = 1;
        for (int i = 1; i <= n; ++i) pow2[i] = pow2[i - 1] * 2 % MOD;

        auto lca = [&](int u, int v) {
            if (depth[u] < depth[v]) swap(u, v);
            int diff = depth[u] - depth[v];
            for (int k = 0; k <= LOG; ++k) if (diff >> k & 1) u = up[k][u];
            if (u == v) return u;
            for (int k = LOG; k >= 0; --k)
                if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
            return up[0][u];
        };

        vector<int> ans;
        ans.reserve(queries.size());
        for (auto& q : queries) {
            int u = q[0], v = q[1];
            int d = depth[u] + depth[v] - 2 * depth[lca(u, v)];
            ans.push_back(d == 0 ? 0 : (int)pow2[d - 1]);          // 2^(d-1) odd-weight assignments
        }
        return ans;
    }
};

// ===== Approach 1: climb to the LCA one parent at a time, sum C(d, k) over odd k. O(n) per query.
// 10^5 queries on a 10^5-node chain is 10^10 steps, so this TLEs. It is here because it never uses
// the 2^(d-1) identity: it adds the binomials from a Pascal triangle, which is what the formula has
// to agree with.
class SolutionWalk {
public:
    vector<int> assignEdgeWeights(vector<vector<int>>& edges, vector<vector<int>>& queries) {
        const long long MOD = 1'000'000'007;
        int n = (int)edges.size() + 1;
        vector<vector<int>> adj(n + 1);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<int> depth(n + 1, 0), par(n + 1, 0);
        vector<int> stk{1};
        vector<char> seen(n + 1, 0);
        seen[1] = 1;
        while (!stk.empty()) {
            int v = stk.back(); stk.pop_back();
            for (int w : adj[v]) if (!seen[w]) { seen[w] = 1; depth[w] = depth[v] + 1; par[w] = v; stk.push_back(w); }
        }
        vector<vector<long long>> C(n + 1);           // Pascal's triangle, rows 0..n
        for (int i = 0; i <= n; ++i) {
            C[i].assign(i + 1, 1);
            for (int k = 1; k < i; ++k) C[i][k] = (C[i - 1][k - 1] + C[i - 1][k]) % MOD;
        }
        vector<int> ans;
        for (auto& q : queries) {
            int u = q[0], v = q[1], d = 0;
            while (depth[u] > depth[v]) { u = par[u]; ++d; }
            while (depth[v] > depth[u]) { v = par[v]; ++d; }
            while (u != v) { u = par[u]; v = par[v]; d += 2; }
            long long ways = 0;
            for (int k = 1; k <= d; k += 2) ways = (ways + C[d][k]) % MOD;   // odd number of 1s
            ans.push_back((int)ways);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> edges, vector<vector<int>> queries, vector<int> want) {
    assert(Solution().assignEdgeWeights(edges, queries) == want);
    assert(SolutionWalk().assignEdgeWeights(edges, queries) == want);
}
int main() {
    check({{1, 2}}, {{1, 1}, {1, 2}}, {0, 1});                     // sample 1: empty path counts 0
    check({{1, 2}, {1, 3}, {3, 4}, {3, 5}},
          {{1, 4}, {3, 4}, {2, 5}}, {2, 1, 4});                    // sample 2
    check({{1, 2}}, {{2, 2}, {2, 1}}, {0, 1});                     // query order swapped, same path
    {                                                              // star: every pair through the root
        vector<vector<int>> edges;
        for (int v = 2; v <= 6; ++v) edges.push_back({1, v});
        check(edges, {{2, 3}, {2, 1}, {5, 6}}, {2, 1, 2});         // d = 2, 1, 2
    }
    {                                                              // chain 1-2-...-10, d = |i - j|
        vector<vector<int>> edges;
        for (int v = 1; v < 10; ++v) edges.push_back({v, v + 1});
        check(edges, {{1, 10}, {4, 5}, {2, 9}, {7, 7}}, {256, 1, 64, 0});
    }
    {                                                              // deep chain, exponent past 2^31
        vector<vector<int>> edges;
        for (int v = 1; v < 40; ++v) edges.push_back({v, v + 1});
        long long want = 1;
        for (int i = 0; i < 38; ++i) want = want * 2 % 1'000'000'007;
        check(edges, {{1, 40}}, {(int)want});
    }
    {                                                              // edges listed child-first and out of
        vector<vector<int>> edges{{4, 3}, {3, 1}, {5, 3}, {2, 1}}; // order: the DFS must not assume it
        check(edges, {{1, 4}, {3, 4}, {2, 5}}, {2, 1, 4});         // same tree as sample 2
    }
    {                                                              // stress: 10^5-node chain, 10^5 queries
        int n = 100000;
        vector<vector<int>> edges;
        for (int v = 1; v < n; ++v) edges.push_back({v, v + 1});
        vector<vector<int>> queries;
        for (int i = 0; i < n; ++i) queries.push_back({1 + i % 1000, n - i % 1000});
        vector<int> got = Solution().assignEdgeWeights(edges, queries);
        assert((int)got.size() == n);
        vector<long long> pow2(n + 1, 1);
        for (int k = 1; k <= n; ++k) pow2[k] = pow2[k - 1] * 2 % 1'000'000'007;
        for (int i = 0; i < n; ++i) {                              // d = (n - i%1000) - (1 + i%1000)
            int d = (n - i % 1000) - (1 + i % 1000);
            assert(got[i] == (int)pow2[d - 1]);
        }
    }
    {                                                              // stress: 10^5-node star (depth 1)
        int n = 100000;
        vector<vector<int>> edges;
        for (int v = 2; v <= n; ++v) edges.push_back({1, v});
        vector<vector<int>> queries;
        for (int v = 2; v <= n; ++v) queries.push_back({v, v == n ? 2 : v + 1});   // two leaves, d = 2
        queries.push_back({7, 7});                                 // and one degenerate self query
        vector<int> got = Solution().assignEdgeWeights(edges, queries);
        for (size_t i = 0; i < queries.size(); ++i)
            assert(got[i] == (queries[i][0] == queries[i][1] ? 0 : 2));
    }
    {                                                              // the 2^(d-1) formula against a
        for (int d = 1; d <= 16; ++d) {                            // literal enumeration of 2^d weights
            long long odd = 0;
            for (int mask = 0; mask < (1 << d); ++mask) {
                int sum = 0;
                for (int i = 0; i < d; ++i) sum += (mask >> i & 1) ? 2 : 1;
                odd += sum & 1;
            }
            assert(odd == (1LL << (d - 1)));
        }
    }
    puts("number-of-ways-to-assign-edge-weights-ii: ok");
}
#endif
