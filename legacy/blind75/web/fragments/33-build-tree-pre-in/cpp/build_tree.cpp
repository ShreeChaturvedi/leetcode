#include <cassert>
#include <cstddef>
#include <unordered_map>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

// preorder gives roots in order, pos maps each value to its inorder index.
// One cursor walks preorder left to right while ranges of inorder get split.
struct Builder {
    const std::vector<int>& preorder;
    std::unordered_map<int, std::size_t> pos;
    std::size_t cursor = 0;
    Builder(const std::vector<int>& pre, const std::vector<int>& in) : preorder(pre) {
        for (std::size_t i = 0; i < in.size(); ++i) {
            pos[in[i]] = i;
        }
    }
    // build the subtree that fills inorder[lo, hi)
    TreeNode* solve(std::size_t lo, std::size_t hi) {
        if (lo == hi) {
            return nullptr;
        }
        int root_val = preorder[cursor++];
        std::size_t mid = pos[root_val];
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
    // example: the five-node tree the animation walks
    std::vector<int> pre{3, 9, 20, 15, 7};
    std::vector<int> in{9, 3, 15, 20, 7};
    TreeNode* root = build_tree(pre, in);
    std::vector<int> p, q;
    pre_vec(root, p);
    in_vec(root, q);
    assert(p == pre);            // reproduces the given preorder
    assert(q == in);             // reproduces the given inorder
    assert(root->val == 3);
    assert(root->left->val == 9 && root->left->left == nullptr && root->left->right == nullptr);
    assert(root->right->val == 20);
    assert(root->right->left->val == 15);
    assert(root->right->right->val == 7);
    free_tree(root);

    // edge: single node
    TreeNode* one = build_tree({-1}, {-1});
    assert(one->val == -1 && one->left == nullptr && one->right == nullptr);
    free_tree(one);

    // edge: fully left-skewed tree, 3 -> 2 -> 1 down the left spine
    std::vector<int> lp{3, 2, 1}, li{1, 2, 3};
    TreeNode* skew = build_tree(lp, li);
    std::vector<int> sp, sq;
    pre_vec(skew, sp);
    in_vec(skew, sq);
    assert(sp == lp && sq == li);
    assert(skew->val == 3 && skew->left->val == 2 && skew->left->left->val == 1);
    assert(skew->right == nullptr && skew->left->right == nullptr);
    free_tree(skew);

    return 0;
}
