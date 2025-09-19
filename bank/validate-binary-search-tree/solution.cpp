// validate-binary-search-tree | LC 98 | Medium | https://leetcode.com/problems/validate-binary-search-tree/
// Approaches: 1) DFS carrying an open (low, high) range  <- primary  2) inorder must be strictly increasing
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: push a (low, high) bound down the tree. Time O(n), Space O(h). PRIMARY.
// The wrong answer this problem exists to punish: checking only left->val < val < right->val at
// each node. That accepts [10, 5, 15, null, null, 6, 20], where 6 is a legal child of 15 but sits
// in 10's right subtree and must exceed 10. The constraint is on the whole subtree, so it has to
// travel: going left tightens the ceiling to this node's value, going right raises the floor.
// Bounds are exclusive, since duplicates are not allowed.
// Node values span the full int range, so the sentinels must be wider than int: long long, not
// INT_MIN/INT_MAX, or a single-node tree holding INT_MIN reports false.
class Solution {
public:
    bool isValidBST(TreeNode* root) { return dfs(root, LLONG_MIN, LLONG_MAX); }

private:
    bool dfs(TreeNode* node, long long low, long long high) {
        if (!node) return true;                               // empty subtree fits any range
        if (node->val <= low || node->val >= high) return false;
        return dfs(node->left, low, node->val) && dfs(node->right, node->val, high);
    }
};

// ===== Approach 2: iterative inorder, check it comes out strictly increasing. Time O(n), Space O(h).
// A binary tree is a BST iff its inorder traversal is sorted with no ties. Keeping the previous
// NODE POINTER rather than a value means there is no sentinel to widen: the first node simply has
// no predecessor. Iterative also survives a 1e4-deep skewed tree without touching the call stack,
// and it can bail the moment it sees a descent instead of materializing the whole sequence.
class SolutionInorder {
public:
    bool isValidBST(TreeNode* root) {
        vector<TreeNode*> st;
        TreeNode* cur = root;
        TreeNode* prev = nullptr;
        while (cur || !st.empty()) {
            while (cur) { st.push_back(cur); cur = cur->left; }
            cur = st.back();
            st.pop_back();
            if (prev && prev->val >= cur->val) return false;   // >= : ties are invalid too
            prev = cur;
            cur = cur->right;
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
// Build a tree from LeetCode's level-order array, where nullopt is `null`. Children slots are
// only emitted for non-null nodes, which is exactly what the queue below reproduces, so the
// literals in the tests read the same as the ones on the problem page.
static TreeNode* build(initializer_list<optional<int>> level) {
    vector<optional<int>> a(level);
    if (a.empty() || !a[0]) return nullptr;
    TreeNode* root = new TreeNode(*a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < a.size() && a[i]) { cur->left = new TreeNode(*a[i]); q.push(cur->left); }
        ++i;
        if (i < a.size() && a[i]) { cur->right = new TreeNode(*a[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}

static void check(TreeNode* root, bool want) {
    assert(Solution().isValidBST(root) == want);
    assert(SolutionInorder().isValidBST(root) == want);
}

int main() {
    check(build({2, 1, 3}), true);                            // sample 1
    check(build({5, 1, 4, nullopt, nullopt, 3, 6}), false);   // sample 2: 3 and 6 straddle the root
    check(build({1}), true);                                  // single node
    check(nullptr, true);                                     // empty tree
    check(build({10, 5, 15, nullopt, nullopt, 6, 20}), false);   // the case the local check misses:
                                                              // 6 is a valid child of 15, but < 10
    check(build({2, 2}), false);                              // duplicates are not allowed
    check(build({2, 1, 2}), false);                           // tie with the root on the right
    check(build({INT_MIN}), true);                            // int sentinels would say false here
    check(build({INT_MAX}), true);
    check(build({INT_MAX, INT_MIN}), true);                   // full range in one two-node tree
    check(build({3, 1, 5, 0, 2, 4, 6}), true);                // complete, valid
    check(build({3, 1, 5, 0, 2, 4, 6, nullopt, nullopt, nullopt, 3}), false);  // 3 == root, deep left
    check(build({1, nullopt, 2, nullopt, 3}), true);          // right-skewed chain, valid
    check(build({5, 4, 6, nullopt, nullopt, 3, 7}), false);   // 3 < 5 hiding under the right child
    {                                                         // 1e4 nodes, the stated maximum,
        TreeNode* root = new TreeNode(0);                     // right-skewed and increasing
        TreeNode* cur = root;
        for (int i = 1; i < 10000; ++i) { cur->right = new TreeNode(i); cur = cur->right; }
        check(root, true);
        cur->val = -1;                                        // break only the very last node
        check(root, false);
    }
    {                                                         // 1e4 nodes, left-skewed decreasing
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        for (int i = 1; i < 10000; ++i) { cur->left = new TreeNode(-i); cur = cur->left; }
        check(root, true);
    }
    puts("validate-binary-search-tree: ok");
}
#endif
