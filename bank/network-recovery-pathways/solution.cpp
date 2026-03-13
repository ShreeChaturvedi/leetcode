// network-recovery-pathways | LC 3620 | Hard | https://leetcode.com/problems/network-recovery-pathways/
// Approaches: 1) binary search the answer + DAG shortest path by topological order  <- primary
//             2) same binary search, feasibility by Dijkstra (survives without the DAG guarantee)
//             3) enumerate every simple path. Exponential, kept as the test oracle.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search on the score, feasibility as a DAG shortest path. PRIMARY.
// Time O((n + m) log m), Space O(n + m).
//
// Two objectives fight each other: the path must be CHEAP in total (<= k) but its weakest edge must be
// EXPENSIVE (that is the score). Neither is optimizable directly, and a single Dijkstra cannot balance
// them, because the best total cost and the best bottleneck are different paths.
//
// Binary search decouples them. Fix a target score x and DELETE every edge with cost < x. Any path that
// survives has all edges >= x, so its score is >= x automatically, and the only remaining question is
// whether some surviving path has total cost <= k, which is a plain shortest path. So
//     feasible(x)  <=>  min total cost over edges with cost >= x, from 0 to n-1, is <= k.
// feasible is monotone: raising x only removes edges, so it can only make things worse. Binary search
// over the sorted distinct edge costs and take the largest feasible one. The answer is always an actual
// edge cost, since it is the minimum edge of some real path.
//
// Feasibility is O(n + m) rather than Dijkstra's O(m log n) because the graph is a DAG: relax nodes in
// topological order and every node is final the first time it is reached. Kahn's order does not depend
// on x, so it is computed ONCE outside the binary search. Recomputing it inside is the easy way to turn
// this into O((n + m) log m) with a fat constant.
//
// Offline nodes: only INTERMEDIATE nodes must be online, and nodes 0 and n-1 are guaranteed online, so
// "never relax into an offline node" is the whole rule. dist[] stays INF for offline nodes, so nothing
// is ever relaxed out of one either.
//
// Sizes: costs up to 1e9 over up to 5e4 edges gives totals up to 5e13, and k itself reaches 5e13, so
// the distances are long long. int overflows here quietly and produces plausible wrong answers.
//
// Careful with 0: costs can be 0 and k can be 0, so a valid path whose weakest edge costs 0 must return
// 0, not -1. -1 means NO valid path exists, which is a different condition from a score of zero.
class Solution {
public:
    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        int n = (int)online.size();
        vector<vector<pair<int, int>>> adj(n);           // u -> (v, cost)
        vector<int> indeg(n, 0);
        for (const auto &e : edges) {
            adj[e[0]].push_back({e[1], e[2]});
            ++indeg[e[1]];
        }

        // Topological order of the whole DAG, computed once.
        vector<int> order;
        order.reserve(n);
        {
            vector<int> q;
            for (int v = 0; v < n; ++v)
                if (indeg[v] == 0) q.push_back(v);
            for (size_t h = 0; h < q.size(); ++h) {
                int u = q[h];
                order.push_back(u);
                for (auto [v, c] : adj[u])
                    if (--indeg[v] == 0) q.push_back(v);
            }
        }

        vector<int> cand;
        cand.reserve(edges.size());
        for (const auto &e : edges) cand.push_back(e[2]);
        sort(cand.begin(), cand.end());
        cand.erase(unique(cand.begin(), cand.end()), cand.end());
        if (cand.empty()) return -1;                     // no edges at all, so no path

        const long long INF = LLONG_MAX / 4;
        vector<long long> dist(n);
        auto feasible = [&](int minCost) {
            fill(dist.begin(), dist.end(), INF);
            dist[0] = 0;
            for (int u : order) {
                if (dist[u] == INF) continue;
                for (auto [v, c] : adj[u]) {
                    if (c < minCost || !online[v]) continue;
                    long long nd = dist[u] + c;
                    if (nd <= k && nd < dist[v]) dist[v] = nd;
                }
            }
            return dist[n - 1] <= k;
        };

        int lo = 0, hi = (int)cand.size() - 1, best = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (feasible(cand[mid])) {
                best = cand[mid];
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return best;
    }
};

// ===== Approach 2: same binary search, feasibility by Dijkstra. Time O(m log n log m), Space O(n + m).
// Kept because it is the version that does not depend on the acyclicity guarantee: drop "the given
// graph is a directed acyclic graph" from the statement and approach 1 collapses (Kahn's queue empties
// early and whole components are never relaxed) while this one is still correct. All costs are >= 0,
// which is what Dijkstra actually needs.
class SolutionDijkstra {
public:
    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        int n = (int)online.size();
        vector<vector<pair<int, int>>> adj(n);
        for (const auto &e : edges) adj[e[0]].push_back({e[1], e[2]});

        vector<int> cand;
        for (const auto &e : edges) cand.push_back(e[2]);
        sort(cand.begin(), cand.end());
        cand.erase(unique(cand.begin(), cand.end()), cand.end());
        if (cand.empty()) return -1;

        const long long INF = LLONG_MAX / 4;
        vector<long long> dist(n);
        auto feasible = [&](int minCost) {
            fill(dist.begin(), dist.end(), INF);
            dist[0] = 0;
            priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
            pq.push({0, 0});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d > dist[u]) continue;
                if (u == n - 1) return d <= k;
                for (auto [v, c] : adj[u]) {
                    if (c < minCost || !online[v]) continue;
                    long long nd = d + c;
                    if (nd <= k && nd < dist[v]) {
                        dist[v] = nd;
                        pq.push({nd, v});
                    }
                }
            }
            return dist[n - 1] <= k;
        };

        int lo = 0, hi = (int)cand.size() - 1, best = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (feasible(cand[mid])) { best = cand[mid]; lo = mid + 1; }
            else hi = mid - 1;
        }
        return best;
    }
};

// ===== Approach 3: enumerate every simple path from 0 to n-1 and score it directly. Exponential in n.
// This is the literal statement, and it is the oracle the two fast versions are checked against on
// small random graphs below. Never submit it.
class SolutionBrute {
public:
    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        int n = (int)online.size();
        vector<vector<pair<int, int>>> adj(n);
        for (const auto &e : edges) adj[e[0]].push_back({e[1], e[2]});
        long long best = -1;
        vector<char> seen(n, 0);
        function<void(int, long long, long long)> dfs = [&](int u, long long total, long long mn) {
            if (u == n - 1) {
                if (total <= k) best = max(best, mn);
                return;
            }
            seen[u] = 1;
            for (auto [v, c] : adj[u]) {
                if (seen[v]) continue;
                if (v != n - 1 && !online[v]) continue;   // intermediate nodes must be online
                if (total + c > k) continue;
                dfs(v, total + c, min(mn, (long long)c));
            }
            seen[u] = 0;
        };
        dfs(0, 0, LLONG_MAX);
        return (int)best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution s;
    SolutionDijkstra sd;
    SolutionBrute sbf;

    // Sample 1: 0->1->3 costs 15 > k, 0->2->3 costs 7 <= k with min edge 3.
    {
        vector<vector<int>> e{{0, 1, 5}, {1, 3, 10}, {0, 2, 3}, {2, 3, 4}};
        vector<bool> on{true, true, true, true};
        assert(s.findMaxPathScore(e, on, 10) == 3);
        assert(sd.findMaxPathScore(e, on, 10) == 3);
        assert(sbf.findMaxPathScore(e, on, 10) == 3);
    }
    // Sample 2: node 3 offline, so 0->2->4 wins with score 6 over 0->1->4 with score 5.
    {
        vector<vector<int>> e{{0, 1, 7}, {1, 4, 5}, {0, 2, 6}, {2, 3, 6}, {3, 4, 2}, {2, 4, 6}};
        vector<bool> on{true, true, true, false, true};
        assert(s.findMaxPathScore(e, on, 12) == 6);
        assert(sd.findMaxPathScore(e, on, 12) == 6);
        assert(sbf.findMaxPathScore(e, on, 12) == 6);
    }

    // No edges at all: n = 2, m = 0, which the constraints allow.
    {
        vector<vector<int>> e;
        vector<bool> on{true, true};
        assert(s.findMaxPathScore(e, on, 100) == -1);
        assert(sd.findMaxPathScore(e, on, 100) == -1);
    }

    // A single direct edge 0 -> n-1, so the path has no intermediate nodes.
    {
        vector<vector<int>> e{{0, 1, 9}};
        vector<bool> on{true, true};
        assert(s.findMaxPathScore(e, on, 9) == 9);        // total exactly k is allowed
        assert(s.findMaxPathScore(e, on, 8) == -1);       // one short, no valid path
    }

    // Zero-cost edges: a valid path whose weakest edge is 0 must return 0, not -1. This is the case
    // that breaks any implementation using 0 or -1 as a sentinel for "nothing found".
    {
        vector<vector<int>> e{{0, 1, 0}, {1, 2, 0}};
        vector<bool> on{true, true, true};
        assert(s.findMaxPathScore(e, on, 0) == 0);
        assert(sd.findMaxPathScore(e, on, 0) == 0);
        assert(sbf.findMaxPathScore(e, on, 0) == 0);
    }

    // Every route blocked by an offline intermediate node.
    {
        vector<vector<int>> e{{0, 1, 5}, {1, 3, 5}, {0, 2, 5}, {2, 3, 5}};
        vector<bool> on{true, false, false, true};
        assert(s.findMaxPathScore(e, on, 100) == -1);
        assert(sd.findMaxPathScore(e, on, 100) == -1);
    }

    // The greedy traps. Cheapest-total path is NOT the best score: 0->1->3 totals 4 with score 2, while
    // 0->2->3 totals 10 with score 5, and k = 10 admits both.
    {
        vector<vector<int>> e{{0, 1, 2}, {1, 3, 2}, {0, 2, 5}, {2, 3, 5}};
        vector<bool> on{true, true, true, true};
        assert(s.findMaxPathScore(e, on, 10) == 5);
        assert(sbf.findMaxPathScore(e, on, 10) == 5);
        // Tighten k to 9 and the expensive route no longer fits, so the answer drops to 2.
        assert(s.findMaxPathScore(e, on, 9) == 2);
        assert(sbf.findMaxPathScore(e, on, 9) == 2);
    }
    // Best-bottleneck path ignoring the budget is NOT the answer either: 0->1->3 has bottleneck 100 but
    // totals 200 > k, so the answer is the modest route.
    {
        vector<vector<int>> e{{0, 1, 100}, {1, 3, 100}, {0, 2, 3}, {2, 3, 4}};
        vector<bool> on{true, true, true, true};
        assert(s.findMaxPathScore(e, on, 50) == 3);
        assert(sbf.findMaxPathScore(e, on, 50) == 3);
    }

    // Node labels not in topological order: edges point from high index to low. Kahn's sort has to be
    // real, not a v = 0..n-1 sweep. Path 0 -> 3 -> 2 -> 1 in a 5-node graph ending at 4.
    {
        vector<vector<int>> e{{0, 3, 6}, {3, 2, 7}, {2, 1, 8}, {1, 4, 9}};
        vector<bool> on{true, true, true, true, true};
        assert(s.findMaxPathScore(e, on, 30) == 6);
        assert(sd.findMaxPathScore(e, on, 30) == 6);
        assert(sbf.findMaxPathScore(e, on, 30) == 6);
    }

    // Boundary magnitudes: costs at 1e9 and k at its stated maximum of 5e13. 1e9 * 3 fits in int only
    // barely (3e9 does not), so the accumulation must already be long long here.
    {
        vector<vector<int>> e{{0, 1, 1000000000}, {1, 2, 1000000000}, {2, 3, 1000000000}};
        vector<bool> on{true, true, true, true};
        assert(s.findMaxPathScore(e, on, 50000000000000LL) == 1000000000);
        assert(s.findMaxPathScore(e, on, 2999999999LL) == -1);   // one unit short of 3e9
        assert(s.findMaxPathScore(e, on, 3000000000LL) == 1000000000);
    }
    // k = 0 with nonzero costs: nothing fits.
    {
        vector<vector<int>> e{{0, 1, 1}};
        vector<bool> on{true, true};
        assert(s.findMaxPathScore(e, on, 0) == -1);
    }

    // Randomized cross-check of both fast approaches against full path enumeration.
    {
        mt19937 rng(3620);
        for (int trial = 0; trial < 3000; ++trial) {
            int n = 2 + (int)(rng() % 6);
            vector<vector<int>> e;
            for (int a = 0; a < n; ++a)
                for (int b = a + 1; b < n; ++b)
                    if (rng() % 3 == 0) e.push_back({a, b, (int)(rng() % 10)});
            vector<bool> on(n, true);
            for (int v = 1; v + 1 < n; ++v) on[v] = (rng() % 4) != 0;
            long long k = (long long)(rng() % 40);
            int want = sbf.findMaxPathScore(e, on, k);
            assert(s.findMaxPathScore(e, on, k) == want);
            assert(sd.findMaxPathScore(e, on, k) == want);
        }
    }
    // Same, but with the node labels shuffled so the input is a DAG whose edges do not run low to high.
    {
        mt19937 rng(1620);
        for (int trial = 0; trial < 1500; ++trial) {
            int n = 3 + (int)(rng() % 5);
            vector<int> lab(n);
            iota(lab.begin(), lab.end(), 0);
            shuffle(lab.begin() + 1, lab.end() - 1, rng);   // keep 0 and n-1 as the endpoints
            vector<vector<int>> e;
            for (int a = 0; a < n; ++a)
                for (int b = a + 1; b < n; ++b)
                    if (rng() % 3 == 0) e.push_back({lab[a], lab[b], (int)(rng() % 8)});
            vector<bool> on(n, true);
            for (int v = 1; v + 1 < n; ++v) on[lab[v]] = (rng() % 4) != 0;
            on[0] = on[n - 1] = true;
            long long k = (long long)(rng() % 30);
            int want = sbf.findMaxPathScore(e, on, k);
            assert(s.findMaxPathScore(e, on, k) == want);
            assert(sd.findMaxPathScore(e, on, k) == want);
        }
    }

    // Stress at the stated limits: n = 5e4, m = 1e5, costs up to 1e9. A per-candidate topological sort
    // or a linear scan over the 1e5 distinct costs instead of a binary search shows up here.
    {
        const int n = 50000;
        mt19937 rng(99);
        vector<vector<int>> e;
        e.reserve(100000);
        for (int i = 0; i + 1 < n; ++i) e.push_back({i, i + 1, (int)(rng() % 1000000000)});
        while ((int)e.size() < 100000) {
            int a = (int)(rng() % (n - 1));
            int b = a + 1 + (int)(rng() % min(50, n - 1 - a));
            e.push_back({a, b, (int)(rng() % 1000000000)});
        }
        vector<bool> on(n, true);
        for (int v = 1; v + 1 < n; ++v) if (rng() % 100 == 0) on[v] = false;
        long long k = 50000000000000LL;
        int a1 = s.findMaxPathScore(e, on, k);
        int a2 = sd.findMaxPathScore(e, on, k);
        assert(a1 == a2);
        assert(a1 >= 0);
        // A budget of 0 cannot pay for the chain, so there is no valid path.
        assert(s.findMaxPathScore(e, on, 0) == -1);
    }

    puts("network-recovery-pathways: ok");
}
#endif
