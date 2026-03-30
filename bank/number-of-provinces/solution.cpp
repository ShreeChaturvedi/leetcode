// number-of-provinces | LC 547 | Medium | https://leetcode.com/problems/number-of-provinces/
// Approaches: 1) DFS over the adjacency matrix O(n^2) <- primary  2) union-find O(n^2 a(n))  3) iterative BFS
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count connected components with DFS. Time O(n^2), Space O(n). PRIMARY.
// The matrix IS the adjacency structure, so there is nothing to build. Every cell is touched exactly
// once across the whole run (a city is expanded only on the visit that first reaches it), which is
// where the O(n^2) comes from, not O(n^2) per component.
//
// The count is "how many times did an outer-loop city start a fresh DFS", i.e. the number of
// connected components. isConnected[i][i] == 1 is guaranteed but irrelevant: a self-loop cannot merge
// components, and the `seen` check absorbs it.
//
// The statement's "directly or indirectly connected" is exactly transitive closure, and the matrix is
// guaranteed symmetric, so this is an undirected graph and plain component counting is correct. If
// the matrix were NOT symmetric this would be wrong (you would need strongly connected components).
//
// n <= 200, so the matrix is at most 40000 entries and recursion depth is at most 200: no stack risk.
class Solution {
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<char> seen(n, 0);
        int provinces = 0;
        // Explicit stack rather than recursion so the depth bound is not an assumption.
        vector<int> stk;
        for (int s = 0; s < n; ++s) {
            if (seen[s]) continue;
            ++provinces;                                    // s starts a component nobody reached
            seen[s] = 1;
            stk.push_back(s);
            while (!stk.empty()) {
                int u = stk.back();
                stk.pop_back();
                for (int v = 0; v < n; ++v)
                    if (isConnected[u][v] && !seen[v]) {
                        seen[v] = 1;                        // mark on push, not on pop, or a city can
                        stk.push_back(v);                   // be queued twice
                    }
            }
        }
        return provinces;
    }
};

// ===== Approach 2: union-find. Time O(n^2 a(n)), Space O(n). Kept because it is the version that
// survives the natural follow-up (edges arriving one at a time, answer queried after each), which DFS
// cannot do without re-running from scratch.
// Only j > i is scanned: the matrix is symmetric so the lower triangle is redundant, and the diagonal
// is a self-loop that unite() would no-op on anyway.
class SolutionDSU {
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<int> par(n), sz(n, 1);
        iota(par.begin(), par.end(), 0);
        function<int(int)> find = [&](int x) {
            while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }   // path halving
            return x;
        };
        int comps = n;                                      // every merge that does work drops this by 1
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) {
                if (!isConnected[i][j]) continue;
                int a = find(i), b = find(j);
                if (a == b) continue;
                if (sz[a] < sz[b]) swap(a, b);              // union by size
                par[b] = a;
                sz[a] += sz[b];
                --comps;
            }
        return comps;
    }
};

// ===== Approach 3: BFS. Time O(n^2), Space O(n). Same shape as approach 1 with a queue; kept only
// because it is the version people are asked to write when "no recursion" is added to the prompt.
class SolutionBFS {
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();
        vector<char> seen(n, 0);
        int provinces = 0;
        queue<int> q;
        for (int s = 0; s < n; ++s) {
            if (seen[s]) continue;
            ++provinces;
            seen[s] = 1;
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int v = 0; v < n; ++v)
                    if (isConnected[u][v] && !seen[v]) { seen[v] = 1; q.push(v); }
            }
        }
        return provinces;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> m, int want) {
    vector<vector<int>> a = m, b = m, c = m;
    assert(Solution().findCircleNum(a) == want);
    assert(SolutionDSU().findCircleNum(b) == want);
    assert(SolutionBFS().findCircleNum(c) == want);
}
int main() {
    check({{1, 1, 0}, {1, 1, 0}, {0, 0, 1}}, 2);            // sample 1
    check({{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, 3);            // sample 2
    check({{1}}, 1);                                        // n == 1, the stated minimum
    check({{1, 1}, {1, 1}}, 1);                             // both cities in one province
    check({{1, 0}, {0, 1}}, 2);                             // no edges at all
    check({{1, 0, 1}, {0, 1, 0}, {1, 0, 1}}, 2);            // the edge is 0-2, not adjacent indices
    // Transitivity: 0-1 and 1-2 are the only edges, yet 0 and 2 share a province.
    check({{1, 1, 0}, {1, 1, 1}, {0, 1, 1}}, 1);
    // A chain of 5. A "count the 1s off the diagonal" style shortcut gets 4 here, not 1.
    check({{1, 1, 0, 0, 0},
           {1, 1, 1, 0, 0},
           {0, 1, 1, 1, 0},
           {0, 0, 1, 1, 1},
           {0, 0, 0, 1, 1}}, 1);
    // Two separate triangles plus an isolated city.
    check({{1, 1, 1, 0, 0, 0, 0},
           {1, 1, 1, 0, 0, 0, 0},
           {1, 1, 1, 0, 0, 0, 0},
           {0, 0, 0, 1, 1, 1, 0},
           {0, 0, 0, 1, 1, 1, 0},
           {0, 0, 0, 1, 1, 1, 0},
           {0, 0, 0, 0, 0, 0, 1}}, 3);
    {                                                       // n at the stated limit, fully connected
        int n = 200;
        vector<vector<int>> full(n, vector<int>(n, 1));
        check(full, 1);
        vector<vector<int>> diag(n, vector<int>(n, 0));     // ... and fully disconnected
        for (int i = 0; i < n; ++i) diag[i][i] = 1;
        check(diag, n);
        vector<vector<int>> pairs = diag;                   // 100 disjoint pairs
        for (int i = 0; i + 1 < n; i += 2) pairs[i][i + 1] = pairs[i + 1][i] = 1;
        check(pairs, n / 2);
        vector<vector<int>> path = diag;                    // one long path, worst DFS depth
        for (int i = 0; i + 1 < n; ++i) path[i][i + 1] = path[i + 1][i] = 1;
        check(path, 1);
    }
    for (int t = 0; t < 500; ++t) {                         // randomised agreement between approaches
        mt19937 rng(9001 + t);
        int n = (int)(rng() % 12) + 1;
        vector<vector<int>> m(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i) m[i][i] = 1;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (rng() % 5 == 0) m[i][j] = m[j][i] = 1;  // sparse, so components actually vary
        vector<vector<int>> a = m, b = m, c = m;
        int want = Solution().findCircleNum(a);
        assert(SolutionDSU().findCircleNum(b) == want);
        assert(SolutionBFS().findCircleNum(c) == want);
    }
    puts("number-of-provinces: ok");
}
#endif
