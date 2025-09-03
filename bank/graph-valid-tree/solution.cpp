// graph-valid-tree | LC 261 | Medium | https://leetcode.com/problems/graph-valid-tree/
// PREMIUM: the statement is locked behind LeetCode Premium (the GraphQL content field comes back
// empty), so this is reconstructed from the NeetCode version. Signature and semantics per that:
//   bool validTree(int n, vector<vector<int>>& edges)
//   n nodes labelled 0..n-1, edges[i] = [a, b] is one UNDIRECTED edge. Return true iff the graph
//   is a valid tree: connected and acyclic. Bounds: 1 <= n <= 2000, 0 <= edges.length <= 5000,
//   no self-loops, no duplicate edges.
// Approaches: 1) union-find O(E a(n))  <- primary  2) BFS reachability count
// The counting shortcut: a graph on n nodes is a tree iff it has exactly n-1 edges AND is acyclic.
// Either half alone is not enough (a triangle plus an isolated node has n-1 edges and is not a tree;
// a forest of two paths is acyclic and is not a tree).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: union-find. Time O(E a(n)), Space O(n). PRIMARY.
// Reject the moment an edge joins two nodes already in the same set (that edge closes a cycle).
// Survive all E edges with E == n-1 and the result is connected for free: n-1 successful unions
// collapse n singletons into exactly one set.
class Solution {
    vector<int> p, sz;
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        if ((int)edges.size() != n - 1) return false;     // too few -> disconnected, too many -> cycle
        p.resize(n); sz.assign(n, 1);
        iota(p.begin(), p.end(), 0);
        for (auto& e : edges) {
            int a = find(e[0]), b = find(e[1]);
            if (a == b) return false;                     // both ends already connected: cycle
            if (sz[a] < sz[b]) swap(a, b);
            p[b] = a; sz[a] += sz[b];
        }
        return true;
    }
};

// ===== Approach 2: BFS from node 0, count what you reach. Time O(n+E), Space O(n+E).
// With the edge count already pinned at n-1, "acyclic" and "connected" are the same claim, so one
// traversal settles it. This is the version to write when you do not want to code union-find.
class SolutionBFS {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        if ((int)edges.size() != n - 1) return false;
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<char> seen(n, 0);
        queue<int> q;
        q.push(0); seen[0] = 1;
        int reached = 0;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            ++reached;
            for (int w : adj[v])
                if (!seen[w]) { seen[w] = 1; q.push(w); }
        }
        return reached == n;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, vector<vector<int>> edges, bool want) {
    assert(Solution().validTree(n, edges) == want);
    assert(SolutionBFS().validTree(n, edges) == want);
}
int main() {
    check(5, {{0, 1}, {0, 2}, {0, 3}, {1, 4}}, true);              // sample 1, a star with a tail
    check(5, {{0, 1}, {1, 2}, {2, 3}, {1, 3}, {1, 4}}, false);     // sample 2, cycle 1-2-3-1
    check(1, {}, true);                                            // single node, zero edges
    check(2, {}, false);                                           // two nodes, disconnected
    check(4, {{0, 1}, {2, 3}, {1, 2}}, true);                      // edges out of order, still a path
    check(4, {{0, 1}, {2, 3}, {0, 2}, {1, 3}}, false);             // n edges: a 4-cycle
    check(4, {{0, 1}, {1, 2}, {0, 2}}, false);                     // triangle + isolated node 3.
                                                                   // n-1 edges but neither connected
                                                                   // nor acyclic: the case that kills
                                                                   // a bare edge-count check
    {                                                              // stress: 2000-node path is a tree
        int n = 2000;
        vector<vector<int>> e;
        for (int i = 1; i < n; ++i) e.push_back({i - 1, i});
        check(n, e, true);
        e.back() = {0, 1};                                         // repeat edge {0,1} instead of the
        check(n, e, false);                                        // last one: node 1999 is now
                                                                   // unreachable. The judge promises no
                                                                   // repeated edges; both approaches
                                                                   // handle it anyway.
    }
    puts("graph-valid-tree: ok");
}
#endif
