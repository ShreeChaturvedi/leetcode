// PITFALL PROOF: BFS bumps depth once per node instead of once per level.
// Compiles clean, wrong result. The intended bug: it returns the node count, not
// the number of levels.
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

// BUG: depth grows once per popped node, so it counts nodes, not levels
int max_depth(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    std::queue<TreeNode*> q;
    q.push(root);
    int depth = 0;
    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();
        ++depth;                        // bumped once per node
        if (node->left != nullptr) q.push(node->left);
        if (node->right != nullptr) q.push(node->right);
    }
    return depth;
}

int main() {
    // correct depth is 3, this returns the 5-node count instead
    TreeNode* a = build({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    assert(max_depth(a) == 5);
    free_tree(a);

    // correct depth is 3, this returns the 4-node count instead
    TreeNode* b = build({1, 2, 3, 4});
    assert(max_depth(b) == 4);
    free_tree(b);

    return 0;
}
