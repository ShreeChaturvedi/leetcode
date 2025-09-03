// symmetric-tree | LC 101 | Easy | https://leetcode.com/problems/symmetric-tree/
// Approaches: 1) recurse on a PAIR of nodes  <- primary  2) same walk with an explicit stack (follow-up)
// Constraints: 1 <= nodes <= 1000, -100 <= Node.val <= 100.
#include <bits/stdc++.h>
using namespace std;

// LeetCode supplies this definition; repeated here so the file compiles standalone.
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: recursion over two pointers at once. Time O(n), Space O(h). PRIMARY.
// The trap is recursing on one node and comparing subtrees. Symmetry is a relation BETWEEN two
// subtrees, so the state has to be a pair: (a->left, b->right) and (a->right, b->left) crossed.
class Solution {
public:
    bool isSymmetric(TreeNode* root) {
        return !root || mirror(root->left, root->right);
    }
private:
    bool mirror(TreeNode* a, TreeNode* b) {
        if (!a || !b) return a == b;                   // both null is fine, exactly one null is not
        return a->val == b->val && mirror(a->left, b->right) && mirror(a->right, b->left);
    }
};

// ===== Approach 2: explicit stack of pairs. Time O(n), Space O(n). The stated iterative follow-up.
// Pushing the two crossed pairs is the same invariant; only the recursion is hand-rolled.
class SolutionIter {
public:
    bool isSymmetric(TreeNode* root) {
        if (!root) return true;
        vector<pair<TreeNode*, TreeNode*>> st{{root->left, root->right}};
        while (!st.empty()) {
            auto [a, b] = st.back(); st.pop_back();
            if (!a && !b) continue;
            if (!a || !b || a->val != b->val) return false;
            st.push_back({a->left, b->right});
            st.push_back({a->right, b->left});
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static const int NUL = INT_MIN;                        // null marker in the level-order test input
static TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size()) { if (a[i] != NUL) { cur->left  = new TreeNode(a[i]); q.push(cur->left);  } ++i; }
        if (i < a.size()) { if (a[i] != NUL) { cur->right = new TreeNode(a[i]); q.push(cur->right); } ++i; }
    }
    return root;
}
static void check(const vector<int>& level, bool want) {
    TreeNode* r = build(level);
    assert(Solution().isSymmetric(r) == want);
    assert(SolutionIter().isSymmetric(r) == want);
}
int main() {
    check({1, 2, 2, 3, 4, 4, 3}, true);                    // sample 1
    check({1, 2, 2, NUL, 3, NUL, 3}, false);               // sample 2: values mirror, structure does not
    check({1}, true);                                      // single node, the minimum n
    check({1, 2, 2}, true);                                // two leaves
    check({1, 2, 3}, false);                               // values differ at depth 1
    check({1, 2, 2, 2, NUL, 2, NUL}, false);               // both children present but on the same side
    check({1, 2, 2, NUL, 3, 3, NUL}, true);                // crossed nulls: the "compare subtrees" bug says false
    check({-100, 100, 100}, true);                         // value bounds
    {   // deep and thin: 999 nodes as two mirrored chains of ~500, exercises O(h) recursion depth
        TreeNode* root = new TreeNode(0);
        TreeNode *l = root->left = new TreeNode(1), *r = root->right = new TreeNode(1);
        for (int d = 2; d <= 500; ++d) {
            l->left = new TreeNode(d);                     // outward on both sides -> mirrored
            r->right = new TreeNode(d);
            l = l->left; r = r->right;
        }
        assert(Solution().isSymmetric(root));
        assert(SolutionIter().isSymmetric(root));
        l->left = new TreeNode(501);                       // break it at the very bottom
        assert(!Solution().isSymmetric(root));
        assert(!SolutionIter().isSymmetric(root));
    }
    puts("symmetric-tree: ok");
}
#endif
