// minimum-cost-to-buy-apples-ii | LC 3928 | Hard | https://leetcode.com/problems/minimum-cost-to-buy-apples-ii/
// Approaches: 1) two-layer graph (empty layer -> buy edge -> loaded layer), one Dijkstra per shop <- primary
// Constraints: n <= 1000, roads <= 2000, prices and cost up to 1e9, 1 <= tax <= 100, no repeated edges.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Dijkstra on a 2n-node layered graph, once per shop. Time O(n * m log n), Space O(n + m). PRIMARY.
// What the statement actually asks for:
//   ans[i] = min over j of ( d_empty(i, j) + prices[j] + d_loaded(j, i) )
// with d_empty using weight cost and d_loaded using weight cost * tax, and the two paths allowed to be
// different. Because tax is PER EDGE, those are two genuinely different metrics and neither one can be
// derived from the other, which is what separates this from LC 2473 where a single multiplier lets one
// multi-source Dijkstra do the whole job (see SolutionCombinedWRONG).
//
// Build one graph with two copies of every shop:
//   layer A (nodes 0..n-1)    edge u-v with weight cost          the empty outbound trip
//   layer B (nodes n..2n-1)   edge u-v with weight cost * tax    the loaded return trip
//   A_v -> B_v with weight prices[v]                             buying at v, one-way
// The buy edge is the only way to cross layers and it is directed, so ANY A_i -> B_i path is exactly
// "walk out empty, buy somewhere, walk back loaded" and the shortest one minimises over j for free. No
// separate O(n^2) combine step. j = i is covered by the zero-road path A_i -> B_i.
//
// Sizes: a taxed edge is up to 1e9 * 100 = 1e11 and a path up to 999 of them, so distances need 64 bits.
// The ANSWER still fits in int, because buying locally is always available and prices[i] <= 1e9.
class Solution {
public:
    vector<int> minCost(int n, vector<int>& prices, vector<vector<int>>& roads) {
        const long long INF = LLONG_MAX / 4;
        vector<vector<pair<int, long long>>> g(2 * n);
        for (auto& r : roads) {
            int u = r[0], v = r[1];
            long long c = r[2], t = r[3];
            g[u].push_back({v, c});                    // layer A: empty, plain cost
            g[v].push_back({u, c});
            g[u + n].push_back({v + n, c * t});        // layer B: loaded, cost * tax
            g[v + n].push_back({u + n, c * t});
        }
        for (int v = 0; v < n; ++v) g[v].push_back({v + n, (long long)prices[v]});   // buy at v

        vector<int> ans(n);
        vector<long long> dist(2 * n);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        for (int s = 0; s < n; ++s) {
            fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;
            pq = {};
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != dist[u]) continue;            // stale heap entry
                if (u == s + n) break;                 // the loaded copy of the source is the target
                for (auto& [v, w] : g[u])
                    if (d + w < dist[v]) { dist[v] = d + w; pq.push({dist[v], v}); }
            }
            ans[s] = (int)dist[s + n];
        }
        return ans;
    }
};
