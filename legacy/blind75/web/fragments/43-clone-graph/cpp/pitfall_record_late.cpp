// PITFALL PROOF: records the copy AFTER the neighbor loop, so a cycle never
// finds the node in the map and re-clones forever. The displayed bug is only the
// misplaced done[node] = copy; a global allocation counter is PROOF
// INSTRUMENTATION that bails once copies blow past the real node count.
#include <cassert>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include <cstddef>

struct Node {
    int val;
    std::vector<Node*> neighbors;
};

int g_allocations = 0;            // PROOF INSTRUMENTATION, not part of the bug
const int alloc_guard = 50;       // far above any small test graph's node count

Node* dfs(Node* node, std::unordered_map<Node*, Node*>& done) {
    auto found = done.find(node);
    if (found != done.end()) return found->second;
    Node* copy = new Node{node->val, {}};
    if (++g_allocations > alloc_guard) throw std::runtime_error("explosion");  // guard only
    for (Node* nb : node->neighbors) {
        copy->neighbors.push_back(dfs(nb, done));
    }
    done[node] = copy;            // BUG: recorded too late, after the recursion
    return copy;
}

std::vector<Node*> build(const std::vector<std::vector<int>>& adj) {
    std::vector<Node*> nodes;
    for (std::size_t i = 0; i < adj.size(); ++i) {
        nodes.push_back(new Node{static_cast<int>(i) + 1, {}});
    }
    for (std::size_t i = 0; i < adj.size(); ++i) {
        for (const int nb : adj[i]) {
            nodes[i]->neighbors.push_back(nodes[nb - 1]);
        }
    }
    return nodes;
}

int main() {
    std::vector<Node*> g = build({{2}, {1}});   // 2-node cycle 1 <-> 2
    bool exploded = false;
    try {
        std::unordered_map<Node*, Node*> done;
        dfs(g[0], done);                        // leaks the runaway copies, expected
    } catch (const std::runtime_error&) {
        exploded = true;
    }
    assert(exploded);                           // only 2 real nodes, yet it never stops
    assert(g_allocations > 2);                  // it kept re-cloning the same two
    return 0;
}
