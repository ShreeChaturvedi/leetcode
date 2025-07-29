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

void free_tree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

// one row per level: freeze the queue size, drain exactly that many
std::vector<std::vector<int>> level_order(TreeNode* root) {
    std::vector<std::vector<int>> rows;
    if (root == nullptr) {
        return rows;                         // empty tree, no rows
    }
    std::queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        std::size_t level = q.size();        // freeze this level's width
        std::vector<int> row;
        for (std::size_t i = 0; i < level; ++i) {
            TreeNode* node = q.front();
            q.pop();
            row.push_back(node->val);
            if (node->left != nullptr) q.push(node->left);
            if (node->right != nullptr) q.push(node->right);
        }
        rows.push_back(row);                 // one finished level
    }
    return rows;
}

int main() {
    using R = std::vector<std::vector<int>>;

    TreeNode* a = build({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    assert((level_order(a) == R{{3}, {9, 20}, {15, 7}}));
    free_tree(a);

    TreeNode* b = build({1});                // single node -> one row
    assert((level_order(b) == R{{1}}));
    free_tree(b);

    TreeNode* c = build({});                 // empty tree -> no rows
    assert(level_order(c).empty());
    free_tree(c);

    // left-leaning chain 1 -> 2 -> 3: each level holds exactly one node
    TreeNode* d = build({1, 2, std::nullopt, 3});
    assert((level_order(d) == R{{1}, {2}, {3}}));
    free_tree(d);

    // full three-level tree, widths 1, 2, 4
    TreeNode* e = build({1, 2, 3, 4, 5, 6, 7});
    assert((level_order(e) == R{{1}, {2, 3}, {4, 5, 6, 7}}));
    free_tree(e);

    return 0;
}
