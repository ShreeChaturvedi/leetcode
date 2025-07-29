// PITFALL PROOF: 0-based counter compared to 1-indexed k, checked before the bump.
// Compiles clean, wrong result. The check first matches at the (k+1)th node, so
// on the animated tree with k = 3 it returns 4 instead of 3.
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

// BUG: count starts at 0, k is 1-indexed, and the compare runs before ++count
void inorder(TreeNode* node, int k, int& count, int& answer) {
    if (node == nullptr) {
        return;
    }
    inorder(node->left, k, count, answer);
    if (count == k) {
        answer = node->val;
    }
    ++count;
    inorder(node->right, k, count, answer);
}

int kth_smallest_buggy(TreeNode* root, int k) {
    int count = 0, answer = 0;
    inorder(root, k, count, answer);
    return answer;
}

int main() {
    const std::optional<int> _ = std::nullopt;
    TreeNode* t = build({5, 3, 6, 2, 4, _, _, 1});    // inorder 1..6, kth for k = 3 is 3

    assert(kth_smallest_buggy(t, 3) == 4);             // wrong: returns the (k+1)th
    assert(kth_smallest_buggy(t, 1) == 2);             // wrong: returns the 2nd, not the 1st

    free_tree(t);
    return 0;
}
