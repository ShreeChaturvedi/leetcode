// PITFALL PROOF: declares a match on equal anchor values, skipping the full
// structural check. Compiles clean, wrong result.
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

// BUG: a matching value is treated as a full subtree match
bool is_subtree(TreeNode* root, TreeNode* sub) {
    if (root == nullptr) {
        return false;
    }
    if (root->val == sub->val) {
        return true;                   // same value here, call it a match
    }
    return is_subtree(root->left, sub)
        || is_subtree(root->right, sub);
}

int main() {
    using V = std::vector<std::optional<int>>;
    const std::optional<int> N = std::nullopt;

    // correct answer is false (node 2 has an extra child 0), but node 4's value
    // alone matches sub's root, so the buggy scan reports true.
    TreeNode* r = build(V{3, 4, 5, 1, 2, N, N, N, N, 0});
    TreeNode* s = build(V{4, 1, 2});
    assert(is_subtree(r, s) == true);   // WRONG: the real answer is false

    free_tree(r);
    free_tree(s);
    return 0;
}
