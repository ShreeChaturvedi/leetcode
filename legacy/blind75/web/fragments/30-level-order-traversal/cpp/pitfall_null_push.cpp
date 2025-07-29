// PITFALL PROOF: children are pushed without a null check. Compiles clean, crashes
// at runtime. The intended bug: null children pile onto the queue, then a later
// q.front()->val dereferences a null pointer. Running this segfaults by design, it
// is not meant to pass an assert. That crash IS the missing null guard.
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

// BUG: pushes node->left and node->right unconditionally, nulls included
std::vector<std::vector<int>> level_order(TreeNode* root) {
    std::vector<std::vector<int>> rows;
    if (root == nullptr) {
        return rows;
    }
    std::queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        std::size_t level = q.size();
        std::vector<int> row;
        for (std::size_t i = 0; i < level; ++i) {
            TreeNode* node = q.front();
            q.pop();
            row.push_back(node->val);   // SIGSEGV once node is a pushed nullptr
            q.push(node->left);         // pushed without a null check
            q.push(node->right);        // pushed without a null check
        }
        rows.push_back(row);
    }
    return rows;
}

int main() {
    // node 9's two null children get queued, then popped and dereferenced
    TreeNode* a = build({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    level_order(a);   // crashes before returning
    return 0;
}
