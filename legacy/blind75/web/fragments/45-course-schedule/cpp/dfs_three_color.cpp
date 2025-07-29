#include <vector>
#include <cassert>

// Three-color DFS cycle check. color: 0 white (unseen), 1 gray (on the current path), 2 black (done).
// A directed edge that lands on a gray node is a back edge, i.e. a cycle.
bool has_cycle(int c, const std::vector<std::vector<int>>& adj, std::vector<int>& color) {
    color[c] = 1;                          // gray: c is on the current dfs path
    for (const int nxt : adj[c]) {
        if (color[nxt] == 1) return true;  // back edge to a gray node = cycle
        if (color[nxt] == 0 && has_cycle(nxt, adj, color)) return true;
    }
    color[c] = 2;                          // black: c and everything it reaches are clean
    return false;
}

bool can_finish(int num_courses, const std::vector<std::vector<int>>& prereqs) {
    std::vector<std::vector<int>> adj(num_courses);
    for (const auto& p : prereqs) {
        adj[p[1]].push_back(p[0]);         // prereq p[1] unlocks course p[0]
    }
    std::vector<int> color(num_courses, 0);
    for (int c = 0; c < num_courses; ++c) {
        if (color[c] == 0 && has_cycle(c, adj, color)) return false;
    }
    return true;
}

int main() {
    assert(can_finish(2, {{1, 0}}) == true);
    assert(can_finish(2, {{1, 0}, {0, 1}}) == false);
    assert(can_finish(5, {{1, 0}, {2, 0}, {3, 1}, {3, 2}, {4, 3}}) == true);
    assert(can_finish(3, {}) == true);
    assert(can_finish(1, {}) == true);
    assert(can_finish(4, {{1, 0}, {2, 1}, {0, 2}}) == false);   // 0->1->2->0 cycle, course 3 isolated
    return 0;
}
