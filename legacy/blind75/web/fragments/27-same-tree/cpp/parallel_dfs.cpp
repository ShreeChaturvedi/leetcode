#include <cassert>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

// subtree builder, defaults to null children
TreeNode* nd(int v, TreeNode* l = nullptr, TreeNode* r = nullptr) {
    return new TreeNode{v, l, r};
}

void free_tree(TreeNode* t) {
    if (t == nullptr) return;
    free_tree(t->left);
    free_tree(t->right);
    delete t;
}

// walk both trees in lockstep, compare each node against its partner
bool is_same(TreeNode* p, TreeNode* q) {
    if (p == nullptr && q == nullptr) {
        return true;
    }
    if (p == nullptr || q == nullptr) {
        return false;
    }
    if (p->val != q->val) {
        return false;
    }
    return is_same(p->left, q->left)
        && is_same(p->right, q->right);
}

int main() {
    TreeNode* a1 = nd(1, nd(2), nd(3));
    TreeNode* b1 = nd(1, nd(2), nd(3));
    assert(is_same(a1, b1) == true);            // identical
    free_tree(a1);
    free_tree(b1);

    TreeNode* a2 = nd(1, nd(2));                 // [1,2]
    TreeNode* b2 = nd(1, nullptr, nd(2));        // [1,null,2]
    assert(is_same(a2, b2) == false);           // same values, different shape
    free_tree(a2);
    free_tree(b2);

    TreeNode* a3 = nd(1, nd(2), nd(1));          // [1,2,1]
    TreeNode* b3 = nd(1, nd(1), nd(2));          // [1,1,2]
    assert(is_same(a3, b3) == false);           // same shape, values swapped
    free_tree(a3);
    free_tree(b3);

    assert(is_same(nullptr, nullptr) == true);  // edge: both empty

    TreeNode* a4 = nd(5);
    assert(is_same(a4, nullptr) == false);      // edge: one empty
    free_tree(a4);

    return 0;
}
