// minimum-height-trees | LC 310 | Medium | https://leetcode.com/problems/minimum-height-trees/
// Approaches: 1) root at every node and BFS for its height. O(n^2), dies at n = 2*10^4.
//             2) peel leaves layer by layer until 1 or 2 nodes remain. O(n) <- primary
//             3) find a diameter path by two BFS passes, answer is its middle 1 or 2 nodes. O(n)
//
// The whole problem is the hint: "how many MHTs can a graph have at most?" The answer is 2, never
// 3. A root's height is its eccentricity, the distance to the farthest node, and in a tree the
// farthest node from anywhere is always a diameter endpoint. So height(v) = max distance to either
// diameter endpoint, which is minimised exactly at the centre of a diameter path. A path of L
// edges has one centre when L is even and two adjacent centres when L is odd.
//
// Peeling reaches the same centres from the outside: every leaf is a diameter endpoint candidate,
// stripping a layer shortens every diameter by 2, and the last 1 or 2 survivors are the centres.
// The stopping rule is on the count of nodes left, not on the queue being empty.
//
// n = 1 has no edges and the answer is [0]; the peel loop must not run at all in that case, which
// is why the guard is `remaining > 2` and not "while there are leaves".
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: topological leaf peeling. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if (n <= 2) {                                  // 0 or 1 edges: every node is a centre
            vector<int> all(n);
            iota(all.begin(), all.end(), 0);
            return all;
        }
        vector<vector<int>> adj(n);
        vector<int> deg(n, 0);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
            ++deg[e[0]];
            ++deg[e[1]];
        }
        vector<int> layer;
        for (int v = 0; v < n; ++v) if (deg[v] == 1) layer.push_back(v);

        int remaining = n;
        while (remaining > 2) {
            remaining -= (int)layer.size();
            vector<int> next;
            for (int v : layer) {
                deg[v] = 0;                            // retired, never re-enters
                for (int u : adj[v]) if (--deg[u] == 1) next.push_back(u);
            }
            layer.swap(next);
        }
        return layer;                                  // the 1 or 2 surviving centres
    }
};

// ===== Approach 3: centre of a diameter. Time O(n), Space O(n).
// BFS from 0 to find a farthest node a, BFS from a to find the farthest node b and the parent
// tree, walk b back to a to get the diameter path, take its middle.
class SolutionDiameter {
    static vector<int> bfs(const vector<vector<int>>& adj, int src, vector<int>& par) {
        int n = (int)adj.size();
        vector<int> dist(n, -1);
        par.assign(n, -1);
        deque<int> q{src};
        dist[src] = 0;
        while (!q.empty()) {
            int v = q.front();
            q.pop_front();
            for (int u : adj[v]) if (dist[u] < 0) { dist[u] = dist[v] + 1; par[u] = v; q.push_back(u); }
        }
        return dist;
    }
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<int> par;
        auto d0 = bfs(adj, 0, par);
        int a = (int)(max_element(d0.begin(), d0.end()) - d0.begin());
        auto da = bfs(adj, a, par);
        int b = (int)(max_element(da.begin(), da.end()) - da.begin());

        vector<int> path;                              // b back up to a, length da[b] + 1 nodes
        for (int v = b; v != -1; v = par[v]) path.push_back(v);
        int L = (int)path.size();
        if (L % 2 == 1) return {path[L / 2]};           // odd node count == even edge count
        return {path[L / 2 - 1], path[L / 2]};
    }
};

// ===== Approach 1: BFS from every root. Time O(n^2), Space O(n). Kept as the reference oracle.
class SolutionBrute {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        int best = INT_MAX;
        vector<int> res;
        for (int s = 0; s < n; ++s) {
            vector<int> dist(n, -1);
            deque<int> q{s};
            dist[s] = 0;
            int h = 0;
            while (!q.empty()) {
                int v = q.front();
                q.pop_front();
                h = max(h, dist[v]);
                for (int u : adj[v]) if (dist[u] < 0) { dist[u] = dist[v] + 1; q.push_back(u); }
            }
            if (h < best) { best = h; res = {s}; }
            else if (h == best) res.push_back(s);
        }
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> norm(vector<int> v) { sort(v.begin(), v.end()); return v; }

int main() {
    {  // the two samples; the answer is order insensitive so sort both sides
        vector<vector<int>> e1{{1, 0}, {1, 2}, {1, 3}};
        assert(norm(Solution().findMinHeightTrees(4, e1)) == (vector<int>{1}));
        assert(norm(SolutionDiameter().findMinHeightTrees(4, e1)) == (vector<int>{1}));
        vector<vector<int>> e2{{3, 0}, {3, 1}, {3, 2}, {3, 4}, {5, 4}};
        assert(norm(Solution().findMinHeightTrees(6, e2)) == (vector<int>{3, 4}));
        assert(norm(SolutionDiameter().findMinHeightTrees(6, e2)) == (vector<int>{3, 4}));
    }
    {  // n == 1: no edges at all, the peel loop must be skipped entirely
        vector<vector<int>> none;
        assert(norm(Solution().findMinHeightTrees(1, none)) == (vector<int>{0}));
        assert(norm(SolutionDiameter().findMinHeightTrees(1, none)) == (vector<int>{0}));
        assert(norm(SolutionBrute().findMinHeightTrees(1, none)) == (vector<int>{0}));
    }
    {  // n == 2: both nodes are leaves and both are centres
        vector<vector<int>> e{{0, 1}};
        assert(norm(Solution().findMinHeightTrees(2, e)) == (vector<int>{0, 1}));
        assert(norm(SolutionDiameter().findMinHeightTrees(2, e)) == (vector<int>{0, 1}));
    }
    {  // paths: odd node count gives one centre, even gives two
        for (int n = 3; n <= 12; ++n) {
            vector<vector<int>> e;
            for (int i = 0; i + 1 < n; ++i) e.push_back({i, i + 1});
            vector<int> want = n % 2 ? vector<int>{n / 2} : vector<int>{n / 2 - 1, n / 2};
            assert(norm(Solution().findMinHeightTrees(n, e)) == want);
            assert(norm(SolutionDiameter().findMinHeightTrees(n, e)) == want);
        }
    }
    {  // star: the hub is the unique centre, and every leaf is stripped in one layer
        int n = 1000;
        vector<vector<int>> e;
        for (int i = 1; i < n; ++i) e.push_back({0, i});
        assert(norm(Solution().findMinHeightTrees(n, e)) == (vector<int>{0}));
    }
    {  // random trees against the O(n^2) oracle, all three implementations
        mt19937 rng(310);
        for (int t = 0; t < 400; ++t) {
            int n = (int)(rng() % 40) + 1;
            vector<vector<int>> e;
            for (int i = 1; i < n; ++i) e.push_back({(int)(rng() % i), i});
            auto want = norm(SolutionBrute().findMinHeightTrees(n, e));
            assert(want.size() <= 2);                  // never 3 centres, whatever the shape
            assert(norm(Solution().findMinHeightTrees(n, e)) == want);
            assert(norm(SolutionDiameter().findMinHeightTrees(n, e)) == want);
        }
    }
    {  // n at the stated limit as a long path: O(n^2) would be 4*10^8 BFS steps, this is O(n)
        int n = 20000;
        vector<vector<int>> e;
        for (int i = 0; i + 1 < n; ++i) e.push_back({i, i + 1});
        assert(norm(Solution().findMinHeightTrees(n, e)) == (vector<int>{9999, 10000}));
        assert(norm(SolutionDiameter().findMinHeightTrees(n, e)) == (vector<int>{9999, 10000}));
    }
    puts("minimum-height-trees: ok");
}
#endif
