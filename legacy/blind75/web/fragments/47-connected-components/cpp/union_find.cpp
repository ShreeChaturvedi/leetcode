#include <cassert>
#include <vector>

// find with path halving: climb to the root, flattening the path on the way
int find(std::vector<int>& parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];   // hop x up to its grandparent
        x = parent[x];
    }
    return x;
}

// start at n groups, drop the count when an edge unites two different roots
int count_components(int n, const std::vector<std::vector<int>>& edges) {
    std::vector<int> parent(n);
    for (int i = 0; i < n; ++i) parent[i] = i;   // every node its own root
    int count = n;
    for (const auto& e : edges) {
        int ra = find(parent, e[0]);
        int rb = find(parent, e[1]);
        if (ra == rb) continue;          // already one group, edge changes nothing
        parent[ra] = rb;                 // union: hang a's root under b's
        --count;                         // two groups merged into one
    }
    return count;
}

int main() {
    // animation example: {0,1,2} and {3,4,5}, with a redundant edge 0-2
    assert(count_components(6, {{0, 1}, {1, 2}, {0, 2}, {3, 4}, {4, 5}}) == 2);
    // {0,1,2} and {3,4}
    assert(count_components(5, {{0, 1}, {1, 2}, {3, 4}}) == 2);
    // a chain collapses everything into one component
    assert(count_components(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}}) == 1);
    // edge case: no edges, every node isolated
    assert(count_components(4, {}) == 4);
    // edge case: a single node
    assert(count_components(1, {}) == 1);
    return 0;
}
