// reconstruct-itinerary | LC 332 | Hard | https://leetcode.com/problems/reconstruct-itinerary/
// Approaches: 1) Hierholzer, post-order DFS emitting on the way back out, O(E log E)  <- primary
//             2) lexicographic DFS WITH backtracking, correct but exponential in the worst case
//             3) the same lexicographic DFS WITHOUT backtracking: wrong, kept to pin down why
// Restated: the tickets are directed edges and "use every ticket exactly once" is an Eulerian path
// starting at JFK. Among all Eulerian paths, return the lexicographically smallest.
//
// Why plain greedy is wrong. Take the locally smallest outgoing edge at every step and you can walk
// into a dead end with tickets still in hand. tickets = [[JFK,KUL],[JFK,NRT],[NRT,JFK]]: KUL < NRT
// so greedy flies JFK -> KUL and is stranded, because KUL has no outgoing ticket and two tickets are
// unused. The Eulerian path is JFK -> NRT -> JFK -> KUL. Both official samples are Eulerian circuits
// where every vertex has out-degree == in-degree, so greedy never strands on them; the failure needs
// the input above. It is asserted below against SolutionGreedyWRONG.
//
// Why Hierholzer is right. In a graph with an Eulerian path the only vertex you can get stuck at is
// the path's end vertex (the one with out-degree = in-degree - 1; every other vertex you enter still
// has an unused way out by a degree-parity argument). So a vertex with no unused edges left is
// necessarily the LAST vertex of the remaining route: append it to the output and back up. That is
// exactly post-order. Reversing the emission order at the end turns it into the itinerary. Because
// each vertex's edges are consumed in sorted order, the result is the smallest such path.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Hierholzer, iterative. Time O(E log E) for the sort, Space O(E). PRIMARY.
// The stack holds the current partial walk. Push the smallest unused edge out of the top; when the
// top has none left, pop it into the route. `next[u]` is a cursor into u's sorted destination list,
// so every edge is consumed once and the whole traversal is linear after sorting.
class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        unordered_map<string, vector<string>> adj;
        for (const auto& t : tickets) adj[t[0]].push_back(t[1]);
        for (auto& [u, vs] : adj) sort(vs.begin(), vs.end());
        unordered_map<string, size_t> next;

        vector<string> st{"JFK"}, route;
        route.reserve(tickets.size() + 1);
        while (!st.empty()) {
            const string& u = st.back();
            auto it = adj.find(u);
            if (it != adj.end() && next[u] < it->second.size()) {
                string v = it->second[next[u]++];   // copy first: st.push_back may reallocate
                st.push_back(std::move(v));
            } else {
                route.push_back(st.back());
                st.pop_back();
            }
        }
        reverse(route.begin(), route.end());
        return route;
    }
};

// ===== Approach 2: lexicographic DFS with backtracking. Time O(E!) worst case, Space O(E).
// Try destinations in sorted order; if the branch cannot consume every remaining ticket, undo the
// ticket and try the next destination. The first complete itinerary found is the smallest one, since
// choices are explored in lexicographic order. Passes at E <= 300 in practice but has no real bound.
// Kept because it is the honest brute force Hierholzer is the fix for, and it is the test oracle.
class SolutionBacktrack {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        total = (int)tickets.size();
        adj.clear();
        for (const auto& t : tickets) adj[t[0]].push_back({t[1], false});
        for (auto& [u, vs] : adj) sort(vs.begin(), vs.end());
        route.assign(1, "JFK");
        dfs("JFK");
        return route;
    }

private:
    map<string, vector<pair<string, bool>>> adj;   // (destination, used)
    vector<string> route;
    int total = 0;

    bool dfs(const string& u) {
        if ((int)route.size() == total + 1) return true;
        auto it = adj.find(u);
        if (it == adj.end()) return false;
        for (auto& e : it->second) {
            if (e.second) continue;
            e.second = true;
            route.push_back(e.first);
            if (dfs(route.back())) return true;
            route.pop_back();
            e.second = false;
        }
        return false;
    }
};

// ===== Approach 3: greedy, no backtracking. WRONG. Kept only as the counterexample.
// Always fly the alphabetically first unused ticket out of the current airport and never undo it.
// Returns a truncated itinerary the moment it strands. See the header for the input that does it.
class SolutionGreedyWRONG {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        map<string, multiset<string>> adj;
        for (const auto& t : tickets) adj[t[0]].insert(t[1]);
        vector<string> route{"JFK"};
        for (;;) {
            auto it = adj.find(route.back());
            if (it == adj.end() || it->second.empty()) break;
            string nxt = *it->second.begin();
            it->second.erase(it->second.begin());
            route.push_back(nxt);
        }
        return route;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<string>> tickets, vector<string> want) {
    auto a = tickets, b = tickets;
    assert(Solution().findItinerary(a) == want);
    assert(SolutionBacktrack().findItinerary(b) == want);
}
int main() {
    check({{"MUC", "LHR"}, {"JFK", "MUC"}, {"SFO", "SJC"}, {"LHR", "SFO"}},
          {"JFK", "MUC", "LHR", "SFO", "SJC"});                         // sample 1
    check({{"JFK", "SFO"}, {"JFK", "ATL"}, {"SFO", "ATL"}, {"ATL", "JFK"}, {"ATL", "SFO"}},
          {"JFK", "ATL", "JFK", "SFO", "ATL", "SFO"});                  // sample 2

    {   // THE separating input: greedy strands at KUL, Hierholzer routes through NRT first.
        // Neither official sample distinguishes them, so this case is the reason for approach 3.
        vector<vector<string>> t{{"JFK", "KUL"}, {"JFK", "NRT"}, {"NRT", "JFK"}};
        vector<string> want{"JFK", "NRT", "JFK", "KUL"};
        check(t, want);
        auto g = t;
        auto bad = SolutionGreedyWRONG().findItinerary(g);
        assert(bad != want);
        assert((bad == vector<string>{"JFK", "KUL"}));                  // stranded with 2 tickets left
    }

    check({{"JFK", "AAA"}}, {"JFK", "AAA"});                            // single ticket, E == 1
    check({{"JFK", "AAA"}, {"JFK", "AAA"}, {"AAA", "JFK"}},
          {"JFK", "AAA", "JFK", "AAA"});                                // duplicate tickets are legal
    check({{"JFK", "AAA"}, {"AAA", "JFK"}, {"JFK", "AAA"}, {"AAA", "JFK"}},
          {"JFK", "AAA", "JFK", "AAA", "JFK"});                         // an Eulerian circuit
    check({{"JFK", "SFO"}, {"SFO", "JFK"}, {"JFK", "ATL"}, {"ATL", "SFO"}, {"SFO", "ATL"},
           {"ATL", "JFK"}, {"JFK", "ATL"}},
          {"JFK", "ATL", "JFK", "ATL", "SFO", "JFK", "SFO", "ATL"});    // two edges JFK->ATL,
                                                                        // and the path ENDS at ATL
                                                                        // (out 2, in 3), not at JFK

    {   // random walks: any walk from JFK is an Eulerian path of the edge set it induces, so
        // shuffling those edges gives a legal input. Hierholzer must match the backtracking oracle.
        mt19937 rng(332);
        const vector<string> ports{"JFK", "AAA", "BBB", "CCC"};
        for (int trial = 0; trial < 400; ++trial) {
            int len = 1 + (int)(rng() % 8);
            vector<vector<string>> t;
            string cur = "JFK";
            for (int k = 0; k < len; ++k) {
                string nxt;
                do { nxt = ports[rng() % ports.size()]; } while (nxt == cur);   // from != to
                t.push_back({cur, nxt});
                cur = nxt;
            }
            shuffle(t.begin(), t.end(), rng);
            auto a = t, b = t;
            auto got = Solution().findItinerary(a);
            assert((int)got.size() == len + 1);
            assert(got == SolutionBacktrack().findItinerary(b));
        }
    }

    {   // E at the stated limit, 300: JFK out and back to 150 distinct hubs, all lexically < JFK.
        // Hierholzer must interleave them in sorted order; a stack-free greedy would also work here,
        // which is why the KUL/NRT case above is the one that matters.
        vector<vector<string>> t;
        vector<string> want{"JFK"};
        for (int i = 0; i < 150; ++i) {
            string code = "A";
            code += char('A' + i / 26);
            code += char('A' + i % 26);
            t.push_back({"JFK", code});
            t.push_back({code, "JFK"});
            want.push_back(code);
            want.push_back("JFK");
        }
        shuffle(t.begin(), t.end(), mt19937(1));
        assert(Solution().findItinerary(t) == want);
        assert((int)want.size() == 301);
    }

    {   // a 300-ticket path graph, the deepest possible recursion: iterative Hierholzer must not
        // care. AAA -> AAB -> ... with JFK spliced in at the front.
        vector<vector<string>> t;
        vector<string> want{"JFK"};
        string prev = "JFK";
        for (int i = 0; i < 300; ++i) {
            string code = "B";
            code += char('A' + i / 26);
            code += char('A' + i % 26);
            t.push_back({prev, code});
            want.push_back(code);
            prev = code;
        }
        shuffle(t.begin(), t.end(), mt19937(2));
        assert(Solution().findItinerary(t) == want);
    }
    puts("reconstruct-itinerary: ok");
}
#endif
