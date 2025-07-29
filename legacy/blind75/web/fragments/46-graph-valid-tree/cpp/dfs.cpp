#include <cassert>
#include <stack>
#include <vector>

// a tree has exactly n-1 edges and is connected; the two together forbid a cycle
bool valid_tree(int n, const std::vector<std::vector<int>>& edges) {
    if (static_cast<int>(edges.size()) != n - 1) return false;   // too many -> cycle, too few -> forest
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
    return reached == n;                              // every node visited -> connected
}

int main() {
    assert(valid_tree(5, {{0, 1}, {0, 2}, {0, 3}, {1, 4}}) == true);   // star, a tree
    assert(valid_tree(5, {{0, 1}, {2, 3}, {1, 2}, {3, 4}}) == true);   // path, the anim example
    assert(valid_tree(5, {{0, 1}, {1, 2}, {2, 3}, {1, 3}}) == false);  // n-1 edges but a cycle + node 4 loose
    assert(valid_tree(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {0, 4}}) == false); // pentagon, n edges
    assert(valid_tree(4, {{0, 1}, {2, 3}}) == false);                  // forest, too few edges
    assert(valid_tree(1, {}) == true);                                 // single node, trivially a tree
    assert(valid_tree(2, {}) == false);                                // two loose nodes
    return 0;
}
