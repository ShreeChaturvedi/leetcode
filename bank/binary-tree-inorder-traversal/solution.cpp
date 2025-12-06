// binary-tree-inorder-traversal | LC 94 | Easy | https://leetcode.com/problems/binary-tree-inorder-traversal/
// Approaches: 1) recursion, O(n) time O(h) stack  2) explicit stack, O(n) / O(h)  <- primary
//             3) Morris threading, O(n) time and O(1) space
// Inorder is left, node, right. The iterative version is the one worth owning: it is the shape
// every "iterator over a BST" follow-up wants.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 2: explicit stack. Time O(n), Space O(h). PRIMARY.
// The stack holds the ancestors whose value has not been emitted yet. Descend left pushing every
// node; when you cannot go left, the top of the stack is the next node in order, so pop it, emit
// it, and move to its right subtree. Each node is pushed and popped exactly once.
class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> out;
        vector<TreeNode*> st;
        TreeNode* cur = root;
        while (cur || !st.empty()) {
            while (cur) { st.push_back(cur); cur = cur->left; }
            cur = st.back();
            st.pop_back();
            out.push_back(cur->val);
            cur = cur->right;
        }
        return out;
    }
};

// ===== Approach 1: recursion. Time O(n), Space O(h) on the call stack.
class SolutionRec {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> out;
        go(root, out);
        return out;
    }

private:
    void go(TreeNode* n, vector<int>& out) {
        if (!n) return;
        go(n->left, out);
        out.push_back(n->val);
        go(n->right, out);
    }
};

// ===== Approach 3: Morris threading. Time O(n), Space O(1). Mutates the tree, then restores it.
// Before descending into a left subtree, wire the subtree's rightmost node's null right pointer
// back to the current node. Finishing the left subtree then walks that thread back up for free.
// The second visit to a node finds the thread already there, which is the signal to unwire it and
// emit. Every edge is walked at most twice, so it is still O(n) despite the inner rightmost search.
class SolutionMorris {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> out;
        TreeNode* cur = root;
        while (cur) {
            if (!cur->left) {                       // nothing to the left, emit and go right
                out.push_back(cur->val);
                cur = cur->right;
                continue;
            }
            TreeNode* pred = cur->left;
            while (pred->right && pred->right != cur) pred = pred->right;
            if (!pred->right) {                     // first visit: thread it and descend left
                pred->right = cur;
                cur = cur->left;
            } else {                                // second visit: unthread, emit, go right
                pred->right = nullptr;
                out.push_back(cur->val);
                cur = cur->right;
            }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// Build from a LeetCode level-order array; -1000 stands in for null (outside the -100..100 range).
static TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == -1000) return nullptr;
    vector<TreeNode*> nodes;
    for (int v : a) nodes.push_back(v == -1000 ? nullptr : new TreeNode(v));
    size_t child = 1;
    for (size_t i = 0; i < nodes.size() && child < nodes.size(); ++i) {
        if (!nodes[i]) continue;
        if (child < nodes.size()) nodes[i]->left = nodes[child++];
        if (child < nodes.size()) nodes[i]->right = nodes[child++];
    }
    return nodes[0];
}
static void check(const vector<int>& level, vector<int> want) {
    assert(Solution().inorderTraversal(build(level)) == want);
    assert(SolutionRec().inorderTraversal(build(level)) == want);
    TreeNode* t = build(level);
    assert(SolutionMorris().inorderTraversal(t) == want);
    assert(SolutionMorris().inorderTraversal(t) == want);   // Morris must leave the tree restored
}
int main() {
    check({1, -1000, 2, 3}, {1, 3, 2});                // sample 1
    check({}, {});                                     // sample 2, empty tree
    check({1}, {1});                                   // sample 3, single node
    check({-100, 100}, {100, -100});                   // value bounds, left-only child
    check({1, 2, -1000, 3, -1000, 4}, {4, 3, 2, 1});   // left spine, depth 4
    {                                                  // right spine of 100 nodes, the stated max
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        vector<int> want{0};
        for (int i = 1; i < 100; ++i) {
            cur->right = new TreeNode(i % 101 - 50);
            cur = cur->right;
            want.push_back(i % 101 - 50);
        }
        assert(Solution().inorderTraversal(root) == want);
        assert(SolutionMorris().inorderTraversal(root) == want);
    }
    {                                                  // BST: inorder must come out sorted
        vector<int> level{50, 25, 75, 12, 37, 62, 87};
        check(level, {12, 25, 37, 50, 62, 75, 87});
    }
    puts("binary-tree-inorder-traversal: ok");
}
#endif
