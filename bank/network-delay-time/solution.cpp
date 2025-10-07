// network-delay-time | LC 743 | Medium | https://leetcode.com/problems/network-delay-time/
// Approaches: 1) Bellman-Ford O(V*E)  2) Dijkstra with a binary heap O(E log V) <- primary
// The answer is max over all dist[i], i.e. the eccentricity of k, or -1 if any node is unreachable.
// Constraints: 1 <= k <= n <= 100, 1 <= times.length <= 6000, 0 <= w <= 100. Weights are non-negative,
// which is exactly the precondition Dijkstra needs. Directed edges, possible duplicates, no self loops.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: Dijkstra, lazy deletion heap. Time O(E log V), Space O(V + E). PRIMARY.
// No decrease-key: push a new (dist, node) each time it improves and skip stale pops with `d > dist[u]`.
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> g(n + 1);          // 1-indexed: u -> (v, w)
        for (auto& t : times) g[t[0]].push_back({t[1], t[2]});

        const int INF = INT_MAX;
        vector<int> dist(n + 1, INF);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;   // (dist, node), min-heap
        dist[k] = 0;
        pq.push({0, k});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;                    // stale entry
            for (auto& [v, w] : g[u])
                if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
        }

        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (dist[i] == INF) return -1;                // some node never gets the signal
            ans = max(ans, dist[i]);
        }
        return ans;
    }
};

// ===== Approach 1: Bellman-Ford. Time O(V*E), Space O(V). Simpler, and the one that survives negative weights.
// n-1 relaxation rounds suffice because a shortest path has at most n-1 edges. Break early when a round
// changes nothing.
class SolutionBellmanFord {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        const int INF = INT_MAX;
        vector<int> dist(n + 1, INF);
        dist[k] = 0;
        for (int round = 0; round < n - 1; ++round) {
            bool changed = false;
            for (auto& t : times) {
                int u = t[0], v = t[1], w = t[2];
                if (dist[u] != INF && dist[u] + w < dist[v]) { dist[v] = dist[u] + w; changed = true; }
            }
            if (!changed) break;
        }
        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (dist[i] == INF) return -1;
            ans = max(ans, dist[i]);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> times, int n, int k, int want) {
    assert(Solution().networkDelayTime(times, n, k) == want);
    assert(SolutionBellmanFord().networkDelayTime(times, n, k) == want);
}
int main() {
    check({{2,1,1},{2,3,1},{3,4,1}}, 4, 2, 2);      // sample 1
    check({{1,2,1}}, 2, 1, 1);                      // sample 2
    check({{1,2,1}}, 2, 2, -1);                     // sample 3: edges are directed, node 1 is unreachable
    check({}, 1, 1, 0);                             // single node, no edges: source reaches itself at time 0
    check({{1,2,0}}, 2, 1, 0);                      // zero weight is legal, and 0 must not read as "unset"
    check({{1,2,5},{1,2,2}}, 2, 1, 2);              // duplicate edges, the cheaper one wins
    check({{1,2,9},{1,3,2},{3,2,1}}, 3, 1, 3);      // the two-hop detour beats the direct edge
    check({{1,2,1},{2,3,1}}, 3, 3, -1);             // reachable set is a strict subset
    {   // a 100-node path, the stated node limit, with a decoy long direct edge from the source
        int n = 100;
        vector<vector<int>> times;
        for (int i = 1; i < n; ++i) times.push_back({i, i + 1, 1});
        times.push_back({1, n, 100});
        check(times, n, 1, n - 1);                  // the path of 99 unit edges beats the 100-cost shortcut
    }
    {   // dense: 100 nodes, ~6000 edges (the stated limit). Every node j is one hop from node 1 at cost
        // 100, but the unit-cost chain 1->2->...->j is cheaper, so the answer is n-1.
        int n = 100;
        vector<vector<int>> times;
        for (int i = 1; i < n; ++i) times.push_back({i, i + 1, 1});
        for (int u = 1; u <= n && (int)times.size() < 6000; ++u)
            for (int v = 1; v <= n && (int)times.size() < 6000; ++v)
                if (u != v) times.push_back({u, v, 100});
        assert(times.size() <= 6000);
        check(times, n, 1, n - 1);
    }
    puts("network-delay-time: ok");
}
#endif
