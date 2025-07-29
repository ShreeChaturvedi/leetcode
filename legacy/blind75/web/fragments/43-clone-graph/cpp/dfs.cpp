#include <cassert>
#include <vector>
#include <unordered_map>
#include <cstddef>

struct Node {
    int val;
    std::vector<Node*> neighbors;
};

// clone map doubles as visited: record old -> new BEFORE recursing, so a cycle
// back to a node becomes a lookup instead of a re-clone or an infinite descent.
Node* dfs(Node* node, std::unordered_map<Node*, Node*>& done) {
    auto found = done.find(node);
    if (found != done.end()) return found->second;   // already cloned
    Node* copy = new Node{node->val, {}};             // make the copy
    done[node] = copy;                                // record BEFORE recursing
    for (Node* nb : node->neighbors) {
        copy->neighbors.push_back(dfs(nb, done));     // recurse, then wire
    }
    return copy;
}

Node* clone_graph(Node* node) {
    if (node == nullptr) return nullptr;
    std::unordered_map<Node*, Node*> done;
    return dfs(node, done);
}

// ---- test scaffolding ----

// build a graph on vals 1..n from a 1-indexed adjacency list; returns node 1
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

// deep-copy check: values and structure match, every clone node is a distinct
// pointer, and a re-seen original maps to the SAME clone (proving the map worked).
bool same_deep_copy(Node* o, Node* c, std::unordered_map<Node*, Node*>& seen) {
    if (o == nullptr || c == nullptr) return o == c;
    auto it = seen.find(o);
    if (it != seen.end()) return it->second == c;
    if (o == c) return false;                          // must be a fresh node
    if (o->val != c->val) return false;
    if (o->neighbors.size() != c->neighbors.size()) return false;
    seen[o] = c;
    for (std::size_t i = 0; i < o->neighbors.size(); ++i) {
        if (!same_deep_copy(o->neighbors[i], c->neighbors[i], seen)) return false;
    }
    return true;
}

std::size_t count_nodes(Node* entry) {
    if (entry == nullptr) return 0;
    std::unordered_map<Node*, bool> seen;
    std::vector<Node*> stack{entry};
    while (!stack.empty()) {
        Node* n = stack.back(); stack.pop_back();
        if (seen.count(n)) continue;
        seen[n] = true;
        for (Node* nb : n->neighbors) stack.push_back(nb);
    }
    return seen.size();
}

void free_graph(Node* entry) {
    if (entry == nullptr) return;
    std::unordered_map<Node*, bool> seen;
    std::vector<Node*> stack{entry}, all;
    while (!stack.empty()) {
        Node* n = stack.back(); stack.pop_back();
        if (seen.count(n)) continue;
        seen[n] = true; all.push_back(n);
        for (Node* nb : n->neighbors) stack.push_back(nb);
    }
    for (Node* n : all) delete n;
}

int main() {
    // example: 4-node cycle [[2,4],[1,3],[2,4],[1,3]]
    {
        std::vector<Node*> g = build({{2, 4}, {1, 3}, {2, 4}, {1, 3}});
        Node* c = clone_graph(g[0]);
        std::unordered_map<Node*, Node*> seen;
        assert(same_deep_copy(g[0], c, seen));
        assert(count_nodes(c) == 4);
        free_graph(g[0]);
        free_graph(c);
    }
    // two-node graph [[2],[1]]
    {
        std::vector<Node*> g = build({{2}, {1}});
        Node* c = clone_graph(g[0]);
        std::unordered_map<Node*, Node*> seen;
        assert(same_deep_copy(g[0], c, seen));
        assert(count_nodes(c) == 2);
        free_graph(g[0]);
        free_graph(c);
    }
    // edge case: single node, no neighbors [[]]
    {
        std::vector<Node*> g = build({{}});
        Node* c = clone_graph(g[0]);
        assert(c != g[0]);
        assert(c->val == 1);
        assert(c->neighbors.empty());
        free_graph(g[0]);
        free_graph(c);
    }
    // edge case: null entry
    {
        assert(clone_graph(nullptr) == nullptr);
    }
    return 0;
}
