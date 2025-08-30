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
