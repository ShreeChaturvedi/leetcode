// PITFALL PROOF: reassigns root->left, then reads it back for root->right.
// Compiles clean, wrong result. The bug is purely logical: the second call
// inverts the subtree we just wrote into left, not the original left.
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

std::vector<std::optional<int>> serialize(const TreeNode* root) {
    std::vector<std::optional<int>> out;
    std::queue<const TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        const TreeNode* node = q.front();
        q.pop();
        if (node == nullptr) {
            out.push_back(std::nullopt);
            continue;
        }
        out.push_back(node->val);
        q.push(node->left);
        q.push(node->right);
    }
    while (!out.empty() && !out.back().has_value()) {
        out.pop_back();
    }
    return out;
}

// BUG: overwrites root->left before saving it, so root->right reads the new value
TreeNode* invert(TreeNode* root) {
    if (root == nullptr) {
        return nullptr;
    }
    root->left = invert(root->right);
    root->right = invert(root->left);   // left already points at the inverted right
    return root;
}

int main() {
    using V = std::vector<std::optional<int>>;
    // [4,2,7]: both children of 4 end up pointing at node 7, node 2 is lost.
    // Correct inversion would be [4,7,2]. Tree is leaked (aliased node forbids free).
    TreeNode* a = invert(build({4, 2, 7}));
    assert((serialize(a) == V{4, 7, 7}));
    return 0;
}
