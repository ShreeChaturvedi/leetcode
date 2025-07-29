// PITFALL PROOF: --count runs on every edge, not only when roots differ.
// Compiles clean, wrong result: a redundant edge over-counts the merges.
#include <cassert>
#include <vector>

int find(std::vector<int>& parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

// BUG: no ra != rb gate, so the redundant edge 0-2 still decrements the count
int count_components(int n, const std::vector<std::vector<int>>& edges) {
    std::vector<int> parent(n);
    for (int i = 0; i < n; ++i) parent[i] = i;
    int count = n;
    for (const auto& e : edges) {
        int ra = find(parent, e[0]);
        int rb = find(parent, e[1]);
        parent[ra] = rb;
        --count;                 // one decrement per edge
    }
    return count;
}

int main() {
    // real answer is 2, but the redundant edge 0-2 also fires --count, giving 1
    assert(count_components(6, {{0, 1}, {1, 2}, {0, 2}, {3, 4}, {4, 5}}) == 1);
    return 0;
}
