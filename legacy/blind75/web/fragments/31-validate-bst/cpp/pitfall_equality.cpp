// PITFALL PROOF: strict BST, but bounds compared with < and > instead of <= and >=.
// Compiles clean, wrong result. A node equal to its bound slips through, so
// duplicate keys are accepted when the BST is strict.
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

// BUG: < and > allow a child to equal its bound
bool valid(TreeNode* node, TreeNode* lo, TreeNode* hi) {
    if (node == nullptr) return true;
    if (lo && node->val < lo->val) return false;   // should be <=
    if (hi && node->val > hi->val) return false;   // should be >=
    return valid(node->left, lo, node)
        && valid(node->right, node, hi);
}

int main() {
    // [1,1]: left child equals the root, a strict BST must reject it.
    // Correct answer false, this returns true.
    TreeNode* d = build({1, 1});
    assert(valid(d, nullptr, nullptr));      // wrong: equal key accepted
    free_tree(d);
    return 0;
}
