// cheapest-flights-within-k-stops | LC 787 | Medium | https://leetcode.com/problems/cheapest-flights-within-k-stops/
// Approaches: 1) Bellman-Ford, k+1 rounds off a snapshot O((k+1)*E)  <- primary
//             2) Dijkstra over (node, edges used), pruned by fewest-edges O(E*k log(E*k))
//             3) the wrong Dijkstra, kept because the statement's three samples do not catch it
//
// "At most k stops" means at most k intermediate cities, so at most k+1 flights. That edge
// budget is the whole problem: cost alone is no longer a valid Dijkstra key, because a node
// settled at its cheapest cost may have burned too many edges to be extendable, while a
// pricier route through the same node still has budget left. See VERIFIED below.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Bellman-Ford, exactly k+1 relaxation rounds. Time O((k+1)*E), Space O(n). PRIMARY.
// Round r leaves dist[v] = cheapest cost to v using at most r edges. The snapshot `prev` is
// load-bearing: relaxing in place lets one round chain two edges through a node updated
// earlier in the same pass, which silently spends more than the round's edge budget.
// Costs cannot overflow: at most n-1 = 99 edges at 1e4 each, under 1e6.
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        const int INF = INT_MAX;
        vector<int> dist(n, INF);
        dist[src] = 0;
        for (int round = 0; round <= k; ++round) {          // k+1 rounds == k+1 edges
            vector<int> prev = dist;
            for (const auto& f : flights) {
                int u = f[0], v = f[1], w = f[2];
                if (prev[u] != INF && prev[u] + w < dist[v]) dist[v] = prev[u] + w;
            }
        }
        return dist[dst] == INF ? -1 : dist[dst];
    }
};

// ===== Approach 2: Dijkstra with the edge count in the state. Time O(E*k log(E*k)), Space O(E).
// The fix for the trap is to stop settling a node once and for all. Pop by cost as usual, but
// expand a node only when this pop reaches it with strictly fewer edges than any earlier
// (therefore cheaper) pop did. A later, pricier arrival with a smaller edge count is still
// useful and must survive. Popping dst returns immediately: it is the cheapest arrival within
// budget because everything still queued costs at least as much.
class SolutionDijkstra {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int,int>>> adj(n);
        for (const auto& f : flights) adj[f[0]].push_back({f[1], f[2]});
        vector<int> bestEdges(n, INT_MAX);
        using St = array<int,3>;                            // {cost, node, edges used}
        priority_queue<St, vector<St>, greater<St>> pq;
        pq.push({0, src, 0});
        while (!pq.empty()) {
            auto [c, u, e] = pq.top(); pq.pop();
            if (u == dst) return c;
            if (e > k) continue;                            // no budget for another flight
            if (e >= bestEdges[u]) continue;                // already expanded u cheaper and no longer
            bestEdges[u] = e;
            for (auto [v, w] : adj[u]) pq.push({c + w, v, e + 1});
        }
        return -1;
    }
};

// ===== Approach 3: the WRONG Dijkstra. Kept only as the counterexample, never as an answer.
// Settles each node the first time it is popped, the textbook visited set. It agrees with all
// three samples in the statement and with plain shortest paths, and it is wrong: see the
// assert in main() that pins it returning -1 where the answer is 101.
class SolutionNodeVisitedDijkstraWRONG {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int,int>>> adj(n);
        for (const auto& f : flights) adj[f[0]].push_back({f[1], f[2]});
        vector<char> seen(n, 0);
        using St = array<int,3>;
        priority_queue<St, vector<St>, greater<St>> pq;
        pq.push({0, src, 0});
        while (!pq.empty()) {
            auto [c, u, e] = pq.top(); pq.pop();
            if (u == dst) return c;
            if (seen[u]) continue;
            seen[u] = 1;
            if (e > k) continue;
            for (auto [v, w] : adj[u]) pq.push({c + w, v, e + 1});
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
static int brute(int n, vector<vector<int>>& flights, int src, int dst, int k) {
    vector<vector<pair<int,int>>> adj(n);
    for (const auto& f : flights) adj[f[0]].push_back({f[1], f[2]});
    int best = INT_MAX;
    function<void(int,int,int)> go = [&](int u, int c, int e) {
        if (c >= best) return;
        if (u == dst) { best = c; return; }
        if (e == k + 1) return;
        for (auto [v, w] : adj[u]) go(v, c + w, e + 1);
    };
    go(src, 0, 0);
    return best == INT_MAX ? -1 : best;
}

int main() {
    // Sample 1: the cheap route 0-1-2-3 costs 300 but uses 2 stops, over the budget of 1.
    { vector<vector<int>> f{{0,1,100},{1,2,100},{2,0,100},{1,3,600},{2,3,200}};
      assert(Solution().findCheapestPrice(4, f, 0, 3, 1) == 700);
      assert(SolutionDijkstra().findCheapestPrice(4, f, 0, 3, 1) == 700); }
    // Sample 2 and 3: same graph, k=1 takes the two-hop route, k=0 forces the direct flight.
    { vector<vector<int>> f{{0,1,100},{1,2,100},{0,2,500}};
      assert(Solution().findCheapestPrice(3, f, 0, 2, 1) == 200);
      assert(SolutionDijkstra().findCheapestPrice(3, f, 0, 2, 1) == 200);
      assert(Solution().findCheapestPrice(3, f, 0, 2, 0) == 500);
      assert(SolutionDijkstra().findCheapestPrice(3, f, 0, 2, 0) == 500); }

    // VERIFIED counterexample to settling nodes by cost. City 1 is reachable at cost 3 using
    // three flights (0-2-3-1) and at cost 100 using one (0-1). The cheap arrival wins the pop,
    // settles city 1, and has no budget left for the last leg 1-4; the useful arrival is then
    // discarded as already visited. Only route in budget is 0-1-4 for 101.
    { vector<vector<int>> f{{0,2,1},{2,3,1},{3,1,1},{0,1,100},{1,4,1}};
      assert(brute(5, f, 0, 4, 2) == 101);
      assert(Solution().findCheapestPrice(5, f, 0, 4, 2) == 101);
      assert(SolutionDijkstra().findCheapestPrice(5, f, 0, 4, 2) == 101);
      assert(SolutionNodeVisitedDijkstraWRONG().findCheapestPrice(5, f, 0, 4, 2) == -1); }
    // and the wrong one agrees with the correct answer on all three samples, which is the point
    { vector<vector<int>> a{{0,1,100},{1,2,100},{2,0,100},{1,3,600},{2,3,200}};
      vector<vector<int>> b{{0,1,100},{1,2,100},{0,2,500}};
      assert(SolutionNodeVisitedDijkstraWRONG().findCheapestPrice(4, a, 0, 3, 1) == 700);
      assert(SolutionNodeVisitedDijkstraWRONG().findCheapestPrice(3, b, 0, 2, 1) == 200);
      assert(SolutionNodeVisitedDijkstraWRONG().findCheapestPrice(3, b, 0, 2, 0) == 500); }

    // Degenerate: no flights at all (flights.length may be 0), and dst unreachable.
    { vector<vector<int>> f{};
      assert(Solution().findCheapestPrice(2, f, 0, 1, 0) == -1);
      assert(SolutionDijkstra().findCheapestPrice(2, f, 0, 1, 0) == -1); }
    { vector<vector<int>> f{{1,0,5}};                       // edge points the wrong way
      assert(Solution().findCheapestPrice(2, f, 0, 1, 1) == -1); }

    // A cycle that could loop forever if rounds were not capped, plus k at its maximum n-1.
    { vector<vector<int>> f{{0,1,1},{1,2,1},{2,1,1},{2,3,1}};
      assert(Solution().findCheapestPrice(4, f, 0, 3, 3) == 3);
      assert(SolutionDijkstra().findCheapestPrice(4, f, 0, 3, 3) == 3); }

    // Randomized cross-check against exhaustive search on small graphs.
    { mt19937 rng(787);
      for (int t = 0; t < 400; ++t) {
        int n = 2 + rng() % 6;
        vector<pair<int,int>> pairs;
        for (int u = 0; u < n; ++u) for (int v = 0; v < n; ++v) if (u != v) pairs.push_back({u, v});
        shuffle(pairs.begin(), pairs.end(), rng);
        int m = rng() % (pairs.size() + 1);
        vector<vector<int>> f;
        for (int i = 0; i < m; ++i) f.push_back({pairs[i].first, pairs[i].second, 1 + (int)(rng() % 20)});
        int src = rng() % n, dst = rng() % n;
        while (dst == src) dst = rng() % n;
        int k = rng() % n;
        int want = brute(n, f, src, dst, k);
        assert(Solution().findCheapestPrice(n, f, src, dst, k) == want);
        assert(SolutionDijkstra().findCheapestPrice(n, f, src, dst, k) == want);
      } }

    // Worst case at the stated limits: n=100, all 4950 one-way pairs, k=99.
    { int n = 100;
      vector<vector<int>> f;
      mt19937 rng(1);
      for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v) f.push_back({u, v, 1 + (int)(rng() % 10000)});
      int a = Solution().findCheapestPrice(n, f, 0, n - 1, n - 1);
      assert(a == SolutionDijkstra().findCheapestPrice(n, f, 0, n - 1, n - 1));
      assert(a > 0 && a <= 10000); }

    puts("cheapest-flights-within-k-stops: ok");
}
#endif
