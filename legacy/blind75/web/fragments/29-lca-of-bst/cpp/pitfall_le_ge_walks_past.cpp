// PITFALL PROOF: uses <= and >= at the branches. Compiles clean, wrong result
// whenever the current node equals p or q, because an equal value is counted as
// "on that side" and the walk descends past the answer.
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

TreeNode* find(TreeNode* root, int key) {
    TreeNode* cur = root;
    while (cur != nullptr && cur->val != key) {
        cur = key < cur->val ? cur->left : cur->right;
    }
    return cur;
}

void free_tree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

// BUG: <= and >= let an equal value pass through the branch, so the walk steps
// past a node that equals p or q instead of returning it
TreeNode* lca(TreeNode* root, TreeNode* p, TreeNode* q) {
    TreeNode* cur = root;
    while (cur != nullptr) {
        if (p->val <= cur->val && q->val <= cur->val) {
            cur = cur->left;
        } else if (p->val >= cur->val && q->val >= cur->val) {
            cur = cur->right;
        } else {
            return cur;
        }
    }
    return nullptr;
}

int main() {
    TreeNode* root = build({6, 2, 8, 0, 4, 7, 9, std::nullopt, std::nullopt, 3, 5});

    // p = 2 is an ancestor of q = 4, so the LCA is node 2. The buggy walk goes
    // 6 -> 2 -> right into 4 -> left into 3, and returns node 3 instead.
    assert(lca(root, find(root, 2), find(root, 4))->val == 3);

    free_tree(root);
    return 0;
}
