// PITFALL PROOF: find walks to the root with no path compression.
// Correct results, but a chain of unions builds a tall tree, so each find is O(V)
// and the run degrades toward O(V*E). The fix is one line: halve the path while climbing.
#include <cassert>
#include <vector>

// SLOW: no compression. Add parent[x] = parent[parent[x]]; before the climb to halve the path.
int find(std::vector<int>& parent, int x) {
    while (parent[x] != x) {
        x = parent[x];                            // walk to the root, path left untouched
    }
    return x;
}

bool valid_tree(int n, const std::vector<std::vector<int>>& edges) {
    std::vector<int> parent(n);
    for (int i = 0; i < n; ++i) parent[i] = i;
    int joined = 0;
    for (const auto& e : edges) {
        int ra = find(parent, e[0]);
        int rb = find(parent, e[1]);
        if (ra == rb) return false;
        parent[ra] = rb;
        ++joined;
    }
    return joined == n - 1;
}

int main() {
    // still correct, just not asymptotically ideal on adversarial union orders
    assert(valid_tree(5, {{0, 1}, {2, 3}, {1, 2}, {3, 4}}) == true);
    assert(valid_tree(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {0, 4}}) == false);
    assert(valid_tree(1, {}) == true);
    return 0;
}
