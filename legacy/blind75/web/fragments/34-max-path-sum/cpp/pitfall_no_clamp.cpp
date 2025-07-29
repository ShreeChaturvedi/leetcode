// PITFALL PROOF: no max(gain, 0) clamp, so negative arms are added not dropped.
// Compiles clean, wrong result.
#include <algorithm>
#include <cassert>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

// BUG: missing the std::max(_, 0) clamp on each arm
int gain(const TreeNode* node, int& best) {
    if (node == nullptr) {
        return 0;
    }
    int left = gain(node->left, best);      // should be std::max(gain(...), 0)
    int right = gain(node->right, best);     // should be std::max(gain(...), 0)
    int through = node->val + left + right;
    best = std::max(best, through);
    return node->val + std::max(left, right);
}

int max_path_sum(const TreeNode* root) {
    int best = root->val;
    gain(root, best);
    return best;
}

int main() {
    // tree: root 7 with children 2 and -100, node 2 with children 3 and 4.
    // correct answer is 13 (the path 4 -> 2 -> 7).
    TreeNode n3{3, nullptr, nullptr};
    TreeNode n4{4, nullptr, nullptr};
    TreeNode n2{2, &n3, &n4};
    TreeNode nm{-100, nullptr, nullptr};
    TreeNode n7{7, &n2, &nm};
    // the -100 arm should clamp to 0, but it drags node 7's through sum down -> 9
    assert(max_path_sum(&n7) == 9);
    return 0;
}
