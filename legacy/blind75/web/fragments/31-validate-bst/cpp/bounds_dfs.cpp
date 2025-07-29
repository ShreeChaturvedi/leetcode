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

// each node must fall strictly inside (lo, hi), bounds carried as ancestor nodes
bool valid(TreeNode* node, TreeNode* lo, TreeNode* hi) {
    if (node == nullptr) {
        return true;
    }
    if (lo != nullptr && node->val <= lo->val) {
        return false;
    }
    if (hi != nullptr && node->val >= hi->val) {
        return false;
    }
    return valid(node->left, lo, node)
        && valid(node->right, node, hi);
}

bool is_valid_bst(TreeNode* root) {
    return valid(root, nullptr, nullptr);
}

int main() {
    const std::optional<int> _ = std::nullopt;
    const int LO = std::numeric_limits<int>::min();
    const int HI = std::numeric_limits<int>::max();

    TreeNode* a = build({2, 1, 3});
    assert(is_valid_bst(a));                                  // proper BST
    free_tree(a);

    TreeNode* b = build({5, 4, 6, _, _, 3, 7});              // trap: 3 sits under 6 but breaks 5
    assert(!is_valid_bst(b));
    free_tree(b);

    TreeNode* c = build({5, 1, 4, _, _, 3, 6});              // 4 is a right child of 5 yet 4 < 5
    assert(!is_valid_bst(c));
    free_tree(c);

    TreeNode* d = build({1, 1});                             // strict, equal keys fail
    assert(!is_valid_bst(d));
    free_tree(d);

    TreeNode* e = build({1});                                // single node
    assert(is_valid_bst(e));
    free_tree(e);

    TreeNode* f = build({});                                 // empty tree is trivially valid
    assert(is_valid_bst(f));
    free_tree(f);

    // extreme values: pointer bounds stay correct where INT_MIN/INT_MAX sentinels break
    TreeNode* g = build({0, LO, HI});
    assert(is_valid_bst(g));
    free_tree(g);

    return 0;
}
