// PITFALL PROOF: the general binary-tree LCA. It returns the correct node, so
// the asserts pass, but it recurses into BOTH subtrees and visits every node,
// O(n) time and O(h) stack. It throws away the BST order that would let an
// ordered walk pick one child per step and finish in O(h) with no recursion.
#include <cassert>
#include <cstddef>
#include <optional>
#include <queue>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* build(const std::vector<std::optional<int>>& vals) {
    if (vals.empty() || !vals[0].has_value()) {
        return nullptr;
    }
    TreeNode* root = new TreeNode{*vals[0], nullptr, nullptr};
    std::queue<TreeNode*> q;
    q.push(root);
    std::size_t i = 1;
    while (!q.empty() && i < vals.size()) {
        TreeNode* node = q.front();
        q.pop();
        if (i < vals.size() && vals[i].has_value()) {
            node->left = new TreeNode{*vals[i], nullptr, nullptr};
            q.push(node->left);
        }
        ++i;
        if (i < vals.size() && vals[i].has_value()) {
            node->right = new TreeNode{*vals[i], nullptr, nullptr};
            q.push(node->right);
        }
        ++i;
    }
    return root;
}

TreeNode* find(TreeNode* root, int key) {
    TreeNode* cur = root;
    while (cur != nullptr && cur->val != key) {
        cur = key < cur->val ? cur->left : cur->right;
    }
    return cur;
}

void free_tree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

// SLOW: ignores the BST order, searches both sides of every node
TreeNode* lca(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (root == nullptr || root == p || root == q) {
        return root;
    }
    TreeNode* l = lca(root->left, p, q);
    TreeNode* r = lca(root->right, p, q);
    if (l != nullptr && r != nullptr) {
        return root;
    }
    return l != nullptr ? l : r;
}

int main() {
    TreeNode* root = build({6, 2, 8, 0, 4, 7, 9, std::nullopt, std::nullopt, 3, 5});

    assert(lca(root, find(root, 2), find(root, 8))->val == 6);
    assert(lca(root, find(root, 3), find(root, 5))->val == 4);
    assert(lca(root, find(root, 2), find(root, 4))->val == 2);   // p ancestor of q

    free_tree(root);
    return 0;
}
