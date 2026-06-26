// populating-next-right-pointers-in-each-node | LC 116 | Medium
// https://leetcode.com/problems/populating-next-right-pointers-in-each-node/
// Approaches: 1) walk each level using the next pointers built on the level above, O(1) space <- primary
//             2) BFS with a queue, O(n) space, the version the follow-up asks you to beat
//             3) recursion, O(1) auxiliary by the problem's own accounting (implicit stack is free)
// The tree is PERFECT: every node has either two children or none, and all leaves share a level. That
// is the only reason approach 1 is this short. It lets you say "cur->left and cur->right both exist"
// without a null check, and it means walking the next-chain of a level reaches every node on it. LC
// 117 drops the perfect guarantee and the same code stops working.
//
// The follow-up is the whole point. A queue-based BFS is O(width) = O(n/2) space and is trivially
// correct; the interesting solution notices that once level d is threaded, level d+1 can be threaded
// by walking level d left to right with no extra storage:
//     cur->left->next  = cur->right                        (siblings)
//     cur->right->next = cur->next ? cur->next->left : 0   (across the cousin boundary, using the
//                                                           next pointer built on the PREVIOUS pass)
// The order matters: you must finish threading a level before descending, which is why the outer loop
// keeps a `leftmost` handle rather than recursing down immediately.
#include <bits/stdc++.h>
using namespace std;

// LeetCode supplies this; it is here so the file compiles standalone.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;
    Node() : val(0), left(NULL), right(NULL), next(NULL) {}
    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}
    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};

// ===== Approach 1: level-by-level using the next pointers already built. Time O(n), Space O(1).
// PRIMARY. This is the follow-up answer: no queue, no recursion, two pointers.
class Solution {
public:
    Node* connect(Node* root) {
        Node* leftmost = root;
        while (leftmost && leftmost->left) {              // stop once the level below is empty
            for (Node* cur = leftmost; cur; cur = cur->next) {
                cur->left->next = cur->right;             // perfect tree: both children exist
                if (cur->next) cur->right->next = cur->next->left;
            }
            leftmost = leftmost->left;
        }
        return root;
    }
};

// ===== Approach 2: BFS with an explicit queue. Time O(n), Space O(n) for the widest level.
// The obvious first answer and the one the follow-up rules out. Kept because the derivation from it
// to approach 1 is the lesson: the queue exists only to know "who is to my right", and the next
// pointers on the level above already answer that.
class SolutionBFS {
public:
    Node* connect(Node* root) {
        if (!root) return root;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            int levelSize = (int)q.size();
            Node* prev = nullptr;
            for (int i = 0; i < levelSize; ++i) {
                Node* n = q.front();
                q.pop();
                if (prev) prev->next = n;                 // link within the level only
                prev = n;
                if (n->left) q.push(n->left);
                if (n->right) q.push(n->right);
            }
            prev->next = nullptr;                         // last node of the level
        }
        return root;
    }
};

// ===== Approach 3: recursion. Time O(n), Space O(h) implicit, which the follow-up explicitly counts
// as free. Same two assignments as approach 1, done top-down: a node wires its own two children and
// the seam to its right neighbour's left child, then recurses. It relies on root->next already being
// set when the call happens, which pre-order guarantees.
class SolutionRecursive {
public:
    Node* connect(Node* root) {
        if (!root || !root->left) return root;
        root->left->next = root->right;
        root->right->next = root->next ? root->next->left : nullptr;
        connect(root->left);
        connect(root->right);
        return root;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {

// Build a perfect tree of `depth` levels with values 1..2^depth-1 in level order, next all null.
Node* buildPerfect(int depth, vector<Node*>& pool) {
    if (depth == 0) return nullptr;
    int total = (1 << depth) - 1;
    vector<Node*> nodes(total);
    for (int i = 0; i < total; ++i) {
        nodes[i] = new Node(i + 1);
        pool.push_back(nodes[i]);
    }
    for (int i = 0; i < total; ++i) {
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < total) nodes[i]->left = nodes[l];
        if (r < total) nodes[i]->right = nodes[r];
    }
    return nodes[0];
}

// Serialize exactly the way the problem's output does: walk each level via next, '#' ends a level.
// Reaching a level by descending leftmost only works if the next chain is right, so this doubles as
// the correctness check.
string serialize(Node* root) {
    string out;
    for (Node* level = root; level; level = level->left) {
        for (Node* cur = level; cur; cur = cur->next) {
            out += to_string(cur->val);
            out += ",";
        }
        out += "#,";
    }
    return out;
}

// Independent check: every node's next must be the node immediately right of it on its level, taken
// from a plain level-order traversal of the STRUCTURE (children pointers only), never from next.
void checkAgainstLevelOrder(Node* root, int depth) {
    if (!root) return;
    vector<Node*> level{root};
    for (int d = 0; d < depth; ++d) {
        for (size_t i = 0; i < level.size(); ++i) {
            Node* want = i + 1 < level.size() ? level[i + 1] : nullptr;
            assert(level[i]->next == want);
        }
        vector<Node*> nxt;
        for (Node* n : level) {
            if (n->left) nxt.push_back(n->left);
            if (n->right) nxt.push_back(n->right);
        }
        if (nxt.empty()) break;
        level.swap(nxt);
    }
}

void clearNext(Node* n) {
    if (!n) return;
    n->next = nullptr;
    clearNext(n->left);
    clearNext(n->right);
}

}  // namespace

int main() {
    vector<Node*> pool;

    // Sample 1: root = [1,2,3,4,5,6,7] serializes as [1,#,2,3,#,4,5,6,7,#].
    {
        Node* root = buildPerfect(3, pool);
        Solution().connect(root);
        assert(serialize(root) == "1,#,2,3,#,4,5,6,7,#,");
        checkAgainstLevelOrder(root, 3);
    }
    // Sample 2: the empty tree. All three approaches must accept null and return null.
    {
        assert(Solution().connect(nullptr) == nullptr);
        assert(SolutionBFS().connect(nullptr) == nullptr);
        assert(SolutionRecursive().connect(nullptr) == nullptr);
    }

    // Single node: next stays null, nothing to link.
    {
        Node* root = buildPerfect(1, pool);
        assert(Solution().connect(root) == root);
        assert(root->next == nullptr);
        assert(serialize(root) == "1,#,");
    }
    // Two levels, the smallest case where a sibling link exists.
    {
        Node* root = buildPerfect(2, pool);
        Solution().connect(root);
        assert(serialize(root) == "1,#,2,3,#,");
        assert(root->left->next == root->right);
        assert(root->right->next == nullptr);
    }

    // The cousin seam: at depth 3, node 5's next must be node 6, which are children of DIFFERENT
    // parents. A solution that only links siblings gets every other link right and this one wrong.
    {
        Node* root = buildPerfect(3, pool);
        Solution().connect(root);
        Node* five = root->left->right;
        Node* six = root->right->left;
        assert(five->val == 5 && six->val == 6);
        assert(five->next == six);
        assert(root->right->right->next == nullptr);      // last of its level
    }

    // All three approaches must agree, at every depth up to the stated maximum. The node count is
    // capped at 2^12 - 1 = 4095, which is a perfect tree of 12 levels.
    {
        for (int depth = 1; depth <= 12; ++depth) {
            Node* a = buildPerfect(depth, pool);
            Node* b = buildPerfect(depth, pool);
            Node* c = buildPerfect(depth, pool);
            Solution().connect(a);
            SolutionBFS().connect(b);
            SolutionRecursive().connect(c);
            string want = serialize(a);
            assert(serialize(b) == want);
            assert(serialize(c) == want);
            checkAgainstLevelOrder(a, depth);
            checkAgainstLevelOrder(b, depth);
            checkAgainstLevelOrder(c, depth);
            assert(a->next == nullptr);                   // the root has no right neighbour
        }
    }

    // n at the stated limit, 2^12 - 1 = 4095 nodes: the last level must be a chain of 2048 nodes
    // ending in null, and the leftmost leaf must be reachable from the root by 11 left-descents.
    {
        Node* root = buildPerfect(12, pool);
        Solution().connect(root);
        Node* level = root;
        for (int d = 0; d < 11; ++d) level = level->left;
        int count = 0;
        for (Node* cur = level; cur; cur = cur->next) ++count;
        assert(count == 2048);
        assert(count == (1 << 11));
        // Values on the bottom level run 2048..4095 left to right.
        int expect = 2048;
        for (Node* cur = level; cur; cur = cur->next) assert(cur->val == expect++);
        assert(expect == 4096);
    }

    // Running connect twice must be idempotent: it is a no-op on an already-threaded tree, and it
    // must also work when the pointers are wiped back to null.
    {
        Node* root = buildPerfect(5, pool);
        Solution().connect(root);
        string want = serialize(root);
        Solution().connect(root);
        assert(serialize(root) == want);
        clearNext(root);
        Solution().connect(root);
        assert(serialize(root) == want);
    }

    // Negative and duplicate values are allowed (-1000 <= val <= 1000); connect must not look at val.
    {
        Node* d = new Node(-1000), *e = new Node(-1000);
        Node* r = new Node(0, d, e, nullptr);
        pool.push_back(d); pool.push_back(e); pool.push_back(r);
        Solution().connect(r);
        assert(d->next == e && e->next == nullptr && r->next == nullptr);
    }

    for (Node* n : pool) delete n;
    puts("populating-next-right-pointers-in-each-node: ok");
}
#endif
