// PITFALL PROOF: the inner loop is bounded by a live q.size() instead of a value
// frozen once per level. Compiles clean, wrong result. The intended bug: q.size()
// moves as nodes pop and children push, so the loop no longer matches one level and
// the rows come out mis-grouped.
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

// BUG: the loop bound re-reads q.size() every check, so it drifts off the level
std::vector<std::vector<int>> level_order(TreeNode* root) {
    std::vector<std::vector<int>> rows;
    if (root == nullptr) {
        return rows;
    }
    std::queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        std::vector<int> row;
        for (std::size_t i = 0; i < q.size(); ++i) {   // size re-read each check
            TreeNode* node = q.front();
            q.pop();
            row.push_back(node->val);
            if (node->left != nullptr) q.push(node->left);
            if (node->right != nullptr) q.push(node->right);
        }
        rows.push_back(row);
    }
    return rows;
}

int main() {
    using R = std::vector<std::vector<int>>;

    // correct grouping is {{3}, {9, 20}, {15, 7}}; the drifting bound mis-splits it
    TreeNode* a = build({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    assert((level_order(a) == R{{3, 9}, {20, 15}, {7}}));
    free_tree(a);

    return 0;
}
