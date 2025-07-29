// PITFALL PROOF: checks connectivity only, skips the n-1 edge count guard.
// Compiles clean, wrong result: a connected graph with a cycle is called a tree.
#include <cassert>
#include <stack>
#include <vector>

// BUG: DFS proves connectivity, not acyclicity; without the edge-count guard a cycle slips through
bool valid_tree(int n, const std::vector<std::vector<int>>& edges) {
    std::vector<std::vector<int>> adj(n);
    for (const auto& e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);
    }
    std::vector<bool> seen(n, false);
    std::stack<int> stk;
    stk.push(0);
    seen[0] = true;
    int reached = 1;
    while (!stk.empty()) {
        int node = stk.top();
        stk.pop();
        for (const int nb : adj[node]) {
            if (seen[nb]) continue;
            seen[nb] = true;
            ++reached;
            stk.push(nb);
        }
    }
    return reached == n;   // connected, but the missing edge-count check lets a cycle pass
}

int main() {
    // triangle: connected and reaches all 3 nodes, but has a cycle -> a real tree check returns false
    assert(valid_tree(3, {{0, 1}, {1, 2}, {0, 2}}) == true);   // proves the bug: should be false
    return 0;
}
