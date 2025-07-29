// PITFALL PROOF: reads p->val before the null guards. Compiles clean; running
// the walk dereferences a null pointer (every leaf recurses into null children),
// so it is compiled for proof but never executed.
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

// BUG: p->val is read before checking whether p or q is null
bool is_same(TreeNode* p, TreeNode* q) {
    if (p->val != q->val) {
        return false;
    }
    if (p == nullptr && q == nullptr) {
        return true;
    }
    if (p == nullptr || q == nullptr) {
        return false;
    }
    return is_same(p->left, q->left) && is_same(p->right, q->right);
}

int main() {
    TreeNode* a = nd(1, nd(2), nd(3));
    // Inverted guard order: p->val runs first, so the moment either side is null
    // (the first leaf's children) this dereferences null. Undefined behavior, so
    // it is compiled to prove it holds only that bug, never called.
    if (false) {
        (void)is_same(a, a);
    }
    assert(a != nullptr && a->val == 1);
    free_tree(a);

    return 0;
}
