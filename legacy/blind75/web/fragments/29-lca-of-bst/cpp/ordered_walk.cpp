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

// build a tree from a level-order list, std::nullopt marks an absent child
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

// locate a real node by value, the targets p and q are nodes in the tree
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

// walk down the BST, an ordered compare steers each step
TreeNode* lca(TreeNode* root, TreeNode* p, TreeNode* q) {
    TreeNode* cur = root;
    while (cur != nullptr) {
        if (p->val < cur->val && q->val < cur->val) {
            cur = cur->left;         // both smaller, answer is left
        } else if (p->val > cur->val && q->val > cur->val) {
            cur = cur->right;        // both larger, answer is right
        } else {
            return cur;              // split point, this is the LCA
        }
    }
    return nullptr;                  // unreachable when p and q exist
}

int main() {
    // BST: 6 has children 2 and 8, 2 has 0 and 4, 8 has 7 and 9, 4 has 3 and 5.
    TreeNode* root = build({6, 2, 8, 0, 4, 7, 9, std::nullopt, std::nullopt, 3, 5});

    assert(lca(root, find(root, 2), find(root, 8))->val == 6);   // split at the root
    assert(lca(root, find(root, 3), find(root, 5))->val == 4);   // go left, go right, split
    assert(lca(root, find(root, 2), find(root, 4))->val == 2);   // p is an ancestor of q
    assert(lca(root, find(root, 0), find(root, 9))->val == 6);   // opposite ends split at root
    assert(lca(root, find(root, 7), find(root, 9))->val == 8);   // both larger, then split
    free_tree(root);

    // edge: smallest legal tree, root with one child, root is the ancestor
    TreeNode* small = build({2, 1});
    assert(lca(small, find(small, 1), find(small, 2))->val == 2);
    free_tree(small);

    return 0;
}
