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

// inorder visits a BST in increasing order, so remember the previous node
bool inorder(TreeNode* node, TreeNode*& prev) {
    if (node == nullptr) {
        return true;
    }
    if (!inorder(node->left, prev)) {
        return false;
    }
    if (prev != nullptr && node->val <= prev->val) {
        return false;
    }
    prev = node;
    return inorder(node->right, prev);
}

bool is_valid_bst(TreeNode* root) {
    TreeNode* prev = nullptr;
    return inorder(root, prev);
}

int main() {
    const std::optional<int> _ = std::nullopt;
    const int LO = std::numeric_limits<int>::min();
    const int HI = std::numeric_limits<int>::max();

    TreeNode* a = build({2, 1, 3});
    assert(is_valid_bst(a));
    free_tree(a);

    TreeNode* b = build({5, 4, 6, _, _, 3, 7});             // trap tree
    assert(!is_valid_bst(b));
    free_tree(b);

    TreeNode* c = build({5, 1, 4, _, _, 3, 6});
    assert(!is_valid_bst(c));
    free_tree(c);

    TreeNode* d = build({1, 1});                            // equal keys fail
    assert(!is_valid_bst(d));
    free_tree(d);

    TreeNode* e = build({1});
    assert(is_valid_bst(e));
    free_tree(e);

    TreeNode* f = build({});                                // empty is valid
    assert(is_valid_bst(f));
    free_tree(f);

    TreeNode* g = build({0, LO, HI});                       // extreme values, no sentinel used
    assert(is_valid_bst(g));
    free_tree(g);

    return 0;
}
