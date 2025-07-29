// PITFALL PROOF: a leaf shortcut returns 0 instead of 1. Compiles clean, wrong result.
// The intended bug: treating a leaf as depth 0 counts edges, not nodes, so every
// answer comes out one short and a single node reports 0.
#include <algorithm>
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

void free_tree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

// BUG: a leaf returns 0, counting edges instead of nodes
int max_depth(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    if (root->left == nullptr && root->right == nullptr) {
        return 0;                   // a leaf, treated as depth 0
    }
    return 1 + std::max(max_depth(root->left), max_depth(root->right));
}

int main() {
    // correct depth is 3, the leaf shortcut drops every deepest node's own count
    TreeNode* a = build({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    assert(max_depth(a) == 2);
    free_tree(a);

    // correct depth is 1, a single node is a leaf so it wrongly reports 0
    TreeNode* c = build({7});
    assert(max_depth(c) == 0);
    free_tree(c);

    return 0;
}
