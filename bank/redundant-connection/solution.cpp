// redundant-connection | LC 684 | Medium | https://leetcode.com/problems/redundant-connection/
// Approaches: 1) union-find, return the first edge whose endpoints are already joined  <- primary
//             2) incremental DFS reachability test per edge, O(n^2)
// The graph is a tree plus exactly one extra edge: n nodes labelled 1..n and n edges, connected,
// undirected, no repeated edges. So there is exactly one cycle. LeetCode wants "the answer that
// occurs last in the input" when several removals work; every edge of the cycle is a valid removal,
// so the answer is the cycle edge with the largest input index. Scanning left to right, the FIRST
// edge that fails to merge two components is exactly that edge: it is the one that closes the cycle,
// and every later edge is a tree edge hanging off it.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: union-find with path compression + union by size. Time O(n a(n)), Space O(n). PRIMARY.
class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();               // node labels are 1..n, since 1 <= a < b <= edges.length
        vector<int> parent(n + 1), sz(n + 1, 1);
        iota(parent.begin(), parent.end(), 0);
        function<int(int)> find = [&](int x) {
            while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }  // path halving
            return x;
        };
        for (auto& e : edges) {
            int a = find(e[0]), b = find(e[1]);
            if (a == b) return e;           // both ends already connected: this edge closes the cycle
            if (sz[a] < sz[b]) swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];
        }
        return {};                          // unreachable given the stated constraints
    }
};

// ===== Approach 2: build the graph edge by edge, DFS to test "already reachable". Time O(n^2), Space O(n).
// Kept because it is the derivation: union-find is just this reachability question answered in
// near-constant time. n <= 1000 so O(n^2) = 1e6 also passes; the point is that it does not scale.
class SolutionDFS {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<vector<int>> adj(n + 1);
        for (auto& e : edges) {
            if (reachable(adj, e[0], e[1], n)) return e;
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        return {};
    }
private:
    bool reachable(vector<vector<int>>& adj, int src, int dst, int n) {
        vector<char> seen(n + 1, 0);
        vector<int> st{src};
        seen[src] = 1;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            if (u == dst) return true;
            for (int v : adj[u]) if (!seen[v]) { seen[v] = 1; st.push_back(v); }
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> edges, vector<int> want) {
    vector<vector<int>> e1 = edges, e2 = edges;
    assert(Solution().findRedundantConnection(e1) == want);
    assert(SolutionDFS().findRedundantConnection(e2) == want);
}

int main() {
    check({{1,2},{1,3},{2,3}}, {2,3});                       // sample 1
    check({{1,2},{2,3},{3,4},{1,4},{1,5}}, {1,4});           // sample 2
    check({{1,2},{2,3},{1,3}}, {1,3});                       // smallest legal input, n == 3
    check({{1,4},{3,4},{1,3},{1,2}}, {1,3});                 // the cycle edge is not the last edge overall
    check({{2,3},{1,2},{1,3},{1,4},{1,5},{1,6}}, {1,3});     // long tail of tree edges after the cycle
    check({{1,2},{1,3},{1,4},{2,3}}, {2,3});                 // self-loop-free triangle hanging off a star

    {   // a long path 1-2-...-n plus the closing edge n-1: the cycle is the whole graph and the
        // closing edge is last, so a wrong "first cycle edge seen" answer would differ.
        int n = 1000;
        vector<vector<int>> edges;
        for (int i = 1; i < n; ++i) edges.push_back({i, i + 1});
        edges.push_back({1, n});
        vector<vector<int>> e = edges;
        assert((Solution().findRedundantConnection(e) == vector<int>{1, n}));
    }
    {   // stress at the stated limit n == 1000: star plus one chord. Only union-find is run here;
        // the O(n^2) DFS variant would do ~1e6 edge visits, which is fine but pointless to repeat.
        int n = 1000;
        vector<vector<int>> edges;
        for (int i = 2; i <= n; ++i) edges.push_back({1, i});   // n-1 star edges
        edges.push_back({2, 3});                                 // the chord, last in input
        vector<vector<int>> e = edges;
        assert((Solution().findRedundantConnection(e) == vector<int>{2, 3}));
    }
    puts("redundant-connection: ok");
}
#endif
