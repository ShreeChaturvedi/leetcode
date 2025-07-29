// PITFALL PROOF: finds the root by scanning inorder on every call.
// It compiles and returns the CORRECT tree, but costs O(n^2) on a skewed input.
// The point: same answer, worse complexity. A value-to-index map is the fix.
#include <cassert>
#include <cstddef>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

struct Builder {
    const std::vector<int>& preorder;
    const std::vector<int>& inorder;
    std::size_t cursor = 0;
    Builder(const std::vector<int>& pre, const std::vector<int>& in) : preorder(pre), inorder(in) {}
    TreeNode* solve(std::size_t lo, std::size_t hi) {
        if (lo == hi) {
            return nullptr;
        }
        int root_val = preorder[cursor++];
        std::size_t mid = lo;
        while (inorder[mid] != root_val) {    // linear scan for the root
            ++mid;
        }
        TreeNode* node = new TreeNode{root_val, nullptr, nullptr};
        node->left = solve(lo, mid);
        node->right = solve(mid + 1, hi);
        return node;
    }
};

TreeNode* build_tree(const std::vector<int>& preorder, const std::vector<int>& inorder) {
    Builder b(preorder, inorder);
    return b.solve(0, inorder.size());
}

void pre_vec(const TreeNode* n, std::vector<int>& out) {
    if (n == nullptr) return;
    out.push_back(n->val);
    pre_vec(n->left, out);
    pre_vec(n->right, out);
}

void in_vec(const TreeNode* n, std::vector<int>& out) {
    if (n == nullptr) return;
    in_vec(n->left, out);
    out.push_back(n->val);
    in_vec(n->right, out);
}

void free_tree(TreeNode* n) {
    if (n == nullptr) return;
    free_tree(n->left);
    free_tree(n->right);
    delete n;
}

int main() {
    std::vector<int> pre{3, 9, 20, 15, 7};
    std::vector<int> in{9, 3, 15, 20, 7};
    TreeNode* root = build_tree(pre, in);
    std::vector<int> p, q;
    pre_vec(root, p);
    in_vec(root, q);
    assert(p == pre);            // still correct, just slow
    assert(q == in);
    free_tree(root);

    TreeNode* one = build_tree({42}, {42});
    assert(one->val == 42 && one->left == nullptr && one->right == nullptr);
    free_tree(one);

    return 0;
}
