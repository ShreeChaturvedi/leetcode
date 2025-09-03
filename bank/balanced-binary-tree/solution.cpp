// balanced-binary-tree | LC 110 | Easy | https://leetcode.com/problems/balanced-binary-tree/
// Approaches: 1) bottom-up DFS returning height, -1 as the "unbalanced" flag O(n) <- primary
//             2) top-down: check the node, then recurse, recomputing heights O(n log n) .. O(n^2)
// Balanced here means every node's two subtrees differ in height by at most 1, not just the root's.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: one post-order pass. Time O(n), Space O(h) stack. PRIMARY.
// height() returns the subtree height, or -1 the moment any subtree below is unbalanced. That
// sentinel propagates straight to the root, so each node is visited once.
class Solution {
public:
    bool isBalanced(TreeNode* root) { return height(root) != -1; }
private:
    int height(TreeNode* node) {
        if (!node) return 0;
        int l = height(node->left);
        if (l == -1) return -1;                            // short-circuit, do not walk the right side
        int r = height(node->right);
        if (r == -1) return -1;
        if (abs(l - r) > 1) return -1;
        return 1 + max(l, r);
    }
};

// ===== Approach 2: top-down. Time O(n log n) balanced, O(n^2) on a skewed tree. Space O(h).
// The obvious first solution, and the one to reject: height() re-walks the whole subtree at every
// node, so work done deep in the tree is repeated once per ancestor.
class SolutionTopDown {
public:
    bool isBalanced(TreeNode* root) {
        if (!root) return true;
        return abs(height(root->left) - height(root->right)) <= 1
               && isBalanced(root->left) && isBalanced(root->right);
    }
private:
    int height(TreeNode* node) {
        return node ? 1 + max(height(node->left), height(node->right)) : 0;
    }
};

#ifndef LEETCODE_SUBMIT
// Build from LeetCode level-order notation: nullopt is the "null" in [3,9,20,null,null,15,7].
// Only children of existing nodes are listed, exactly as the site prints them.
static TreeNode* build(const vector<optional<int>>& level) {
    if (level.empty() || !level[0]) return nullptr;
    TreeNode* root = new TreeNode(*level[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < level.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < level.size() && level[i]) { cur->left = new TreeNode(*level[i]); q.push(cur->left); }
        ++i;
        if (i < level.size() && level[i]) { cur->right = new TreeNode(*level[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}
static void freeTree(TreeNode* n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    delete n;
}
static void check(vector<optional<int>> level, bool want) {
    TreeNode* root = build(level);
    assert(Solution().isBalanced(root) == want);
    assert(SolutionTopDown().isBalanced(root) == want);
    freeTree(root);
}
constexpr auto N = nullopt;
int main() {
    check({3, 9, 20, N, N, 15, 7}, true);                  // sample 1
    check({1, 2, 2, 3, 3, N, N, 4, 4}, false);             // sample 2
    check({}, true);                                       // sample 3: empty tree, 0 nodes is allowed
    check({1}, true);                                      // single node
    check({1, 2}, true);                                   // heights 1 and 0 differ by exactly 1
    check({1, 2, N, 3}, false);                            // left chain of 3, difference of 2
    check({1, 2, 2, 3, N, N, 3, 4, N, N, 4}, false);       // imbalance buried below a balanced root
    {                                                      // perfect tree, 4095 nodes: balanced
        vector<optional<int>> level(4095, 1);
        TreeNode* root = build(level);
        assert(Solution().isBalanced(root));
        assert(SolutionTopDown().isBalanced(root));
        freeTree(root);
    }
    {                                                      // 5000-node left chain, n at the stated limit.
        TreeNode* root = new TreeNode(0);                  // Approach 2 is O(n^2) here; approach 1 is O(n).
        TreeNode* cur = root;
        for (int i = 1; i < 5000; ++i) { cur->left = new TreeNode(i); cur = cur->left; }
        assert(!Solution().isBalanced(root));
        freeTree(root);
    }
    puts("balanced-binary-tree: ok");
}
#endif
