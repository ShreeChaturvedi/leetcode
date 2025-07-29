// PITFALL PROOF: pushes the ORIGINAL neighbors onto the copy instead of their
// clones. Compiles clean; a value-only comparison would pass, but the "clone"
// shares nodes with the input graph.
#include <cassert>
#include <vector>
#include <unordered_map>
#include <cstddef>

struct Node {
    int val;
    std::vector<Node*> neighbors;
};

Node* dfs(Node* node, std::unordered_map<Node*, Node*>& done) {
    auto found = done.find(node);
    if (found != done.end()) return found->second;
    Node* copy = new Node{node->val, {}};
    done[node] = copy;
    for (Node* nb : node->neighbors) {
        copy->neighbors.push_back(nb);   // BUG: pushes the original, not dfs(nb, done)
    }
    return copy;
}

Node* clone_graph(Node* node) {
    if (node == nullptr) return nullptr;
    std::unordered_map<Node*, Node*> done;
    return dfs(node, done);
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
    std::vector<Node*> g = build({{2, 4}, {1, 3}, {2, 4}, {1, 3}});
    Node* c = clone_graph(g[0]);
    assert(c != g[0]);                // the entry copy is a fresh node...
    assert(c->val == 1);              // ...its value matches...
    assert(c->neighbors[0] == g[1]);  // ...yet it points straight back into the original graph
    assert(c->neighbors[1] == g[3]);
    delete c;                         // c is the only node actually cloned
    for (Node* n : g) delete n;
    return 0;
}
