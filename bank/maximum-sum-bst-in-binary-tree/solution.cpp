// maximum-sum-bst-in-binary-tree | LC 1373 | Hard | https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/
// Approaches: 1) one post-order pass returning (isBST, min, max, sum) O(n) <- primary
//             2) check every subtree independently with an inorder walk O(n^2), kept as the test oracle
// Constraints: 1 <= nodes <= 4e4, -4e4 <= val <= 4e4. An empty BST is allowed, so the floor is 0.
// C++ only: the idea is language independent.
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

// ===== Approach 2: test each subtree from scratch. Time O(n^2), Space O(n). The oracle.
// For every node, flatten its subtree in order and check the sequence is strictly increasing. Slow, but
// it encodes the definition directly instead of the parent/child shortcut, so it is an honest check on
// approach 1 in the randomized test below.
class SolutionBrute {
public:
    int maxSumBST(TreeNode* root) {
        int best = 0;
        for (TreeNode* n : nodesOf(root)) {
            vector<int> in;
            inorder(n, in);
            bool ok = true;
            for (size_t i = 1; i < in.size(); ++i)
                if (in[i - 1] >= in[i]) { ok = false; break; }
            if (ok) best = max(best, accumulate(in.begin(), in.end(), 0));
        }
        return best;
    }
private:
    vector<TreeNode*> nodesOf(TreeNode* n) {
        vector<TreeNode*> out;
        if (!n) return out;
        out.push_back(n);
        for (TreeNode* c : {n->left, n->right})
            for (TreeNode* x : nodesOf(c)) out.push_back(x);
        return out;
    }
    void inorder(TreeNode* n, vector<int>& out) {
        if (!n) return;
        inorder(n->left, out);
        out.push_back(n->val);
        inorder(n->right, out);
    }
};

// ===== WRONG on purpose: validate a BST by comparing a node only with its two children.
// The single most common way to get this problem wrong, and it survives all three official samples
// (20, 2, 0). It misses the constraint that reaches past one level: in [5,4,6,null,null,3,7] the node 3
// sits in 5's right subtree and is smaller than 5, so the root is not a BST, but 3 < 6 and 4 < 5 < 6
// both hold locally. It answers 25 (the whole tree) instead of 16 (the subtree at 6).
class SolutionLocalWRONG {
public:
    int maxSumBST(TreeNode* root) {
        best_ = 0;
        dfs(root);
        return best_;
    }
private:
    int best_ = 0;
    pair<bool, int> dfs(TreeNode* n) {
        if (!n) return {true, 0};
        auto [lok, ls] = dfs(n->left);
        auto [rok, rs] = dfs(n->right);
        int sum = ls + n->val + rs;
        bool ok = lok && rok && (!n->left || n->left->val < n->val) && (!n->right || n->right->val > n->val);
        if (ok) best_ = max(best_, sum);
        return {ok, sum};
    }
};

#ifndef LEETCODE_SUBMIT
static const int NUL = INT_MIN;                                 // values may be negative, so null needs INT_MIN
static TreeNode* build(const vector<int>& level) {
    if (level.empty() || level[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(level[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < level.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < level.size()) {
            if (level[i] != NUL) { cur->left = new TreeNode(level[i]); q.push(cur->left); }
            ++i;
        }
        if (i < level.size()) {
            if (level[i] != NUL) { cur->right = new TreeNode(level[i]); q.push(cur->right); }
            ++i;
        }
    }
    return root;
}
static void check(vector<int> level, int want) {
    TreeNode* root = build(level);
    assert(Solution().maxSumBST(root) == want);
    assert(SolutionBrute().maxSumBST(root) == want);
}
int main() {
    check({1, 4, 3, 2, 4, 2, 5, NUL, NUL, NUL, NUL, NUL, NUL, 4, 6}, 20);   // sample 1
    check({4, 3, NUL, 1, 2}, 2);                            // sample 2
    check({-4, -2, -5}, 0);                                 // sample 3: all negative, take the empty BST
    check({7}, 7);                                          // single node
    check({-7}, 0);                                         // single negative node, still 0
    check({2, 1, 3}, 6);                                    // the whole tree is a BST
    check({2, 2, 2}, 2);                                    // equal keys are NOT a BST, only a leaf counts
    check({5, 4, 6, NUL, NUL, 3, 7}, 16);                   // the case the local check gets wrong
    check({-5, -10, 3, NUL, NUL, 2, 4}, 9);                 // valid BST at the root summing -6; a subtree beats it
    check({10, 5, 15, 1, 8, NUL, 7}, 14);                   // 7 sits right of 10, so only {5,1,8} is valid

    // the parent/child-only check passes every official sample, then misses the deep violation
    {
        assert(SolutionLocalWRONG().maxSumBST(build({1, 4, 3, 2, 4, 2, 5, NUL, NUL, NUL, NUL, NUL, NUL, 4, 6})) == 20);
        assert(SolutionLocalWRONG().maxSumBST(build({4, 3, NUL, 1, 2})) == 2);
        assert(SolutionLocalWRONG().maxSumBST(build({-4, -2, -5})) == 0);
        assert(SolutionLocalWRONG().maxSumBST(build({5, 4, 6, NUL, NUL, 3, 7})) == 25);   // wrong, it is 16
    }

    {   // randomized agreement with the O(n^2) oracle: small value range so real BSTs appear often
        mt19937 rng(20260727);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + (int)(rng() % 12);
            vector<TreeNode*> all{new TreeNode((int)(rng() % 11) - 5)};
            for (int i = 1; i < n; ++i) {
                TreeNode* node = new TreeNode((int)(rng() % 11) - 5);
                while (true) {                                  // attach at a random free slot
                    TreeNode* p = all[rng() % all.size()];
                    if (!p->left && (rng() % 2 || p->right)) { p->left = node; break; }
                    if (!p->right) { p->right = node; break; }
                }
                all.push_back(node);
            }
            assert(Solution().maxSumBST(all[0]) == SolutionBrute().maxSumBST(all[0]));
        }
    }
    {   // 4e4 nodes in a right-leaning chain 1..n: the whole thing is a valid BST. Also proves the
        // recursion survives depth 4e4, the stated node limit.
        int n = 40000;
        TreeNode* root = new TreeNode(1);
        TreeNode* cur = root;
        for (int v = 2; v <= n; ++v) { cur->right = new TreeNode(v); cur = cur->right; }
        assert(Solution().maxSumBST(root) == n * (n + 1) / 2);          // 800020000, fits in int
    }
    {   // 4e4 nodes all holding the max value 4e4: no subtree above a leaf is a BST, but the running
        // sums reach 4e4 * 4e4 = 1.6e9, the largest intermediate the constraints allow.
        int n = 40000, V = 40000;
        vector<TreeNode*> nodes;
        for (int i = 0; i < n; ++i) nodes.push_back(new TreeNode(V));
        for (int i = 0; i < n; ++i) {                                   // complete binary tree
            if (2 * i + 1 < n) nodes[i]->left = nodes[2 * i + 1];
            if (2 * i + 2 < n) nodes[i]->right = nodes[2 * i + 2];
        }
        assert(Solution().maxSumBST(nodes[0]) == V);
    }
    puts("maximum-sum-bst-in-binary-tree: ok");
}
#endif
