// find-eventual-safe-states | LC 802 | Medium | https://leetcode.com/problems/find-eventual-safe-states/
// Approaches: 1) tri-color DFS, "safe iff no successor is unsafe"  <- primary
//             2) Kahn on the reversed graph, peel from the terminal nodes inward
//             3) the "any path reaches a terminal" misreading, kept as the counterexample
//
// Restate the definition before writing code: a node is safe iff EVERY path out of it ends at a
// terminal node. Equivalently, safe iff the node cannot reach a cycle. Two misreadings to kill:
//   - "safe iff SOME path reaches a terminal". Sample 1 already kills it: node 0 has the path
//     0 -> 2 -> 5 into a terminal, but also 0 -> 1 -> 3 -> 0, so 0 is not safe.
//   - "safe iff the node is not itself ON a cycle". Sample 2 already kills it: node 2 lies on no
//     cycle, but 2 -> 3 -> 0 -> 3 loops forever, so 2 is not safe.
// Neither needs an invented separating input; SolutionAnyPathWRONG below pins the first one on the
// sample that separates it.
//
// n <= 10^4 and at most 4 * 10^4 edges, so O(V + E) either way. The DFS recursion can go 10^4 deep on
// a path graph, which is fine in C++ but is the reason approach 2 exists.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: tri-color DFS with memoized colors. Time O(V + E), Space O(V). PRIMARY.
// color: 0 unvisited, 1 on the current DFS stack, 2 proven safe, 3 proven unsafe.
// Meeting a color-1 node means we closed a cycle, so that node is unsafe, and unsafety propagates
// back up the stack: every frame that sees a false from a successor marks itself 3 and returns false.
// The colors double as the memo, so each edge is walked once.
class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<char> color(n, 0);
        vector<int> out;
        for (int i = 0; i < n; ++i)
            if (safe(i, graph, color)) out.push_back(i);
        return out;   // ascending because i ascends; no sort needed
    }
private:
    bool safe(int u, vector<vector<int>>& g, vector<char>& color) {
        if (color[u] == 2) return true;
        if (color[u] == 1 || color[u] == 3) return false;   // on the stack -> cycle, or already unsafe
        color[u] = 1;
        for (int v : g[u])
            if (!safe(v, g, color)) { color[u] = 3; return false; }
        color[u] = 2;
        return true;
    }
};

// ===== Approach 2: reverse graph + Kahn. Time O(V + E), Space O(V + E). Iterative, no stack depth.
// Reverse every edge and treat the ORIGINAL outdegree as the indegree of the reversed graph. A node
// with outdegree 0 is terminal, hence safe; deleting a safe node decrements the outdegree of each of
// its predecessors, and a predecessor whose outdegree hits 0 has had all of its successors proven
// safe, which is exactly the definition. Whatever never reaches outdegree 0 sits on or feeds a cycle.
class SolutionTopo {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<vector<int>> rev(n);
        vector<int> outdeg(n);
        queue<int> q;
        for (int u = 0; u < n; ++u) {
            outdeg[u] = graph[u].size();
            for (int v : graph[u]) rev[v].push_back(u);
            if (outdeg[u] == 0) q.push(u);
        }
        vector<char> safe(n, 0);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            safe[u] = 1;
            for (int p : rev[u])
                if (--outdeg[p] == 0) q.push(p);
        }
        vector<int> out;
        for (int i = 0; i < n; ++i)
            if (safe[i]) out.push_back(i);
        return out;
    }
};

// ===== WRONG: "safe iff some path reaches a terminal node". Kept to be run against sample 1.
// A self-loop still counts as unsafe here, so this is not obviously broken; it fails only because
// "every path" and "some path" differ exactly at nodes that branch into both a terminal and a cycle.
class SolutionAnyPathWRONG {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<char> color(n, 0);
        vector<int> out;
        for (int i = 0; i < n; ++i)
            if (reaches(i, graph, color)) out.push_back(i);
        return out;
    }
private:
    bool reaches(int u, vector<vector<int>>& g, vector<char>& color) {
        if (color[u] == 2) return true;
        if (color[u] == 1 || color[u] == 3) return false;
        color[u] = 1;
        if (g[u].empty()) { color[u] = 2; return true; }
        for (int v : g[u])
            if (reaches(v, g, color)) { color[u] = 2; return true; }
        color[u] = 3;
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> graph, vector<int> want) {
    { auto g = graph; assert(Solution().eventualSafeNodes(g) == want); }
    { auto g = graph; assert(SolutionTopo().eventualSafeNodes(g) == want); }
}
int main() {
    check({{1, 2}, {2, 3}, {5}, {0}, {5}, {}, {}}, {2, 4, 5, 6});   // sample 1
    check({{1, 2, 3, 4}, {1, 2}, {3, 4}, {0, 4}, {}}, {4});         // sample 2

    // The "some path reaches a terminal" misreading, separated by sample 1: node 0 reaches terminal
    // 5 via 0 -> 2 -> 5, but 0 -> 1 -> 3 -> 0 is a cycle, so 0 is not safe.
    {
        vector<vector<int>> g{{1, 2}, {2, 3}, {5}, {0}, {5}, {}, {}};
        assert((SolutionAnyPathWRONG().eventualSafeNodes(g) == vector<int>{0, 1, 2, 3, 4, 5, 6}));
    }

    check({{1}, {}}, {0, 1});          // one edge into a terminal, the minimum legal edge count
    check({{0}}, {});                  // a bare self-loop: the statement says these exist
    check({{1}, {0}}, {});             // 2-cycle
    check({{1}, {2}, {}}, {0, 1, 2});  // path graph, everything safe
    check({{0}, {0}}, {});             // node 1 is not on a cycle but feeds one, so it is unsafe
    check({{1, 2}, {}, {1}}, {0, 1, 2});   // diamond into a terminal, both branches safe

    {   // 10^4-node path: every node safe, and 10^4 frames deep in the DFS
        int n = 10000;
        vector<vector<int>> g(n);
        for (int i = 0; i + 1 < n; ++i) g[i] = {i + 1};
        vector<int> want(n);
        iota(want.begin(), want.end(), 0);
        auto a = g;
        assert(Solution().eventualSafeNodes(a) == want);
        a = g;
        assert(SolutionTopo().eventualSafeNodes(a) == want);
    }
    {   // same path but the tail loops back to the head: one giant cycle, nothing safe
        int n = 10000;
        vector<vector<int>> g(n);
        for (int i = 0; i + 1 < n; ++i) g[i] = {i + 1};
        g[n - 1] = {0};
        auto a = g;
        assert(Solution().eventualSafeNodes(a).empty());
        a = g;
        assert(SolutionTopo().eventualSafeNodes(a).empty());
    }
    {   // random cross-check of the two accepted approaches
        mt19937 rng(802);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + rng() % 9;
            vector<vector<int>> g(n);
            for (int u = 0; u < n; ++u) {
                set<int> s;
                int deg = rng() % 4;
                for (int e = 0; e < deg; ++e) s.insert(rng() % n);
                g[u] = vector<int>(s.begin(), s.end());   // strictly increasing, as promised
            }
            auto a = g, b = g;
            assert(Solution().eventualSafeNodes(a) == SolutionTopo().eventualSafeNodes(b));
        }
    }
    puts("find-eventual-safe-states: ok");
}
#endif
