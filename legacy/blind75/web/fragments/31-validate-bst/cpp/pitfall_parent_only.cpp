// PITFALL PROOF: compares each node only to its two immediate children.
// Compiles clean, wrong result. The trap tree passes because no ancestor bound
// is carried down: node 3 is a legal left child of 6 but breaks node 5's floor.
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

// BUG: no inherited bound, only the node against its own children
bool valid(TreeNode* node) {
    if (node == nullptr) return true;
    if (node->left && node->left->val >= node->val) return false;
    if (node->right && node->right->val <= node->val) return false;
    return valid(node->left) && valid(node->right);
}

int main() {
    const std::optional<int> _ = std::nullopt;
    // trap tree [5,4,6,null,null,3,7]: correct answer is false, this returns true.
    TreeNode* b = build({5, 4, 6, _, _, 3, 7});
    assert(valid(b));                        // wrong: 3 breaks node 5's bound, undetected
    free_tree(b);
    return 0;
}
