#include <cassert>
#include <vector>

// parent[i] is i's set root; find walks up, halving the path as it climbs
int find(std::vector<int>& parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];   // halving: hop to grandparent
        x = parent[x];
    }
    return x;
}

// valid tree iff no edge closes a cycle and n-1 edges merge all nodes into one set
bool valid_tree(int n, const std::vector<std::vector<int>>& edges) {
    std::vector<int> parent(n);
    for (int i = 0; i < n; ++i) parent[i] = i;    // each node its own root
    int joined = 0;                               // edges that merged two sets
    for (const auto& e : edges) {
        int ra = find(parent, e[0]);
        int rb = find(parent, e[1]);
        if (ra == rb) return false;               // shared root: this edge is a cycle
        parent[ra] = rb;                          // union the two sets
        ++joined;
    }
    return joined == n - 1;                        // n-1 merges -> exactly one component
}

int main() {
    assert(valid_tree(5, {{0, 1}, {0, 2}, {0, 3}, {1, 4}}) == true);   // star, a tree
    assert(valid_tree(5, {{0, 1}, {2, 3}, {1, 2}, {3, 4}}) == true);   // path, the anim example
    assert(valid_tree(5, {{0, 1}, {1, 2}, {2, 3}, {1, 3}}) == false);  // cycle 1-2-3, node 4 loose
    assert(valid_tree(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {0, 4}}) == false); // pentagon cycle, the anim hypothetical
    assert(valid_tree(4, {{0, 1}, {2, 3}}) == false);                  // forest, no cycle but disconnected
    assert(valid_tree(1, {}) == true);                                 // single node
    assert(valid_tree(2, {{0, 1}}) == true);                           // one edge, two nodes
    assert(valid_tree(2, {}) == false);                                // two loose nodes
    return 0;
}
