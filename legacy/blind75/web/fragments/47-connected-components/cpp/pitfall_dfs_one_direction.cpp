// PITFALL PROOF: dfs count with an adjacency list built one direction per undirected edge.
// Compiles clean, wrong result: a component the dfs cannot traverse back through is over-counted.
#include <cassert>
#include <vector>

void dfs(int node, const std::vector<std::vector<int>>& adj, std::vector<bool>& seen) {
    seen[node] = true;
    for (const int nxt : adj[node]) {
        if (!seen[nxt]) dfs(nxt, adj, seen);
    }
}

// BUG: undirected edge, but only adj[e[0]] -> e[1] is pushed, never the reverse
int count_components(int n, const std::vector<std::vector<int>>& edges) {
    std::vector<std::vector<int>> adj(n);
    for (const auto& e : edges) {
        adj[e[0]].push_back(e[1]);   // missing adj[e[1]].push_back(e[0])
    }
    std::vector<bool> seen(n, false);
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (!seen[i]) {
            ++count;
            dfs(i, adj, seen);
        }
    }
    return count;
}

int main() {
    // undirected path 0-1-2 is one component, but the one-way edges 1->0 and 2->1
    // leave 0, 1, 2 each starting a fresh dfs, so the count comes out as 3
    assert(count_components(3, {{1, 0}, {2, 1}}) == 3);
    return 0;
}
