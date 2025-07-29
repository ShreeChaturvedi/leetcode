// PITFALL PROOF: seeds the global best at 0, so all-negative trees return 0.
// Compiles clean, wrong result.
#include <algorithm>
#include <cassert>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

int gain(const TreeNode* node, int& best) {
    if (node == nullptr) {
        return 0;
    }
    int left = std::max(gain(node->left, best), 0);
    int right = std::max(gain(node->right, best), 0);
    int through = node->val + left + right;
    best = std::max(best, through);
    return node->val + std::max(left, right);
}

int max_path_sum(const TreeNode* root) {
    int best = 0;                   // BUG: should be root->val
    gain(root, best);
    return best;
}

int main() {
    // single node [-3] -> correct -3, but best clamped at 0 never goes negative
    TreeNode d{-3, nullptr, nullptr};
    assert(max_path_sum(&d) == 0);

    // all-negative chain [-2,-1] -> correct -1, bug returns 0
    TreeNode e1{-1, nullptr, nullptr};
    TreeNode e2{-2, &e1, nullptr};
    assert(max_path_sum(&e2) == 0);
    return 0;
}
