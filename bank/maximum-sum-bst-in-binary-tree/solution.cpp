// maximum-sum-bst-in-binary-tree | LC 1373 | Hard | https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/
// Approaches: 1) one post-order pass returning (isBST, min, max, sum) O(n) <- primary
// Constraints: 1 <= nodes <= 4e4, -4e4 <= val <= 4e4. An empty BST is allowed, so the floor is 0.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

// ===== Approach 1: post-order, each node returns (isBST, min, max, sum). Time O(n), Space O(h). PRIMARY.
// A node is the root of a BST iff both children are, and its value is strictly greater than the MAX of
// the whole left subtree and strictly less than the MIN of the whole right subtree. Comparing against
// the child's value alone is not enough (see SolutionLocalWRONG); the extreme has to travel up.
//
// The sentinel for an empty subtree is the piece that breaks naive versions. Return
//   {isBST = true, mn = INT_MAX, mx = INT_MIN, sum = 0}
// so that `left.mx < val` and `val < right.mn` are automatically satisfied when the side is missing.
// The INVERTED sentinel (mn = INT_MIN, mx = INT_MAX) reads more natural and fails every leaf. Note the
// mn/mx of a non-BST subtree are never read, so they need no meaning there.
//
// Two consequences of the value range that also trip people up:
//   - Values are negative, so the answer is NOT "the sum of the largest valid subtree". A valid BST can
//     contain a valid BST with a strictly larger sum ([-5,-10,3,null,null,2,4] answers 9, not -6), which
//     is why `best` is a running max over EVERY node rather than something read off the topmost BST.
//   - The empty BST is legal, so `best` starts at 0 and an all-negative tree answers 0 (sample 3).
// Overflow: an invalid subtree can still sum 4e4 * 4e4 = 1.6e9, under INT_MAX = 2.147e9, so int holds.
class Solution {
public:
    int maxSumBST(TreeNode* root) {
        best_ = 0;                       // the empty BST is a legal answer
        dfs(root);
        return best_;
    }
private:
    struct Info { bool isBST; int mn, mx, sum; };
    int best_ = 0;

    Info dfs(TreeNode* node) {
        if (!node) return {true, INT_MAX, INT_MIN, 0};       // sentinel: never constrains the parent
        Info l = dfs(node->left), r = dfs(node->right);
        if (l.isBST && r.isBST && l.mx < node->val && node->val < r.mn) {
            int sum = l.sum + node->val + r.sum;
            best_ = max(best_, sum);
            return {true, min(l.mn, node->val), max(r.mx, node->val), sum};
        }
        return {false, 0, 0, l.sum + node->val + r.sum};      // mn/mx are dead once isBST is false
    }
};
