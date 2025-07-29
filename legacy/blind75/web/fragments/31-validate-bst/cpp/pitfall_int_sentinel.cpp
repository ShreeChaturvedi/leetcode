// PITFALL PROOF: int bounds seeded with INT_MIN / INT_MAX.
// Compiles clean, wrong result. A node holding INT_MIN fails node->val <= lo on
// the very first compare, because lo starts at INT_MIN. No sentinel is wider than
// the value range. Pointer bounds (nullptr means absent) dodge this entirely.
#include <cassert>
#include <cstddef>
#include <limits>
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

// BUG: sentinels collide with real boundary values
bool valid(TreeNode* node, int lo, int hi) {
    if (node == nullptr) return true;
    if (node->val <= lo || node->val >= hi) return false;
    return valid(node->left, lo, node->val)
        && valid(node->right, node->val, hi);
}

int main() {
    const std::optional<int> _ = std::nullopt;
    const int LO = std::numeric_limits<int>::min();
    const int HI = std::numeric_limits<int>::max();

    // [0, INT_MIN, INT_MAX] is a valid BST, but the left child == lo and the
    // right child == hi, so both compares fire. Correct answer true, this is false.
    TreeNode* g = build({0, LO, HI});
    assert(!valid(g, LO, HI));               // wrong: extreme values collide with the sentinels
    free_tree(g);
    return 0;
}
