#include <cassert>
#include <cstddef>
#include <optional>
#include <queue>
#include <utility>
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

// level-order snapshot, trailing nulls trimmed, for structural comparison
std::vector<std::optional<int>> serialize(const TreeNode* root) {
    std::vector<std::optional<int>> out;
    std::queue<const TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        const TreeNode* node = q.front();
        q.pop();
        if (node == nullptr) {
            out.push_back(std::nullopt);
            continue;
        }
        out.push_back(node->val);
        q.push(node->left);
        q.push(node->right);
    }
    while (!out.empty() && !out.back().has_value()) {
        out.pop_back();
    }
    return out;
}

void free_tree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

// BFS: swap each node's children as it comes off the queue
TreeNode* invert(TreeNode* root) {
    if (root == nullptr) {
        return nullptr;
    }
    std::queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();
        std::swap(node->left, node->right);
        if (node->left != nullptr) {
            q.push(node->left);
        }
        if (node->right != nullptr) {
            q.push(node->right);
        }
    }
    return root;
}

int main() {
    using V = std::vector<std::optional<int>>;

    TreeNode* a = invert(build({4, 2, 7, 1, 3, 6, 9}));
    assert((serialize(a) == V{4, 7, 2, 9, 6, 3, 1}));
    free_tree(a);

    TreeNode* b = invert(build({2, 1, 3}));
    assert((serialize(b) == V{2, 3, 1}));
    free_tree(b);

    TreeNode* c = invert(build({1}));            // single node
    assert((serialize(c) == V{1}));
    free_tree(c);

    TreeNode* d = invert(build({}));             // empty tree
    assert(d == nullptr);
    free_tree(d);

    return 0;
}
