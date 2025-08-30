// clone-graph | LC 133 | Medium | https://leetcode.com/problems/clone-graph/
// Approaches: 1) DFS + old->new hash map O(V+E)  <- primary  2) BFS + the same map
// The map is not an optimisation, it IS the algorithm: it both dedupes and terminates the walk.
// Create the copy and record it BEFORE recursing into neighbours, or a 2-cycle recurses forever.
#include <bits/stdc++.h>
using namespace std;

// LeetCode supplies this. Keep it when pasting only if the editor's copy is commented out.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() : val(0), neighbors(vector<Node*>()) {}
    Node(int _val) : val(_val), neighbors(vector<Node*>()) {}
    Node(int _val, vector<Node*> _neighbors) : val(_val), neighbors(_neighbors) {}
};

// ===== Approach 1: recursive DFS. Time O(V+E), Space O(V). PRIMARY.
// V <= 100, so recursion depth is bounded and safe here.
class Solution {
    unordered_map<Node*, Node*> made;                     // original -> clone
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;                        // adjList = [] , the empty graph
        auto it = made.find(node);
        if (it != made.end()) return it->second;
        Node* copy = new Node(node->val);
        made[node] = copy;                                // register first, THEN recurse
        for (Node* nb : node->neighbors)
            copy->neighbors.push_back(cloneGraph(nb));
        return copy;
    }
};

// ===== Approach 2: BFS. Time O(V+E), Space O(V). Same map, explicit queue.
// Worth having for the "graph is 10^5 nodes deep" variant where the recursion would overflow.
class SolutionBFS {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> made;
        made[node] = new Node(node->val);
        queue<Node*> q;
        q.push(node);
        while (!q.empty()) {
            Node* cur = q.front(); q.pop();
            for (Node* nb : cur->neighbors) {
                if (!made.count(nb)) {                    // first sighting: clone it and queue it
                    made[nb] = new Node(nb->val);
                    q.push(nb);
                }
                made[cur]->neighbors.push_back(made[nb]); // wire the edge every time, cloned or not
            }
        }
        return made[node];
    }
};

#ifndef LEETCODE_SUBMIT
// Build the graph LeetCode's adjacency-list format describes: adjList[i] holds the 1-indexed
// neighbours of the node with val == i+1. Returns node 1, or nullptr for an empty list.
static Node* build(const vector<vector<int>>& adjList) {
    if (adjList.empty()) return nullptr;
    vector<Node*> nodes;
    for (size_t i = 0; i < adjList.size(); ++i) nodes.push_back(new Node((int)i + 1));
    for (size_t i = 0; i < adjList.size(); ++i)
        for (int nb : adjList[i]) nodes[i]->neighbors.push_back(nodes[nb - 1]);
    return nodes[0];
}

// Read the clone back out as an adjacency list, and assert along the way that it shares no pointer
// with the original. A "clone" that returns the input passes a naive structural check.
static vector<vector<int>> dump(Node* root, const set<Node*>& forbidden) {
    map<int, vector<int>> out;
    if (!root) return {};
    set<Node*> seen{root};
    vector<Node*> st{root};
    while (!st.empty()) {
        Node* v = st.back(); st.pop_back();
        assert(!forbidden.count(v));                      // never an original node
        for (Node* nb : v->neighbors) {
            out[v->val].push_back(nb->val);
            if (seen.insert(nb).second) st.push_back(nb);
        }
        out[v->val];                                      // make sure isolated nodes appear
    }
    vector<vector<int>> res;
    for (auto& [val, nbs] : out) {
        auto v = nbs;
        sort(v.begin(), v.end());
        res.push_back(v);
    }
    return res;
}

static void check(vector<vector<int>> adjList) {
    for (int impl = 0; impl < 2; ++impl) {
        Node* orig = build(adjList);
        set<Node*> originals;
        if (orig) {                                       // collect every original pointer
            vector<Node*> st{orig};
            originals.insert(orig);
            while (!st.empty()) {
                Node* v = st.back(); st.pop_back();
                for (Node* nb : v->neighbors)
                    if (originals.insert(nb).second) st.push_back(nb);
            }
        }
        Node* copy = impl ? SolutionBFS().cloneGraph(orig) : Solution().cloneGraph(orig);
        assert(dump(copy, originals) == adjList);
        assert((copy == nullptr) == (orig == nullptr));
    }
}

int main() {
    check({{2, 4}, {1, 3}, {2, 4}, {1, 3}});              // sample 1, a 4-cycle
    check({{}});                                          // sample 2, one node, no neighbours
    check({});                                            // sample 3, empty graph -> nullptr
    check({{2}, {1}});                                    // two nodes, one edge: the infinite-loop trap
    {                                                     // complete graph on 5 nodes, every node
        vector<vector<int>> adj(5);                       // reachable from every other
        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 5; ++j)
                if (i != j) adj[i].push_back(j + 1);
        check(adj);
    }
    {                                                     // 100 nodes, the stated maximum: a path
        int n = 100;                                      // 1-2-3-...-100. Recursion is 100 deep.
        vector<vector<int>> adj(n);
        for (int i = 0; i < n; ++i) {
            if (i > 0) adj[i].push_back(i);               // val of node i-1
            if (i + 1 < n) adj[i].push_back(i + 2);       // val of node i+1
        }
        check(adj);
    }
    puts("clone-graph: ok");
}
#endif
