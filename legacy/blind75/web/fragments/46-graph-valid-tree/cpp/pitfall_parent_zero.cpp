// PITFALL PROOF: seeds parent[i] to 0 instead of i.
// Compiles clean, wrong result: every node shares root 0, so the first edge reads as a cycle.
#include <cassert>
#include <vector>

int find(std::vector<int>& parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

bool valid_tree(int n, const std::vector<std::vector<int>>& edges) {
    std::vector<int> parent(n, 0);                // BUG: should be parent[i] = i
    int joined = 0;
    for (const auto& e : edges) {
        int ra = find(parent, e[0]);
        int rb = find(parent, e[1]);
        if (ra == rb) return false;               // every node resolves to 0, so this fires at once
        parent[ra] = rb;
        ++joined;
    }
    return joined == n - 1;
}

int main() {
    // a genuine tree, but node 0 and node 1 both resolve to root 0, so the first edge looks like a cycle
    assert(valid_tree(3, {{0, 1}, {1, 2}}) == false);   // proves the bug: should be true
    return 0;
}
