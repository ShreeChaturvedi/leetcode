#include <algorithm>
#include <cassert>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

// gain(node): best sum of one downward arm from node, negative arms dropped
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

// max path sum: seed best with root->val so an all-negative tree can answer negative
int max_path_sum(const TreeNode* root) {
    int best = root->val;
    gain(root, best);
    return best;
}

int main() {
    // [1,2,3] -> 6, path 2 -> 1 -> 3
    TreeNode a2{2, nullptr, nullptr};
    TreeNode a3{3, nullptr, nullptr};
    TreeNode a1{1, &a2, &a3};
    assert(max_path_sum(&a1) == 6);

    // [-10,9,20,null,null,15,7] -> 42, path 15 -> 20 -> 7
    TreeNode b9{9, nullptr, nullptr};
    TreeNode b15{15, nullptr, nullptr};
    TreeNode b7{7, nullptr, nullptr};
    TreeNode b20{20, &b15, &b7};
    TreeNode b10{-10, &b9, &b20};
    assert(max_path_sum(&b10) == 42);

    // the animation tree: -10 over (-4) and (20 over (15 over -6) and 7) -> 42
    TreeNode c6{-6, nullptr, nullptr};
    TreeNode c15{15, &c6, nullptr};
    TreeNode c7{7, nullptr, nullptr};
    TreeNode c20{20, &c15, &c7};
    TreeNode c4{-4, nullptr, nullptr};
    TreeNode c10{-10, &c4, &c20};
    assert(max_path_sum(&c10) == 42);

    // single negative node -> its own value, not 0
    TreeNode d{-3, nullptr, nullptr};
    assert(max_path_sum(&d) == -3);

    // all-negative chain [-2,-1] -> -1, the better single node (edge: seed matters)
    TreeNode e1{-1, nullptr, nullptr};
    TreeNode e2{-2, &e1, nullptr};
    assert(max_path_sum(&e2) == -1);

    return 0;
}
