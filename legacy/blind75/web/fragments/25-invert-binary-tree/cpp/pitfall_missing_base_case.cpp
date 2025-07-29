// PITFALL PROOF: no root == nullptr guard. Compiles clean, crashes at runtime.
// The intended bug: the recursion descends past the leaves into null children and
// std::swap dereferences a null pointer. Running this segfaults by design, it is
// not meant to pass an assert. That crash IS the missing base case.
#include <utility>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

// BUG: dereferences root before checking it against nullptr
TreeNode* invert(TreeNode* root) {
    std::swap(root->left, root->right);
    invert(root->left);
    invert(root->right);
    return root;
}

int main() {
    // even a single leaf recurses into its null children and dereferences them
    TreeNode leaf{5, nullptr, nullptr};
    invert(&leaf);   // SIGSEGV: invert(nullptr) hits std::swap(root->left, ...)
    return 0;
}
