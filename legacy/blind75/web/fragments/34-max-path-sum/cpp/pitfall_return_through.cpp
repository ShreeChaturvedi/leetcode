// PITFALL PROOF: returns the through sum upward, so the path forks twice.
// Compiles clean, wrong result. The bug is purely logical.
#include <algorithm>
#include <cassert>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

// BUG: hands the parent the both-arm through sum instead of one arm
int gain(const TreeNode* node, int& best) {
    if (node == nullptr) {
        return 0;
    }
    int left = std::max(gain(node->left, best), 0);
    int right = std::max(gain(node->right, best), 0);
    int through = node->val + left + right;
    best = std::max(best, through);
    return through;                 // should be node->val + std::max(left, right)
}

int max_path_sum(const TreeNode* root) {
    int best = root->val;
    gain(root, best);
    return best;
}

int main() {
    // tree: root 1 with children 2 and 3, node 2 with children 4 and 5.
    // correct answer is 11 (the path 4 -> 2 -> 5).
    TreeNode n4{4, nullptr, nullptr};
    TreeNode n5{5, nullptr, nullptr};
    TreeNode n2{2, &n4, &n5};
    TreeNode n3{3, nullptr, nullptr};
    TreeNode n1{1, &n2, &n3};
    // forks at 2 (4+2+5=11) then again at 1, double-using node 2's arms -> 15
    assert(max_path_sum(&n1) == 15);
    return 0;
}
