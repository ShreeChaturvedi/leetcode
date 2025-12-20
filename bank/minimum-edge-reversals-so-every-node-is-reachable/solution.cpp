// minimum-edge-reversals-so-every-node-is-reachable | LC 2858 | Hard | https://leetcode.com/problems/minimum-edge-reversals-so-every-node-is-reachable/
// Approaches: 1) per-root BFS O(n^2)  2) rerooting on the undirected tree, two linear passes O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: rerooting. Time O(n), Space O(n). PRIMARY.
// Walk the tree ignoring direction, charging weight 1 to a traversal that goes against the
// arrow and 0 to one that goes with it. Since the underlying graph is a tree, the route from
// a root to every other node is forced, so answer[r] is just the total weight of the whole
// tree walked outward from r.
//   answer[0] = sum of the weights on a single walk from node 0.
// Moving the root across one edge (p, c) flips exactly that edge's contribution and nothing
// else: if p -> c was already pointing down (weight 0 from p), rooting at c now needs it
// reversed, so +1; if it pointed up (weight 1 from p), that reversal is no longer needed, -1.
//   answer[c] = answer[p] + (w == 0 ? 1 : -1)
// n <= 1e5, so the O(n^2) per-root version is ~1e10 edge visits. Rerooting is required, not
// a nicety. Both passes are iterative: a path-shaped tree of 1e5 nodes recurses 1e5 deep.
class Solution {
public:
    vector<int> minEdgeReversals(int n, vector<vector<int>>& edges) {
        vector<vector<pair<int, int>>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back({e[1], 0});   // with the arrow, free
            adj[e[1]].push_back({e[0], 1});   // against the arrow, costs a reversal
        }
        vector<int> order, parent(n, -1), pcost(n, 0);
        order.reserve(n);
        vector<char> seen(n, 0);
        order.push_back(0);
        seen[0] = 1;
        int total = 0;
        for (size_t i = 0; i < order.size(); ++i) {
            int u = order[i];
            for (auto [v, w] : adj[u])
                if (!seen[v]) {
                    seen[v] = 1;
                    parent[v] = u;
                    pcost[v] = w;
                    total += w;
                    order.push_back(v);
                }
        }
        vector<int> ans(n);
        ans[0] = total;
        for (size_t i = 1; i < order.size(); ++i) {
            int u = order[i];
            ans[u] = ans[parent[u]] + (pcost[u] == 0 ? 1 : -1);
        }
        return ans;
    }
};

// ===== Approach 1: one BFS per root. Time O(n^2), Space O(n). Too slow at n = 1e5, kept as
// the definition of the answer and as the oracle the stress test checks the rerooting against.
class SolutionBrute {
public:
    vector<int> minEdgeReversals(int n, vector<vector<int>>& edges) {
        vector<vector<pair<int, int>>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back({e[1], 0});
            adj[e[1]].push_back({e[0], 1});
        }
        vector<int> ans(n);
        for (int r = 0; r < n; ++r) {
            vector<char> seen(n, 0);
            vector<int> q{r};
            seen[r] = 1;
            int cost = 0;
            for (size_t i = 0; i < q.size(); ++i)
                for (auto [v, w] : adj[q[i]])
                    if (!seen[v]) { seen[v] = 1; cost += w; q.push_back(v); }
            ans[r] = cost;
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
// Random tree on n nodes with each edge given a random direction.
static vector<vector<int>> randomTree(int n, mt19937& rng, bool path) {
    vector<vector<int>> edges;
    for (int v = 1; v < n; ++v) {
        int p = path ? v - 1 : (int)(rng() % v);
        if (rng() & 1) edges.push_back({p, v});
        else edges.push_back({v, p});
    }
    return edges;
}

int main() {
    {   // sample 1
        vector<vector<int>> e{{2, 0}, {2, 1}, {1, 3}};
        assert((Solution().minEdgeReversals(4, e) == vector<int>{1, 1, 0, 2}));
        assert((SolutionBrute().minEdgeReversals(4, e) == vector<int>{1, 1, 0, 2}));
    }
    {   // sample 2
        vector<vector<int>> e{{1, 2}, {2, 0}};
        assert((Solution().minEdgeReversals(3, e) == vector<int>{2, 0, 1}));
    }
    {   // n = 2, the stated minimum: one node is already a root, the other costs 1
        vector<vector<int>> e{{0, 1}};
        assert((Solution().minEdgeReversals(2, e) == vector<int>{0, 1}));
        vector<vector<int>> f{{1, 0}};
        assert((Solution().minEdgeReversals(2, f) == vector<int>{1, 0}));
    }
    {   // star out of 0: node 0 is already a root; a leaf only reverses its own edge, the
        // other n-2 edges are then traversed with the arrow, so every leaf costs exactly 1
        int n = 6;
        vector<vector<int>> e;
        for (int v = 1; v < n; ++v) e.push_back({0, v});
        vector<int> got = Solution().minEdgeReversals(n, e);
        assert(got[0] == 0);
        for (int v = 1; v < n; ++v) assert(got[v] == 1);
        assert(got == SolutionBrute().minEdgeReversals(n, e));
    }
    {   // path with every edge pointing forward: answer[i] == i
        int n = 200;
        vector<vector<int>> e;
        for (int v = 1; v < n; ++v) e.push_back({v - 1, v});
        vector<int> got = Solution().minEdgeReversals(n, e);
        for (int i = 0; i < n; ++i) assert(got[i] == i);
    }
    {   // stress: rerooting must equal the per-root BFS on random trees, bushy and path shaped
        mt19937 rng(858);
        for (int t = 0; t < 300; ++t) {
            int n = 2 + (int)(rng() % 40);
            auto e = randomTree(n, rng, t % 3 == 0);
            assert(Solution().minEdgeReversals(n, e) == SolutionBrute().minEdgeReversals(n, e));
        }
    }
    {   // scale: n at the stated limit, shaped as a path so a recursive DFS would blow the stack
        int n = 100000;
        mt19937 rng(2858);
        auto e = randomTree(n, rng, true);
        vector<int> got = Solution().minEdgeReversals(n, e);
        assert((int)got.size() == n);
        // adjacent roots on a path differ by exactly one edge flip
        for (int i = 1; i < n; ++i) assert(abs(got[i] - got[i - 1]) == 1);
        assert(*min_element(got.begin(), got.end()) >= 0);
    }
    puts("minimum-edge-reversals-so-every-node-is-reachable: ok");
}
#endif
