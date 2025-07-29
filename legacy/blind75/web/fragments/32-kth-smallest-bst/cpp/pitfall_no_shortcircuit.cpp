// PITFALL PROOF: ticks k down correctly but never propagates the found flag.
// Compiles clean, returns the right value, but walks every node. O(n), not
// O(h + k). The correct version stops the moment k hits 0. Proven by counting
// how many nodes each version actually visits on the same tree.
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

// BUG: records the kth but keeps recursing right, so it never short-circuits
void inorder_bug(TreeNode* node, int& k, int& answer, std::size_t& visits) {
    if (node == nullptr) {
        return;
    }
    inorder_bug(node->left, k, answer, visits);
    ++visits;
    if (--k == 0) {
        answer = node->val;
    }
    inorder_bug(node->right, k, answer, visits);
}

// correct: the k == 0 found flag halts the walk after the kth node
void inorder_ok(TreeNode* node, int& k, int& answer, std::size_t& visits) {
    if (node == nullptr) {
        return;
    }
    inorder_ok(node->left, k, answer, visits);
    if (k == 0) {
        return;
    }
    ++visits;
    --k;
    if (k == 0) {
        answer = node->val;
        return;
    }
    inorder_ok(node->right, k, answer, visits);
}

int main() {
    const std::optional<int> _ = std::nullopt;
    TreeNode* t = build({5, 3, 6, 2, 4, _, _, 1});    // 6 nodes, inorder 1..6, k = 3

    int kb = 3, ab = 0;
    std::size_t vb = 0;
    inorder_bug(t, kb, ab, vb);
    assert(ab == 3);                                   // right value
    assert(vb == static_cast<std::size_t>(6));         // but visited every node

    int ko = 3, ao = 0;
    std::size_t vo = 0;
    inorder_ok(t, ko, ao, vo);
    assert(ao == 3);
    assert(vo == static_cast<std::size_t>(3));          // stopped after the kth

    free_tree(t);
    return 0;
}
