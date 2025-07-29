#include <algorithm>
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

// depth = 1 self + the deeper of the two subtrees
int max_depth(TreeNode* root) {
    if (root == nullptr) {
        return 0;                        // empty subtree adds no depth
    }
    int left = max_depth(root->left);    // depth of the left subtree
    int right = max_depth(root->right);  // depth of the right subtree
    return 1 + std::max(left, right);    // this node plus the deeper side
}

int main() {
    TreeNode* a = build({3, 9, 20, std::nullopt, std::nullopt, 15, 7});
    assert(max_depth(a) == 3);
    free_tree(a);

    TreeNode* b = build({1, std::nullopt, 2});
    assert(max_depth(b) == 2);
    free_tree(b);

    TreeNode* c = build({7});                 // single node, depth 1 not 0
    assert(max_depth(c) == 1);
    free_tree(c);

    TreeNode* d = build({});                  // empty tree
    assert(max_depth(d) == 0);
    free_tree(d);

    // left-leaning chain 1 -> 2 -> 3, height equals node count
    TreeNode* e = build({1, 2, std::nullopt, 3});
    assert(max_depth(e) == 3);
    free_tree(e);

    return 0;
}
