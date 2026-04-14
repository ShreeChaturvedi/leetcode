// bus-routes | LC 815 | Hard | https://leetcode.com/problems/bus-routes/
// Approaches: 1) BFS over ROUTES, stop -> routes index, each stop expanded once O(sum len) <- primary
// 2) BFS over the bipartite stop/route graph, answer = dist/2  3) WRONG: no source == target guard
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: BFS whose nodes are buses, not bus stops. Time O(sum(routes[i].length)),
// Space O(sum(routes[i].length)). PRIMARY.
//
// The quantity to minimise is the number of buses boarded, so make each BFS level one boarding. Nodes
// are route indices; two routes are adjacent if they share any stop (you can transfer there). The
// start layer is every route through `source`, at cost 1. Answer = the level at which some route
// containing `target` is reached.
//
// Never build the route-to-route adjacency explicitly. With 500 routes that is 125k pairwise
// intersections and the natural implementation is O(n^2 * len). Instead keep stop -> list of routes
// and go route -> its stops -> their routes, which is one hop through the same information.
//
// The two visited sets are both load-bearing and do different jobs:
//   usedRoute  correctness + termination for BFS (a route is enqueued once, at its minimal level).
//   seenStop   the complexity bound. Without it, a stop shared by many routes has its route list
//              walked once per route that touches it, and the total degenerates to O(sum len * n).
//              With it, every stop's route list is scanned at most once, so the entire BFS touches
//              each (stop, route) incidence a constant number of times: O(sum len) overall.
// Both are needed. Dropping seenStop is a TLE, not a wrong answer; dropping usedRoute is both.
//
// `source == target` MUST be answered 0 before anything else. Neither official example covers it, and
// the natural code returns 1 (source's own route is a level-1 node containing target). It is also 0
// when source appears on no route at all, so the guard has to come before the "target exists" check.
// See approach 3.
//
// Bounds: routes.length <= 500, sum of lengths <= 10^5, stop ids < 10^6. Stop ids are sparse relative
// to their range, so a hash map beats a 10^6-entry array in practice; either fits.
class Solution {
public:
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        if (source == target) return 0;                     // already there; boards no bus
        int n = routes.size();
        unordered_map<int, vector<int>> stopToRoutes;
        stopToRoutes.reserve(1 << 12);
        for (int i = 0; i < n; ++i)
            for (int s : routes[i]) stopToRoutes[s].push_back(i);
        if (!stopToRoutes.count(source) || !stopToRoutes.count(target)) return -1;

        vector<char> usedRoute(n, 0);
        unordered_set<int> seenStop;
        seenStop.reserve(1 << 12);
        seenStop.insert(source);
        queue<int> q;                                       // route indices
        for (int r : stopToRoutes[source]) { usedRoute[r] = 1; q.push(r); }

        int buses = 0;
        while (!q.empty()) {
            ++buses;                                        // everything in this layer costs `buses`
            for (int sz = q.size(); sz > 0; --sz) {
                int r = q.front();
                q.pop();
                for (int s : routes[r]) {
                    if (s == target) return buses;
                    if (!seenStop.insert(s).second) continue;   // this stop's routes are already queued
                    for (int nr : stopToRoutes[s])
                        if (!usedRoute[nr]) { usedRoute[nr] = 1; q.push(nr); }
                }
            }
        }
        return -1;
    }
};

// ===== Approach 2: one BFS over the bipartite graph {stops} u {routes}, edge stop-route when the stop
// is on the route. Time and Space O(sum len). Kept because it explains the level bookkeeping instead
// of hiding it: any stop-to-stop walk alternates stop, route, stop, route, ..., so dist(source,
// target) is always even and equals 2 * (buses boarded). Dividing by 2 at the end replaces the manual
// layer loop, and there is exactly one visited set because there is exactly one node type per side.
class SolutionBipartite {
public:
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        if (source == target) return 0;
        int n = routes.size();
        unordered_map<int, int> stopId;                     // compress stop labels to 0..S-1
        for (const vector<int>& r : routes)
            for (int s : r)
                if (!stopId.count(s)) { int k = stopId.size(); stopId[s] = k; }
        if (!stopId.count(source) || !stopId.count(target)) return -1;
        int S = stopId.size();
        // Node ids: stop k -> k, route i -> S + i.
        vector<vector<int>> adj(S + n);
        for (int i = 0; i < n; ++i)
            for (int s : routes[i]) {
                int k = stopId[s];
                adj[k].push_back(S + i);
                adj[S + i].push_back(k);
            }
        vector<int> dist(S + n, -1);
        int src = stopId[source], dst = stopId[target];
        dist[src] = 0;
        queue<int> q;
        q.push(src);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (u == dst) return dist[u] / 2;               // path is stop,route,stop,... so even
            for (int v : adj[u])
                if (dist[v] < 0) { dist[v] = dist[u] + 1; q.push(v); }
        }
        return -1;
    }
};

// ===== Approach 3: WRONG. Approach 1 without the `source == target` guard. Both official examples
// have source != target (sample 1 answers 2, sample 2 answers -1), so neither exposes it.
// routes = [[1,2,7]], source = 1, target = 1 must be 0; this returns 1 because route 0 is a level-1
// node and contains the target. Standing at the stop you want is not a bus ride.
class SolutionWrongNoSelfCheck {
public:
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        int n = routes.size();
        unordered_map<int, vector<int>> stopToRoutes;
        for (int i = 0; i < n; ++i)
            for (int s : routes[i]) stopToRoutes[s].push_back(i);
        if (!stopToRoutes.count(source) || !stopToRoutes.count(target)) return -1;
        vector<char> usedRoute(n, 0);
        unordered_set<int> seenStop{source};
        queue<int> q;
        for (int r : stopToRoutes[source]) { usedRoute[r] = 1; q.push(r); }
        int buses = 0;
        while (!q.empty()) {
            ++buses;
            for (int sz = q.size(); sz > 0; --sz) {
                int r = q.front();
                q.pop();
                for (int s : routes[r]) {
                    if (s == target) return buses;
                    if (!seenStop.insert(s).second) continue;
                    for (int nr : stopToRoutes[s])
                        if (!usedRoute[nr]) { usedRoute[nr] = 1; q.push(nr); }
                }
            }
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: Dijkstra-free BFS over stops with the full stop-to-stop graph materialised, i.e. the
// naive reading of the problem. sum(len^2) edges, so tiny inputs only. Independent of the route-graph
// trick, which is the point.
static int refBrute(const vector<vector<int>>& routes, int source, int target) {
    if (source == target) return 0;
    unordered_map<int, vector<int>> adj;                    // stop -> stops one bus ride away
    unordered_set<int> stops;
    for (const vector<int>& r : routes)
        for (int s : r) stops.insert(s);
    if (!stops.count(source) || !stops.count(target)) return -1;
    // dist over (stop) counting bus boardings: from a stop you may board any route through it and get
    // off at any of its stops, cost 1.
    unordered_map<int, vector<int>> stopToRoutes;
    for (int i = 0; i < (int)routes.size(); ++i)
        for (int s : routes[i]) stopToRoutes[s].push_back(i);
    unordered_map<int, int> dist;
    dist[source] = 0;
    queue<int> q;
    q.push(source);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == target) return dist[u];
        for (int ri : stopToRoutes[u])
            for (int v : routes[ri])
                if (!dist.count(v)) { dist[v] = dist[u] + 1; q.push(v); }
    }
    return -1;
}
static void check(vector<vector<int>> routes, int source, int target, int want) {
    vector<vector<int>> a = routes, b = routes;
    assert(Solution().numBusesToDestination(a, source, target) == want);
    assert(SolutionBipartite().numBusesToDestination(b, source, target) == want);
    assert(refBrute(routes, source, target) == want);
}
int main() {
    check({{1, 2, 7}, {3, 6, 7}}, 1, 6, 2);                 // sample 1
    check({{7, 12}, {4, 5, 15}, {6}, {15, 19}, {9, 12, 13}}, 15, 12, -1);   // sample 2

    // The separating case for approach 3: neither sample has source == target.
    {
        vector<vector<int>> r{{1, 2, 7}};
        vector<vector<int>> a = r, b = r, c = r;
        assert(Solution().numBusesToDestination(a, 1, 1) == 0);
        assert(refBrute(r, 1, 1) == 0);
        assert(SolutionWrongNoSelfCheck().numBusesToDestination(b, 1, 1) == 1);     // documents the bug
        // Even when the stop is on no route at all, standing still costs 0 buses.
        assert(Solution().numBusesToDestination(c, 999999, 999999) == 0);
        vector<vector<int>> s1{{1, 2, 7}, {3, 6, 7}}, s2{{7, 12}, {4, 5, 15}, {6}, {15, 19}, {9, 12, 13}};
        vector<vector<int>> d = s1, e = s2;                 // ... and the samples agree, hence the above
        assert(SolutionWrongNoSelfCheck().numBusesToDestination(d, 1, 6) == 2);
        assert(SolutionWrongNoSelfCheck().numBusesToDestination(e, 15, 12) == -1);
    }

    check({{1, 2, 7}}, 1, 7, 1);                            // one bus is enough
    check({{1, 2, 7}}, 1, 3, -1);                           // target on no route
    check({{1, 2, 7}}, 3, 7, -1);                           // source on no route
    check({{0}}, 0, 0, 0);                                  // single-stop route, source == target
    check({{1}, {2}}, 1, 2, -1);                            // two disjoint one-stop routes
    check({{1, 2}, {2, 3}, {3, 4}, {4, 5}}, 1, 5, 4);       // a chain of transfers
    check({{1, 2}, {2, 3}, {3, 4}, {1, 4}}, 1, 4, 1);       // ... with a shortcut route
    check({{1, 7}, {3, 5}, {5, 7}}, 1, 3, 3);               // must ride all three
    check({{1, 2, 3}, {1, 2, 3}}, 1, 3, 1);                 // duplicate routes, still one bus
    check({{0, 999999}}, 0, 999999, 1);                     // stop-id extremes, 0 <= stop < 10^6
    check({{2, 3}, {5, 6}, {3, 5}}, 2, 6, 3);               // transfer route sits last in the array

    for (int t = 0; t < 3000; ++t) {                        // randomised cross-check against the brute
        mt19937 rng(815 + t);
        int n = 1 + (int)(rng() % 5);
        int universe = 8;                                   // small stop space so routes actually meet
        vector<vector<int>> routes;
        for (int i = 0; i < n; ++i) {
            set<int> st;
            int len = 1 + (int)(rng() % 4);
            while ((int)st.size() < len) st.insert((int)(rng() % universe));    // values are unique per route
            routes.push_back(vector<int>(st.begin(), st.end()));
        }
        int src = (int)(rng() % universe), dst = (int)(rng() % universe);
        int want = refBrute(routes, src, dst);
        vector<vector<int>> a = routes, b = routes;
        assert(Solution().numBusesToDestination(a, src, dst) == want);
        assert(SolutionBipartite().numBusesToDestination(b, src, dst) == want);
    }
    {                                                       // limits: 500 routes, sum len 10^5
        int n = 500;
        vector<vector<int>> chain(n);                       // route i = {i, i+1}: n buses end to end
        for (int i = 0; i < n; ++i) chain[i] = {i, i + 1};
        vector<vector<int>> a = chain, b = chain;
        assert(Solution().numBusesToDestination(a, 0, n) == n);
        assert(SolutionBipartite().numBusesToDestination(b, 0, n) == n);

        vector<vector<int>> fat(n);                         // 500 routes x 200 stops, all sharing stop 0
        for (int i = 0; i < n; ++i) {
            fat[i].reserve(200);
            fat[i].push_back(0);
            for (int j = 1; j < 200; ++j) fat[i].push_back(i * 200 + j);
        }
        vector<vector<int>> c = fat, d = fat;               // sum len = 10^5, one hub stop
        assert(Solution().numBusesToDestination(c, 1 * 200 + 5, 499 * 200 + 7) == 2);
        assert(SolutionBipartite().numBusesToDestination(d, 1 * 200 + 5, 499 * 200 + 7) == 2);

        vector<vector<int>> disjoint(n);                    // nothing connects: -1, and must not hang
        for (int i = 0; i < n; ++i) {
            disjoint[i].reserve(200);
            for (int j = 0; j < 200; ++j) disjoint[i].push_back(i * 200 + j);
        }
        vector<vector<int>> e = disjoint, f = disjoint;
        assert(Solution().numBusesToDestination(e, 0, 499 * 200) == -1);
        assert(SolutionBipartite().numBusesToDestination(f, 0, 499 * 200) == -1);
    }
    puts("bus-routes: ok");
}
#endif
