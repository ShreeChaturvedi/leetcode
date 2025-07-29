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

// does sub match the tree rooted right here, value and shape?
bool same_tree(TreeNode* a, TreeNode* b) {
    if (a == nullptr || b == nullptr) {
        return a == b;                 // both null match, one null fails
    }
    if (a->val != b->val) {
        return false;                  // values differ, stop
    }
    return same_tree(a->left, b->left)
        && same_tree(a->right, b->right);
}

// try sub as an anchor at every node of root
bool is_subtree(TreeNode* root, TreeNode* sub) {
    if (root == nullptr) {
        return false;                  // ran off root, no anchor left
    }
    if (same_tree(root, sub)) {
        return true;                   // anchor here matches sub
    }
    return is_subtree(root->left, sub)
        || is_subtree(root->right, sub);
}

int main() {
    using V = std::vector<std::optional<int>>;
    const std::optional<int> N = std::nullopt;

    // example 1: sub anchors at node 4
    TreeNode* r1 = build(V{3, 4, 5, 1, 2});
    TreeNode* s1 = build(V{4, 1, 2});
    assert(is_subtree(r1, s1) == true);

    // example 2: node 2 carries an extra child 0, so no anchor matches
    TreeNode* r2 = build(V{3, 4, 5, 1, 2, N, N, N, N, 0});
    TreeNode* s2 = build(V{4, 1, 2});
    assert(is_subtree(r2, s2) == false);

    // repeated values: the anchor sits below the root, not at it
    TreeNode* r3 = build(V{1, 1});
    TreeNode* s3 = build(V{1});
    assert(is_subtree(r3, s3) == true);

    // edge: sub larger than root can never fit
    TreeNode* r4 = build(V{1});
    TreeNode* s4 = build(V{1, 2});
    assert(is_subtree(r4, s4) == false);

    // edge: the whole tree equals sub
    TreeNode* r5 = build(V{1, 2, 3});
    TreeNode* s5 = build(V{1, 2, 3});
    assert(is_subtree(r5, s5) == true);

    free_tree(r1); free_tree(s1);
    free_tree(r2); free_tree(s2);
    free_tree(r3); free_tree(s3);
    free_tree(r4); free_tree(s4);
    free_tree(r5); free_tree(s5);
    return 0;
}
