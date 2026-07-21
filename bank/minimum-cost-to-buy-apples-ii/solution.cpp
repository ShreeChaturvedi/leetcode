// minimum-cost-to-buy-apples-ii | LC 3928 | Hard | https://leetcode.com/problems/minimum-cost-to-buy-apples-ii/
// Approaches: 1) two-layer graph (empty layer -> buy edge -> loaded layer), one Dijkstra per shop <- primary
//             2) two Dijkstras per shop, one per metric, then min over j
//             3) Floyd-Warshall on both metrics O(n^3), kept as the test oracle
// Constraints: n <= 1000, roads <= 2000, prices and cost up to 1e9, 1 <= tax <= 100, no repeated edges.
// C++ only: nothing here is language specific.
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

// ===== Approach 2: two Dijkstras per shop, then combine. Time O(n * m log n), Space O(n + m).
// The literal reading of the formula, and the one to write first: from shop s get d1 over the cost
// metric and d2 over the cost*tax metric, then take min over j of d1[j] + d2[j] + prices[j]. Both graphs
// are undirected, so d2[j] measured outward from s is the same number as the loaded trip from j back to
// s. Twice the Dijkstras and an extra O(n) sweep, but no layered-graph trick to get right.
class SolutionTwoMetrics {
public:
    vector<int> minCost(int n, vector<int>& prices, vector<vector<int>>& roads) {
        const long long INF = LLONG_MAX / 4;
        vector<vector<pair<int, long long>>> ga(n), gb(n);
        for (auto& r : roads) {
            int u = r[0], v = r[1];
            long long c = r[2], t = r[3];
            ga[u].push_back({v, c});     ga[v].push_back({u, c});
            gb[u].push_back({v, c * t}); gb[v].push_back({u, c * t});
        }
        auto dijkstra = [&](const vector<vector<pair<int, long long>>>& g, int s) {
            vector<long long> d(g.size(), INF);
            priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
            d[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [cur, u] = pq.top();
                pq.pop();
                if (cur != d[u]) continue;
                for (auto& [v, w] : g[u])
                    if (cur + w < d[v]) { d[v] = cur + w; pq.push({d[v], v}); }
            }
            return d;
        };
        vector<int> ans(n);
        for (int s = 0; s < n; ++s) {
            vector<long long> d1 = dijkstra(ga, s), d2 = dijkstra(gb, s);
            long long best = prices[s];
            for (int j = 0; j < n; ++j)
                if (d1[j] < INF && d2[j] < INF) best = min(best, d1[j] + d2[j] + prices[j]);
            ans[s] = (int)best;
        }
        return ans;
    }
};

// ===== Approach 3: Floyd-Warshall on both metrics. Time O(n^3), Space O(n^2). The oracle.
class SolutionFloyd {
public:
    vector<int> minCost(int n, vector<int>& prices, vector<vector<int>>& roads) {
        const long long INF = LLONG_MAX / 4;
        vector<vector<long long>> a(n, vector<long long>(n, INF)), b = a;
        for (int i = 0; i < n; ++i) a[i][i] = b[i][i] = 0;
        for (auto& r : roads) {
            int u = r[0], v = r[1];
            long long c = r[2], t = r[3];
            a[u][v] = a[v][u] = min(a[u][v], c);
            b[u][v] = b[v][u] = min(b[u][v], c * t);
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    a[i][j] = min(a[i][j], a[i][k] + a[k][j]);
                    b[i][j] = min(b[i][j], b[i][k] + b[k][j]);
                }
        vector<int> ans(n);
        for (int i = 0; i < n; ++i) {
            long long best = prices[i];
            for (int j = 0; j < n; ++j)
                if (a[i][j] < INF && b[i][j] < INF) best = min(best, a[i][j] + b[i][j] + prices[j]);
            ans[i] = (int)best;
        }
        return ans;
    }
};

// ===== WRONG on purpose: one multi-source Dijkstra with the combined weight cost * (1 + tax).
// This is LC 2473's solution transplanted: seed every shop with its own price and relax along edges
// whose weight is the round trip over that one road. It assumes the empty and loaded trips use the SAME
// road, which the statement explicitly allows to differ. It passes ALL THREE official samples ([6,3],
// [8,4,6], [5,11,1]), because none of them has two competing routes between the same pair.
// Separating input, asserted below: n = 3, prices = [1000,1,1000],
// roads = [[0,1,1,100],[0,2,10,1],[2,1,10,1]]. Shop 0 should go out over the cheap-but-heavily-taxed
// direct road (1) and come back over the untaxed detour (10+10), for 1+20+1 = 22. Committing to one
// road gives min(1*101, 20+20) = 40, so this returns 41.
class SolutionCombinedWRONG {
public:
    vector<int> minCost(int n, vector<int>& prices, vector<vector<int>>& roads) {
        const long long INF = LLONG_MAX / 4;
        vector<vector<pair<int, long long>>> g(n);
        for (auto& r : roads) {
            int u = r[0], v = r[1];
            long long w = (long long)r[2] * (1 + r[3]);
            g[u].push_back({v, w});
            g[v].push_back({u, w});
        }
        vector<long long> d(n);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        for (int i = 0; i < n; ++i) { d[i] = prices[i]; pq.push({d[i], i}); }
        while (!pq.empty()) {
            auto [cur, u] = pq.top();
            pq.pop();
            if (cur != d[u]) continue;
            for (auto& [v, w] : g[u])
                if (cur + w < d[v]) { d[v] = cur + w; pq.push({d[v], v}); }
        }
        vector<int> ans(n);
        for (int i = 0; i < n; ++i) ans[i] = (int)min<long long>(d[i], INF);
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, vector<int> prices, vector<vector<int>> roads, vector<int> want) {
    assert(Solution().minCost(n, prices, roads) == want);
    assert(SolutionTwoMetrics().minCost(n, prices, roads) == want);
    assert(SolutionFloyd().minCost(n, prices, roads) == want);
}
int main() {
    check(2, {8, 3}, {{0, 1, 1, 2}}, {6, 3});                                       // sample 1
    check(3, {9, 4, 6}, {{0, 1, 1, 3}, {1, 2, 4, 2}}, {8, 4, 6});                   // sample 2
    check(3, {10, 11, 1}, {{0, 2, 1, 3}, {1, 2, 3, 4}, {0, 1, 5, 2}}, {5, 11, 1});  // sample 3
    check(1, {7}, {}, {7});                                                         // n = 1, no roads
    check(3, {5, 6, 7}, {}, {5, 6, 7});                                             // no roads: everyone buys locally
    check(4, {10, 1, 10, 2}, {{0, 1, 1, 1}}, {3, 1, 10, 2});                        // shops 2 and 3 are isolated
    check(2, {5, 100}, {{0, 1, 1, 100}}, {5, 100});                                 // tax makes the trip pointless
    check(3, {1000, 1, 1000}, {{0, 1, 1, 100}, {0, 2, 10, 1}, {2, 1, 10, 1}}, {22, 1, 21});
        // ^ the out and back paths differ: out over the taxed road, back over the untaxed detour

    // the combined-weight Dijkstra passes every official sample and then misses the split route
    {
        vector<int> p1{8, 3}, p2{9, 4, 6}, p3{10, 11, 1}, p4{1000, 1, 1000};
        vector<vector<int>> r1{{0, 1, 1, 2}}, r2{{0, 1, 1, 3}, {1, 2, 4, 2}},
                            r3{{0, 2, 1, 3}, {1, 2, 3, 4}, {0, 1, 5, 2}},
                            r4{{0, 1, 1, 100}, {0, 2, 10, 1}, {2, 1, 10, 1}};
        assert((SolutionCombinedWRONG().minCost(2, p1, r1) == vector<int>{6, 3}));
        assert((SolutionCombinedWRONG().minCost(3, p2, r2) == vector<int>{8, 4, 6}));
        assert((SolutionCombinedWRONG().minCost(3, p3, r3) == vector<int>{5, 11, 1}));
        assert((SolutionCombinedWRONG().minCost(3, p4, r4) == vector<int>{41, 1, 21}));   // wrong, ans[0] is 22
    }

    {   // randomized agreement with Floyd-Warshall, small and dense enough to have competing routes
        mt19937 rng(20260727);
        for (int t = 0; t < 200; ++t) {
            int n = 1 + (int)(rng() % 7);
            vector<int> prices(n);
            for (int& p : prices) p = 1 + (int)(rng() % 30);
            vector<vector<int>> roads;
            for (int u = 0; u < n; ++u)
                for (int v = u + 1; v < n; ++v)
                    if (rng() % 3) roads.push_back({u, v, 1 + (int)(rng() % 10), 1 + (int)(rng() % 4)});
            check(n, prices, roads, SolutionFloyd().minCost(n, prices, roads));
        }
    }
    {   // every value at its ceiling on a 1000-shop chain: taxed distances reach ~1e14, so 32-bit
        // arithmetic overflows here, while every answer is still the local price of 1e9.
        int n = 1000;
        vector<int> prices(n, 1000000000);
        vector<vector<int>> roads;
        for (int i = 0; i + 1 < n; ++i) roads.push_back({i, i + 1, 1000000000, 100});
        vector<int> got = Solution().minCost(n, prices, roads);
        assert(got == vector<int>(n, 1000000000));
    }
    {   // the stated ceilings: n = 1000 shops, 2000 roads. 1000 Dijkstras over a 2000-node layered graph.
        mt19937 rng(4242);
        int n = 1000, m = 2000;
        vector<int> prices(n);
        for (int& p : prices) p = 1 + (int)(rng() % 1000000000);
        set<pair<int, int>> seen;
        vector<vector<int>> roads;
        for (int i = 0; i + 1 < n; ++i) { roads.push_back({i, i + 1, 1 + (int)(rng() % 1000), 1 + (int)(rng() % 100)}); seen.insert({i, i + 1}); }
        while ((int)roads.size() < m) {                      // no repeated edges, per the constraints
            int u = rng() % n, v = rng() % n;
            if (u == v) continue;
            if (u > v) swap(u, v);
            if (!seen.insert({u, v}).second) continue;
            roads.push_back({u, v, 1 + (int)(rng() % 1000), 1 + (int)(rng() % 100)});
        }
        vector<int> a = Solution().minCost(n, prices, roads);
        vector<int> b = SolutionTwoMetrics().minCost(n, prices, roads);
        assert(a == b);
        for (int i = 0; i < n; ++i) assert(a[i] <= prices[i]);   // never worse than buying at home
    }
    puts("minimum-cost-to-buy-apples-ii: ok");
}
#endif
