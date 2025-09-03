// number-of-connected-components-in-an-undirected-graph | LC 323 | Medium
// https://leetcode.com/problems/number-of-connected-components-in-an-undirected-graph/
// PREMIUM: the statement is locked behind LeetCode Premium (the GraphQL content field comes back
// empty), so this is reconstructed from the NeetCode version. Signature and semantics per that:
//   int countComponents(int n, vector<vector<int>>& edges)
//   n nodes labelled 0..n-1, edges[i] = [a, b] is one UNDIRECTED edge. Return the number of
//   connected components. Bounds: 1 <= n <= 2000, 1 <= edges.length <= 5000, no self-loops,
//   no duplicate edges. Isolated nodes each count as their own component.
// Approaches: 1) union-find O(E a(n))  <- primary  2) DFS over an adjacency list
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: union-find. Time O(E a(n)), Space O(n). PRIMARY.
// Start at n components and decrement on each union that actually merges two different sets.
// An edge inside a component changes nothing, which is why the merge has to report success.
// Prefer this when edges arrive as a stream, or when the follow-up asks for the count after each
// edge; the DFS version has to rebuild the graph every time.
class Solution {
    vector<int> p, sz;
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
public:
    int countComponents(int n, vector<vector<int>>& edges) {
        p.resize(n); sz.assign(n, 1);
        iota(p.begin(), p.end(), 0);
        int components = n;
        for (auto& e : edges) {
            int a = find(e[0]), b = find(e[1]);
            if (a == b) continue;                         // already together, no merge
            if (sz[a] < sz[b]) swap(a, b);                // union by size keeps find near O(1)
            p[b] = a; sz[a] += sz[b];
            --components;
        }
        return components;
    }
};

// ===== Approach 2: iterative DFS. Time O(n+E), Space O(n+E).
// One traversal per unvisited node; the number of traversals started is the answer. Iterative
// because a 2000-node path would otherwise recurse 2000 deep.
class SolutionDFS {
public:
    int countComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<char> seen(n, 0);
        int components = 0;
        vector<int> st;
        for (int s = 0; s < n; ++s) {
            if (seen[s]) continue;
            ++components;
            seen[s] = 1;
            st.push_back(s);
            while (!st.empty()) {
                int v = st.back(); st.pop_back();
                for (int w : adj[v])
                    if (!seen[w]) { seen[w] = 1; st.push_back(w); }
            }
        }
        return components;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, vector<vector<int>> edges, int want) {
    assert(Solution().countComponents(n, edges) == want);
    assert(SolutionDFS().countComponents(n, edges) == want);
}
int main() {
    check(5, {{0, 1}, {1, 2}, {3, 4}}, 2);                     // sample 1
    check(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}}, 1);             // sample 2, one path
    check(1, {}, 1);                                           // lone node is still a component
    check(4, {}, 4);                                           // no edges: n components
    check(3, {{0, 1}, {1, 2}, {0, 2}}, 1);                     // triangle: the third edge merges
                                                               // nothing, so the naive "n - edges"
                                                               // formula answers 0 and is wrong
    check(6, {{0, 1}, {1, 2}, {0, 2}, {3, 4}}, 3);             // triangle + edge + isolated node 5
    {                                                          // stress: 2000 nodes, 1000 disjoint
        int n = 2000;                                          // pairs -> 1000 components
        vector<vector<int>> e;
        for (int i = 0; i < n; i += 2) e.push_back({i, i + 1});
        check(n, e, 1000);
    }
    {                                                          // stress: 2000-node path, 1 component
        int n = 2000;
        vector<vector<int>> e;
        for (int i = 1; i < n; ++i) e.push_back({i - 1, i});
        check(n, e, 1);
    }
    puts("number-of-connected-components-in-an-undirected-graph: ok");
}
#endif
