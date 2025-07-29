// PITFALL PROOF: the skip guards on the raw node labels, not on their roots.
// Compiles clean, wrong result: only self-loops are skipped, redundant edges are not.
#include <cassert>
#include <vector>

int find(std::vector<int>& parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

// BUG: compares e[0] and e[1] (node labels) instead of ra and rb (their roots)
int count_components(int n, const std::vector<std::vector<int>>& edges) {
    std::vector<int> parent(n);
    for (int i = 0; i < n; ++i) parent[i] = i;
    int count = n;
    for (const auto& e : edges) {
        int ra = find(parent, e[0]);
        int rb = find(parent, e[1]);
        if (e[0] == e[1]) continue;   // skip self-loops only
        parent[ra] = rb;
        --count;
    }
    return count;
}

int main() {
    // 0-2 is redundant but e[0] != e[1], so the guard misses it and count falls to 1
    assert(count_components(6, {{0, 1}, {1, 2}, {0, 2}, {3, 4}, {4, 5}}) == 1);
    return 0;
}
