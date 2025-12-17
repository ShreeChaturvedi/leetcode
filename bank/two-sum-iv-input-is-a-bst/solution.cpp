// two-sum-iv-input-is-a-bst | LC 653 | Easy | https://leetcode.com/problems/two-sum-iv-input-is-a-bst/
// Approaches: 1) DFS + hash set of complements O(n) time O(n) space  <- primary
//             2) inorder to a sorted array, then two pointers  3) two BST iterators, O(h) space
#include <bits/stdc++.h>
using namespace std;

// LeetCode already declares TreeNode; repeated here so the file compiles standalone.
// Paste from `class Solution` down.
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: plain two-sum over a traversal. Time O(n), Space O(n). PRIMARY.
// The BST property buys nothing here: this is two-sum on the set of values, so walk the tree once
// and keep the seen values in a hash set. Looking up the complement before inserting the current
// node is what forbids pairing a node with itself, which is the case k = 2 * v that a
// check-after-insert version answers wrong. Sums stay inside int: |val| <= 1e4, |k| <= 1e5.
class Solution {
public:
    bool findTarget(TreeNode* root, int k) {
        unordered_set<int> seen;
        return dfs(root, k, seen);
    }

private:
    bool dfs(TreeNode* node, int k, unordered_set<int>& seen) {
        if (!node) return false;
        if (seen.count(k - node->val)) return true;
        seen.insert(node->val);
        return dfs(node->left, k, seen) || dfs(node->right, k, seen);
    }
};

// ===== Approach 2: inorder gives a sorted array, then classic two pointers. Time O(n), Space O(n).
// This is the one that actually uses the BST: inorder of a BST is sorted, so the sorted-array
// two-pointer sweep applies with no hashing and no extra comparisons.
class SolutionTwoPtr {
public:
    bool findTarget(TreeNode* root, int k) {
        vector<int> a;
        inorder(root, a);
        int l = 0, r = (int)a.size() - 1;
        while (l < r) {
            int s = a[l] + a[r];
            if (s == k) return true;
            if (s < k) ++l; else --r;
        }
        return false;
    }

private:
    void inorder(TreeNode* node, vector<int>& a) {
        if (!node) return;
        inorder(node->left, a);
        a.push_back(node->val);
        inorder(node->right, a);
    }
};

// ===== Approach 3: two iterators, forward and reverse. Time O(n), Space O(h).
// Same two-pointer sweep, but the array is produced lazily by a pair of explicit stacks, so the
// space is the tree height instead of the node count. The interesting follow-up answer.
class SolutionIterators {
public:
    bool findTarget(TreeNode* root, int k) {
        if (!root) return false;
        vector<TreeNode*> lo, hi;
        for (TreeNode* p = root; p; p = p->left) lo.push_back(p);   // smallest first
        for (TreeNode* p = root; p; p = p->right) hi.push_back(p);  // largest first
        while (!lo.empty() && !hi.empty() && lo.back()->val < hi.back()->val) {
            int s = lo.back()->val + hi.back()->val;
            if (s == k) return true;
            if (s < k) advance(lo, true); else advance(hi, false);
        }
        return false;
    }

private:
    void advance(vector<TreeNode*>& st, bool forward) {
        TreeNode* node = st.back(); st.pop_back();
        for (TreeNode* p = forward ? node->right : node->left; p; p = forward ? p->left : p->right)
            st.push_back(p);
    }
};

#ifndef LEETCODE_SUBMIT
// Level-order build with INT_MIN for null (node values are >= -1e4, so INT_MIN is a safe sentinel).
static TreeNode* build(const vector<int>& level) {
    if (level.empty() || level[0] == INT_MIN) return nullptr;
    TreeNode* root = new TreeNode(level[0]);
    queue<TreeNode*> q;
    q.push(root);
    for (size_t i = 1; i < level.size() && !q.empty();) {
        TreeNode* cur = q.front(); q.pop();
        if (i < level.size() && level[i] != INT_MIN) { cur->left  = new TreeNode(level[i]); q.push(cur->left); }
        ++i;
        if (i < level.size() && level[i] != INT_MIN) { cur->right = new TreeNode(level[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}
static const int X = INT_MIN;
static void check(vector<int> level, int k, bool want) {
    TreeNode* root = build(level);
    assert(Solution().findTarget(root, k) == want);
    assert(SolutionTwoPtr().findTarget(root, k) == want);
    assert(SolutionIterators().findTarget(root, k) == want);
}
int main() {
    check({5, 3, 6, 2, 4, X, 7}, 9, true);      // sample 1: 2 + 7, also 3 + 6, also 5 + 4
    check({5, 3, 6, 2, 4, X, 7}, 28, false);    // sample 2: bigger than any pair
    check({2, 1, 3}, 4, true);                  // 1 + 3
    check({2, 1, 3}, 6, false);                 // 3 + 3 would work but that reuses one node
    check({1}, 2, false);                       // single node, cannot pair with itself
    check({1}, 1, false);
    check({-10000, X, 10000}, 0, true);         // value bounds, sum lands exactly on 0
    check({0, -10000, 10000}, 100000, false);   // k at its upper bound
    check({0, -10000, 10000}, -10000, true);    // negative k: -10000 + 0
    check({1, 0, 2}, 0, false);                 // 0 + 0 is a single node reused
    check({1, 0, 2}, 1, true);                  // 0 + 1
    check({5, 3, 6, 2, 4, X, 7}, 13, true);     // 6 + 7, both on the right spine
    check({5, 3, 6, 2, 4, X, 7}, 5, true);      // 2 + 3, both on the left
    check({5, 3, 6, 2, 4, X, 7}, 11, true);     // 4 + 7, opposite subtrees
    check({5, 3, 6, 2, 4, X, 7}, 4, false);     // below the smallest pair (2 + 3 = 5)
    check({5, 3, 6, 2, 4, X, 7}, 14, false);    // above the largest pair (6 + 7 = 13)

    // 10^4 nodes, the stated limit: a right-skewed chain of 0..9999 (still a valid BST).
    {
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        for (int i = 1; i < 10000; ++i) { cur->right = new TreeNode(i); cur = cur->right; }
        assert(SolutionTwoPtr().findTarget(root, 19997));       // 9998 + 9999
        assert(!SolutionTwoPtr().findTarget(root, 19998));      // above the largest pair
        assert(SolutionIterators().findTarget(root, 19997));
        assert(SolutionIterators().findTarget(root, 1));        // 0 + 1, the smallest pair
        assert(!SolutionIterators().findTarget(root, -1));      // below every pair
    }
    puts("two-sum-iv-input-is-a-bst: ok");
}
#endif
