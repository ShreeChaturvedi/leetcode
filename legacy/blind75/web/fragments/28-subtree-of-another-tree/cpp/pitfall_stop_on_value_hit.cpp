// PITFALL PROOF: stops the scan on the first value hit whose same_tree fails,
// instead of recursing into both subtrees. Compiles clean, wrong result.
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

bool same_tree(TreeNode* a, TreeNode* b) {
    if (a == nullptr || b == nullptr) {
        return a == b;
    }
    if (a->val != b->val) {
        return false;
    }
    return same_tree(a->left, b->left)
        && same_tree(a->right, b->right);
}

// BUG: a value hit whose same_tree fails abandons the scan below this node
bool is_subtree(TreeNode* root, TreeNode* sub) {
    if (root == nullptr) {
        return false;
    }
    if (same_tree(root, sub)) {
        return true;
    }
    if (root->val == sub->val) {
        return false;                  // shape did not match, give up here
    }
    return is_subtree(root->left, sub)
        || is_subtree(root->right, sub);
}

int main() {
    using V = std::vector<std::optional<int>>;
    const std::optional<int> N = std::nullopt;

    // root: a value-4 node (no right child) sits above the true value-4 anchor,
    // shaped as 4 -> left 4 -> (left 1, right 2). same_tree at the top 4 fails,
    // but its value matches sub's 4, so the buggy scan gives up before it ever
    // reaches the lower 4 that actually anchors sub.
    TreeNode* r = build(V{4, 4, N, 1, 2});
    TreeNode* s = build(V{4, 1, 2});
    assert(is_subtree(r, s) == false);  // WRONG: the lower 4 anchors a real match, answer is true

    free_tree(r);
    free_tree(s);
    return 0;
}
