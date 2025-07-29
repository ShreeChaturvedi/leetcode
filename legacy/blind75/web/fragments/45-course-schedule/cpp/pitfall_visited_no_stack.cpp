#include <vector>
#include <cassert>

// PITFALL PROOF: one visited flag, no on-path (gray) state. Compiles clean, wrong result.
// Once a node is visited it is treated as safe forever, so a back edge onto a node that is
// still on the current path is never recognized. Real cycles slip through as "finishable".
bool dfs(int c, const std::vector<std::vector<int>>& adj, std::vector<bool>& visited) {
    if (visited[c]) return false;          // BUG: a revisit is assumed safe, no cycle reported
    visited[c] = true;
    for (const int nxt : adj[c]) {
        if (dfs(nxt, adj, visited)) return true;
    }
    return false;
}

bool can_finish(int num_courses, const std::vector<std::vector<int>>& prereqs) {
    std::vector<std::vector<int>> adj(num_courses);
    for (const auto& p : prereqs) {
        adj[p[1]].push_back(p[0]);
    }
    std::vector<bool> visited(num_courses, false);
    for (int c = 0; c < num_courses; ++c) {
        if (dfs(c, adj, visited)) return false;
    }
    return true;
}

int main() {
    // 0 -> 1 -> 0 is a cycle, so the real answer is false. The single visited flag stops the
    // recursion but never flags the back edge, so this wrongly reports the schedule finishable.
    assert(can_finish(2, {{1, 0}, {0, 1}}) == true);
    return 0;
}
