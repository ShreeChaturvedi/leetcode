// is-graph-bipartite | LC 785 | Medium | https://leetcode.com/problems/is-graph-bipartite/
// Approaches: 1) BFS 2-coloring  <- primary  2) iterative DFS 2-coloring  3) union-find
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: BFS 2-coloring. Time O(V + E), Space O(V). PRIMARY.
// Bipartite == 2-colorable == no odd cycle. Color a source 0, every neighbor the opposite
// color; a neighbor already carrying the same color closes an odd cycle, so reject.
// The graph may be disconnected (the statement never promises otherwise), so every
// uncolored vertex has to start its own BFS. That is the mistake this problem punishes.
class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, -1);
        queue<int> q;
        for (int s = 0; s < n; ++s) {
            if (color[s] != -1) continue;
            color[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int v : graph[u]) {
                    if (color[v] == -1) { color[v] = color[u] ^ 1; q.push(v); }
                    else if (color[v] == color[u]) return false;
                }
            }
        }
        return true;
    }
};

// ===== Approach 2: iterative DFS 2-coloring. Time O(V + E), Space O(V).
// Same invariant, explicit stack instead of a queue. Recursion would be fine at n <= 100
// but the iterative form is what survives a bigger graph.
class SolutionDFS {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, -1);
        vector<int> st;
        for (int s = 0; s < n; ++s) {
            if (color[s] != -1) continue;
            color[s] = 0;
            st.push_back(s);
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                for (int v : graph[u]) {
                    if (color[v] == -1) { color[v] = color[u] ^ 1; st.push_back(v); }
                    else if (color[v] == color[u]) return false;
                }
            }
        }
        return true;
    }
};

// ===== Approach 3: union-find. Time O((V + E) a(V)), Space O(V).
// No colors: for each u, union all of its neighbors together (they must share a side), and
// fail if u ever ends up in the same set as one of its own neighbors.
class SolutionUnionFind {
    vector<int> p, r;
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (r[a] < r[b]) swap(a, b);
        p[b] = a;
        if (r[a] == r[b]) ++r[a];
    }
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        p.resize(n); r.assign(n, 0);
        iota(p.begin(), p.end(), 0);
        for (int u = 0; u < n; ++u) {
            for (int v : graph[u]) {
                if (find(u) == find(v)) return false;
                unite(graph[u][0], v);
            }
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> g, bool want) {
    assert(Solution().isBipartite(g) == want);
    assert(SolutionDFS().isBipartite(g) == want);
    assert(SolutionUnionFind().isBipartite(g) == want);
}

int main() {
    // sample 1: the 4-cycle with both diagonals, contains triangles -> not bipartite
    check({{1,2,3},{0,2},{0,1,3},{0,2}}, false);
    // sample 2: plain 4-cycle -> bipartite
    check({{1,3},{0,2},{1,3},{0,2}}, true);
    // n == 1, no edges
    check({{}}, true);
    // fully disconnected: a bipartite component plus an odd cycle sitting on its own.
    // A solver that only BFSes from vertex 0 returns true here.
    check({{1},{0},{3,4},{2,4},{2,3}}, false);
    // isolated vertices only
    check({{}, {}, {}}, true);
    // odd cycle of length 5
    check({{1,4},{0,2},{1,3},{2,4},{0,3}}, false);
    // even cycle of length 6
    check({{1,5},{0,2},{1,3},{2,4},{3,5},{4,0}}, true);
    // a tree is always bipartite (no cycles at all)
    check({{1,2},{0,3,4},{0},{1},{1}}, true);
    // n at the stated limit: complete bipartite K(50,50), the dense bipartite worst case
    { int n = 100;
      vector<vector<int>> g(n);
      for (int i = 0; i < 50; ++i)
          for (int j = 50; j < 100; ++j) { g[i].push_back(j); g[j].push_back(i); }
      assert(Solution().isBipartite(g));
      assert(SolutionDFS().isBipartite(g));
      assert(SolutionUnionFind().isBipartite(g)); }
    // n at the limit, one extra edge inside a side makes it odd -> not bipartite
    { int n = 100;
      vector<vector<int>> g(n);
      for (int i = 0; i < 50; ++i)
          for (int j = 50; j < 100; ++j) { g[i].push_back(j); g[j].push_back(i); }
      g[0].push_back(1); g[1].push_back(0);
      assert(!Solution().isBipartite(g));
      assert(!SolutionDFS().isBipartite(g));
      assert(!SolutionUnionFind().isBipartite(g)); }
    puts("is-graph-bipartite: ok");
}
#endif
