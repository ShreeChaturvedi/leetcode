// second-minimum-time-to-reach-destination | LC 2045 | Hard | https://leetcode.com/problems/second-minimum-time-to-reach-destination/
// Approaches: 1) BFS keeping the two smallest DISTINCT edge counts per node  <- primary
//             2) BFS over (node, parity) states, second = min(d + 2, other-parity distance)
//             3) BFS that just lets each node be visited twice: WRONG, kept for the counterexample
//
// Two reductions do all the work.
//
// (a) Every edge costs the same `time`, and the traffic light rule only ever ADDS waiting. So the
//     elapsed time is a function f(k) of the number of edges k alone, and f is strictly increasing
//     (f(k+1) >= f(k) + time > f(k) because time >= 1). Strictly increasing means distinct k give
//     distinct times and the order is preserved: the second smallest TIME is f applied to the second
//     smallest achievable EDGE COUNT. So the whole problem is "second smallest walk length", and the
//     light is a postprocessing loop.
//
// (b) The light. Signals start green at t = 0 and flip every `change` minutes, so the light is red
//     exactly when floor(t / change) is odd. You may enter a vertex at any time but may only leave
//     on green, and you may not linger on green. Therefore at each departure: if floor(t/change) is
//     odd, jump t forward to the next multiple of change, then add `time`. Note the wait is checked
//     before every edge including the first, and never after arriving at n (you do not depart from
//     the destination). Sample 1 (13, not 9) and sample 2 (11, not 9) both die if you skip the wait,
//     so the official samples already separate the no-waiting model; no extra case is needed for it.
//
// Walks, not paths: the answer may revisit vertices. Sample 2 is 1 -> 2 -> 1 -> 2 exactly because
// there is only one edge, so a "second shortest simple path" reading is already ruled out by it.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two-label BFS. Time O(V + E), Space O(V + E). PRIMARY.
// d1[v] = fewest edges to v, d2[v] = fewest edges strictly greater than d1[v]. BFS pops in
// nondecreasing distance, so when v is first relaxed the value is d1[v]; a later relaxation with a
// strictly larger value that beats d2[v] is the second label. Each node is pushed at most twice.
// The `nd != d1[v]` guard is the entire correctness argument: a second ARRIVAL at the same distance
// is not a second distance. d2[n] is always finite here because the graph is connected and n has a
// neighbour w, so d1[n] + 2 is achievable by bouncing n -> w -> n.
class Solution {
public:
    int secondMinimum(int n, vector<vector<int>>& edges, int time, int change) {
        vector<vector<int>> adj(n + 1);
        for (const auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }

        const int INF = INT_MAX;
        vector<int> d1(n + 1, INF), d2(n + 1, INF);
        d1[1] = 0;
        queue<pair<int, int>> q;
        q.push({1, 0});
        while (!q.empty()) {
            auto [u, d] = q.front();
            q.pop();
            for (int v : adj[u]) {
                int nd = d + 1;
                if (nd < d1[v]) { d1[v] = nd; q.push({v, nd}); }
                else if (nd > d1[v] && nd < d2[v]) { d2[v] = nd; q.push({v, nd}); }
            }
        }
        return elapsed(d2[n], time, change);
    }

private:
    // Walk `steps` edges obeying the light. Depart only on green, wait only when red.
    static int elapsed(int steps, int time, int change) {
        long long t = 0;
        for (int i = 0; i < steps; ++i) {
            if ((t / change) % 2 == 1) t = (t / change + 1) * change;   // red: wait for green
            t += time;
        }
        return (int)t;
    }
};

// ===== Approach 2: parity BFS. Time O(V + E), Space O(V + E).
// Any walk can be lengthened by 2 (step off an edge and back), and that is the only free move, so
// the set of achievable lengths is two arithmetic progressions: everything >= the shortest even walk
// with even length, and everything >= the shortest odd walk with odd length. Shortest walk of each
// parity is one BFS over states (vertex, length mod 2). With m1 = d1[n] the overall minimum and m2
// the minimum of the OTHER parity, the second smallest achievable length is min(m1 + 2, m2).
class SolutionParity {
public:
    int secondMinimum(int n, vector<vector<int>>& edges, int time, int change) {
        vector<vector<int>> adj(n + 1);
        for (const auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }

        const int INF = INT_MAX;
        vector<array<int, 2>> dist(n + 1, {INF, INF});
        dist[1][0] = 0;
        queue<pair<int, int>> q;
        q.push({1, 0});
        while (!q.empty()) {
            auto [u, p] = q.front();
            q.pop();
            int d = dist[u][p];
            for (int v : adj[u])
                if (dist[v][p ^ 1] == INF) { dist[v][p ^ 1] = d + 1; q.push({v, p ^ 1}); }
        }
        int a = dist[n][0], b = dist[n][1];
        int lo = min(a, b), hi = max(a, b);
        int steps = (hi == INF || lo + 2 <= hi) ? lo + 2 : hi;
        return elapsed(steps, time, change);
    }

private:
    static int elapsed(int steps, int time, int change) {
        long long t = 0;
        for (int i = 0; i < steps; ++i) {
            if ((t / change) % 2 == 1) t = (t / change + 1) * change;
            t += time;
        }
        return (int)t;
    }
};

// ===== Approach 3: "let every node be visited twice". WRONG. Counterexample only.
// The common miswrite: count pops per node and answer as soon as n pops for the second time. That
// counts second ARRIVALS, not second DISTINCT distances, so whenever n has two different shortest
// paths it returns the MINIMUM time instead of the second minimum. Both official samples have a
// unique shortest path to n and are passed by this code; the separating input is asserted below.
class SolutionVisitTwiceWRONG {
public:
    int secondMinimum(int n, vector<vector<int>>& edges, int time, int change) {
        vector<vector<int>> adj(n + 1);
        for (const auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<int> cnt(n + 1, 0);
        queue<pair<int, int>> q;
        q.push({1, 0});
        while (!q.empty()) {
            auto [u, d] = q.front();
            q.pop();
            ++cnt[u];
            if (u == n && cnt[u] == 2) return elapsed(d, time, change);
            if (cnt[u] > 2) continue;
            for (int v : adj[u]) if (cnt[v] < 2) q.push({v, d + 1});
        }
        return -1;
    }

private:
    static int elapsed(int steps, int time, int change) {
        long long t = 0;
        for (int i = 0; i < steps; ++i) {
            if ((t / change) % 2 == 1) t = (t / change + 1) * change;
            t += time;
        }
        return (int)t;
    }
};

#ifndef LEETCODE_SUBMIT
static int elapsedRef(int steps, int time, int change) {
    long long t = 0;
    for (int i = 0; i < steps; ++i) {
        if ((t / change) % 2 == 1) t = (t / change + 1) * change;
        t += time;
    }
    return (int)t;
}

// Oracle: reach[k][v] = "some walk of exactly k edges ends at v". Take the two smallest k that
// reach n. Valid for small n only; the cap must exceed 2n to be safe.
static int bruteSecond(int n, vector<vector<int>> edges, int time, int change, int cap) {
    vector<vector<int>> adj(n + 1);
    for (const auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    vector<char> cur(n + 1, 0), nxt(n + 1, 0);
    cur[1] = 1;
    vector<int> hits;
    for (int k = 1; k <= cap && (int)hits.size() < 2; ++k) {
        fill(nxt.begin(), nxt.end(), 0);
        for (int u = 1; u <= n; ++u) if (cur[u]) for (int v : adj[u]) nxt[v] = 1;
        cur = nxt;
        if (cur[n]) hits.push_back(k);
    }
    assert(hits.size() == 2);
    return elapsedRef(hits[1], time, change);
}

static void check(int n, vector<vector<int>> edges, int time, int change, int want) {
    auto a = edges, b = edges;
    assert(Solution().secondMinimum(n, a, time, change) == want);
    assert(SolutionParity().secondMinimum(n, b, time, change) == want);
}

int main() {
    check(5, {{1, 2}, {1, 3}, {1, 4}, {3, 4}, {4, 5}}, 3, 5, 13);   // sample 1
    check(2, {{1, 2}}, 3, 2, 11);                                   // sample 2, must revisit vertex 1

    {   // THE separating input for approach 3. Two distinct shortest paths 1-2-4 and 1-3-4, and the
        // graph is bipartite so no walk of 3 edges exists: the answer is the 4-edge walk. The
        // visit-twice BFS pops node 4 twice at distance 2 and reports the MINIMUM time instead.
        vector<vector<int>> e{{1, 2}, {1, 3}, {2, 4}, {3, 4}};
        check(4, e, 3, 5, 16);                       // elapsed(4) = 3, 6, wait to 10 then 13, 16
        auto g = e;
        int bad = SolutionVisitTwiceWRONG().secondMinimum(4, g, 3, 5);
        assert(bad == 6);                            // elapsed(2), i.e. the first minimum
        assert(bad != 16);
        // ...while it happens to be right on both official samples, which is the point:
        auto s1 = vector<vector<int>>{{1, 2}, {1, 3}, {1, 4}, {3, 4}, {4, 5}};
        assert(SolutionVisitTwiceWRONG().secondMinimum(5, s1, 3, 5) == 13);
        auto s2 = vector<vector<int>>{{1, 2}};
        assert(SolutionVisitTwiceWRONG().secondMinimum(2, s2, 3, 2) == 11);
    }

    // n == 2, the smallest legal graph, with the light never red (change >= time and t stays green)
    check(2, {{1, 2}}, 1, 1000, 3);                  // elapsed(3) = 1, 2, 3, all inside the first green
    // change == 1: the light flips every minute, so every departure at an odd minute waits
    check(2, {{1, 2}}, 1, 1, 5);                     // 3 edges: 0->1, red so 2->3, red so 4->5
    // a triangle: odd cycle, so the second minimum is d + 1 rather than d + 2
    check(3, {{1, 2}, {2, 3}, {1, 3}}, 5, 100, 10);  // d1[3] = 1, second = 2 edges, no wait yet
    // a path graph, bipartite: the second minimum must be d + 2
    check(4, {{1, 2}, {2, 3}, {3, 4}}, 2, 3, 14);    // 5 edges: 2, 4, wait to 6 -> 8, 10, wait to 12 -> 14

    {   // random connected graphs cross-checked against the exact-length oracle
        mt19937 rng(2045);
        for (int trial = 0; trial < 600; ++trial) {
            int n = 2 + (int)(rng() % 7);
            set<pair<int, int>> es;
            for (int v = 2; v <= n; ++v) {           // random spanning tree keeps it connected
                int u = 1 + (int)(rng() % (v - 1));
                es.insert({u, v});
            }
            int extra = (int)(rng() % 6);
            for (int k = 0; k < extra; ++k) {
                int u = 1 + (int)(rng() % n), v = 1 + (int)(rng() % n);
                if (u == v) continue;
                es.insert({min(u, v), max(u, v)});
            }
            vector<vector<int>> edges;
            for (auto [u, v] : es) edges.push_back({u, v});
            int time = 1 + (int)(rng() % 7), change = 1 + (int)(rng() % 7);
            int want = bruteSecond(n, edges, time, change, 4 * n + 8);
            check(n, edges, time, change, want);
        }
    }

    {   // n at the stated limit as a path 1-2-...-10000: d = 9999, bipartite so second = 10001 edges
        const int n = 10000;
        vector<vector<int>> edges;
        for (int i = 1; i < n; ++i) edges.push_back({i, i + 1});
        int want = elapsedRef(n + 1, 1000, 1000);
        assert(want == 20001000);                    // every departure after the first hits red
        check(n, edges, 1000, 1000, want);
    }

    {   // n = 10^4 with 2*10^4 edges, the stated edge limit: both approaches must agree and be fast
        const int n = 10000;
        set<pair<int, int>> es;
        mt19937 rng(7);
        for (int v = 2; v <= n; ++v) es.insert({1 + (int)(rng() % (v - 1)), v});
        while ((int)es.size() < 20000) {
            int u = 1 + (int)(rng() % n), v = 1 + (int)(rng() % n);
            if (u != v) es.insert({min(u, v), max(u, v)});
        }
        vector<vector<int>> edges;
        for (auto [u, v] : es) edges.push_back({u, v});
        auto a = edges, b = edges;
        int r1 = Solution().secondMinimum(n, a, 997, 13);
        int r2 = SolutionParity().secondMinimum(n, b, 997, 13);
        assert(r1 == r2 && r1 > 0);
    }
    puts("second-minimum-time-to-reach-destination: ok");
}
#endif
