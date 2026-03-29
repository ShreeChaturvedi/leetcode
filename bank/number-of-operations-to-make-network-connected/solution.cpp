// number-of-operations-to-make-network-connected | LC 1319 | Medium |
// https://leetcode.com/problems/number-of-operations-to-make-network-connected/
// Approaches: 1) union-find, count components, O(m a(n))  <- primary
//             2) iterative DFS over adjacency lists, O(n + m)
//
// Two facts and the problem is over:
//   * n computers need at least n-1 cables to be connected at all, so connections.size() < n-1 is -1.
//     That is the only impossible case; nothing about how the existing cables are arranged can make
//     it worse.
//   * Otherwise the answer is (number of connected components) - 1. Each move takes a cable that is
//     currently redundant (inside a component that has a cycle) and uses it to join two components.
//
// Why the count check is enough, and not a separate "do I have enough SPARE cables" check: a graph
// with c components and m edges has at least m - (n - c) redundant edges, so m >= n-1 already implies
// spare >= c-1. The two conditions are the same condition, which is why the one-line size test works.
//
// Implementation trap: a recursive DFS blows the stack on a 10^5-node chain, which the constraints
// allow (10^5 nodes and up to 10^5 edges). The DFS variant here is iterative for that reason; the
// union-find one never recurses, path compression by halving inside the find loop.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: union-find. Time O(n + m a(n)), Space O(n). PRIMARY.
class Solution {
    vector<int> parent, sz;

    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];  // path halving
        return x;
    }

public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        if ((int)connections.size() < n - 1) return -1;  // not enough cable to span n computers
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
        int components = n;
        for (const auto& e : connections) {
            int a = find(e[0]), b = find(e[1]);
            if (a == b) continue;  // the cable is redundant, it will be reused
            if (sz[a] < sz[b]) swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];
            --components;
        }
        return components - 1;
    }
};

// ===== Approach 2: iterative DFS over an adjacency list. Time O(n + m), Space O(n + m).
// Same count, arrived at by traversal instead of by merging. Iterative on purpose: a chain of 10^5
// computers is a legal input and recursion dies on it.
class SolutionDFS {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        if ((int)connections.size() < n - 1) return -1;
        vector<vector<int>> adj(n);
        for (const auto& e : connections) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        vector<char> seen(n, 0);
        int components = 0;
        vector<int> stack;
        for (int s = 0; s < n; ++s) {
            if (seen[s]) continue;
            ++components;
            stack.push_back(s);
            seen[s] = 1;
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                for (int v : adj[u])
                    if (!seen[v]) {
                        seen[v] = 1;
                        stack.push_back(v);
                    }
            }
        }
        return components - 1;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
void check(int n, vector<vector<int>> connections, int want) {
    auto a = connections, b = connections;
    assert(Solution().makeConnected(n, a) == want);
    assert(SolutionDFS().makeConnected(n, b) == want);
}
}  // namespace

int main() {
    check(4, {{0, 1}, {0, 2}, {1, 2}}, 1);                            // sample 1
    check(6, {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}}, 2);            // sample 2
    check(6, {{0, 1}, {0, 2}, {0, 3}, {1, 2}}, -1);                   // sample 3: 4 cables, 6 nodes

    check(1, {}, 0);                     // one computer, nothing to do
    check(2, {{0, 1}}, 0);               // already connected, no spare cable needed
    check(2, {}, -1);                    // one cable short
    check(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}}, 0);  // a spanning chain, exactly n-1 cables

    // exactly n-1 cables with one wasted on a triangle: two components, so one move, and the spare
    // cable to make it is exactly the triangle's third edge
    check(5, {{0, 1}, {1, 2}, {2, 0}, {3, 4}}, 1);
    check(6, {{0, 1}, {1, 2}, {2, 0}, {3, 4}, {4, 5}}, 1);
    check(5, {{0, 1}, {1, 2}, {2, 0}, {3, 4}, {0, 3}}, 0);  // the extra cable already ties both halves

    // two triangles and a pendant: 7 cables for 7 computers, two components
    check(7, {{0, 1}, {1, 2}, {2, 0}, {3, 4}, {4, 5}, {5, 3}, {6, 0}}, 1);

    // no cables at all between n computers is the extreme -1
    check(10, {}, -1);

    // randomised cross-check of the two approaches against each other on random graphs
    {
        mt19937 rng(1319);
        for (int t = 0; t < 2000; ++t) {
            int n = 1 + (int)(rng() % 9);
            set<pair<int, int>> edges;
            int tries = (int)(rng() % 12);
            for (int e = 0; e < tries && n > 1; ++e) {
                int a = (int)(rng() % n), b = (int)(rng() % n);
                if (a == b) continue;
                edges.insert({min(a, b), max(a, b)});  // no repeated connections, no self loops
            }
            vector<vector<int>> conn;
            for (auto& [a, b] : edges) conn.push_back({a, b});
            auto c1 = conn, c2 = conn;
            int r1 = Solution().makeConnected(n, c1);
            int r2 = SolutionDFS().makeConnected(n, c2);
            assert(r1 == r2);
        }
    }

    // n at the stated limit as one long chain: n-1 cables, already connected, and the recursive DFS
    // that this file deliberately avoids would overflow here
    {
        int n = 100000;
        vector<vector<int>> conn;
        conn.reserve(n - 1);
        for (int i = 0; i + 1 < n; ++i) conn.push_back({i, i + 1});
        auto a = conn, b = conn;
        assert(Solution().makeConnected(n, a) == 0);
        assert(SolutionDFS().makeConnected(n, b) == 0);
    }
    {  // n at the limit, 50000 disjoint pairs: 50000 cables, 50000 components, one short of n-1
        int n = 100000;
        vector<vector<int>> conn;
        for (int i = 0; i + 1 < n; i += 2) conn.push_back({i, i + 1});
        auto a = conn, b = conn;
        assert(Solution().makeConnected(n, a) == -1);
        assert(SolutionDFS().makeConnected(n, b) == -1);
    }
    {  // n at the limit: a chain over the first half plus redundant shortcuts inside it, exactly n-1
        // cables in total, with the whole second half isolated. Every spare cable gets used.
        int n = 100000, half = n / 2;
        vector<vector<int>> conn;
        for (int i = 0; i + 1 < half; ++i) conn.push_back({i, i + 1});
        for (int step = 2; (int)conn.size() < n - 1; ++step)
            for (int i = 0; i + step < half && (int)conn.size() < n - 1; ++i)
                conn.push_back({i, i + step});  // distinct pairs, no repeats
        assert((int)conn.size() == n - 1);
        auto a = conn, b = conn;
        int want = n / 2;  // one big component plus 50000 singletons, minus 1
        assert(Solution().makeConnected(n, a) == want);
        assert(SolutionDFS().makeConnected(n, b) == want);
    }

    puts("number-of-operations-to-make-network-connected: ok");
}
#endif
