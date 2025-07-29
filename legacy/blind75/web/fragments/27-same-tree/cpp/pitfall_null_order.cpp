// PITFALL PROOF: one OR check lumps one-null pairs into the true branch.
// Compiles clean, returns true for trees that are not the same.
#include <cassert>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* nd(int v, TreeNode* l = nullptr, TreeNode* r = nullptr) {
    return new TreeNode{v, l, r};
}

void free_tree(TreeNode* t) {
    if (t == nullptr) return;
    free_tree(t->left);
    free_tree(t->right);
    delete t;
}

// BUG: any null pair returns true, so one-null (mismatched shape) passes as equal
bool is_same(TreeNode* p, TreeNode* q) {
    if (p == nullptr || q == nullptr) {
        return true;
    }
    if (p->val != q->val) {
        return false;
    }
    return is_same(p->left, q->left) && is_same(p->right, q->right);
}

int main() {
    TreeNode* a = nd(1, nd(2));                  // [1,2]
    TreeNode* b = nd(1, nullptr, nd(2));         // [1,null,2]
    assert(is_same(a, b) == true);              // WRONG: the real answer is false
    free_tree(a);
    free_tree(b);

    TreeNode* c = nd(1);
    assert(is_same(c, nullptr) == true);        // WRONG: a node vs empty is no match
    free_tree(c);

    return 0;
}
