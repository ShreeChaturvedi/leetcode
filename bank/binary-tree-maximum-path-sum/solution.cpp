// binary-tree-maximum-path-sum | LC 124 | Hard | https://leetcode.com/problems/binary-tree-maximum-path-sum/
// Approaches: 1) post-order DFS returning the best single-branch gain O(n)  <- primary
//             2) brute force over every (u, v) endpoint pair O(n^2 * h), kept as the test oracle
// C++ only: nothing here needs a second language.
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

// ===== Approach 1: one post-order pass. Time O(n), Space O(h). PRIMARY.
// Two different quantities, and confusing them is the whole difficulty of the problem:
//   gain(node)   = best sum of a path that STARTS at node and goes strictly down one side. It can
//                  use at most one child, because the parent will extend it upward.
//   best         = best sum of any path, which at its topmost node may use BOTH children.
// So each node answers `val + leftGain + rightGain` for the global best but only returns
// `val + max(leftGain, rightGain)` upward. Negative gains are clamped to 0: dropping a subtree is
// always allowed since a path may be a single node. Values can all be negative, so `best` starts at
// INT_MIN, not 0. Bounds: 3e4 nodes * 1000 = 3e7, no overflow in int.
class Solution {
public:
    int maxPathSum(TreeNode* root) {
        best_ = INT_MIN;
        gain(root);
        return best_;
    }
private:
    int best_ = INT_MIN;
    int gain(TreeNode* node) {
        if (!node) return 0;
        int l = max(gain(node->left), 0);        // clamp: a negative branch is worth skipping
        int r = max(gain(node->right), 0);
        best_ = max(best_, node->val + l + r);   // path turning at this node, using both sides
        return node->val + max(l, r);            // what the parent can extend: one side only
    }
};

// ===== Approach 2: brute force over endpoint pairs. Time O(n^2 * h), Space O(n).
// A path in a tree is fixed by its two endpoints, so sum every u-to-v path directly: climb to the
// LCA from both ends. Far too slow for n = 3e4, but it shares no code with approach 1, which makes
// it a real oracle for the randomized test below.
class SolutionBrute {
public:
    int maxPathSum(TreeNode* root) {
        nodes_.clear(); parent_.clear(); depth_.clear();
        collect(root, nullptr, 0);
        int best = INT_MIN;
        for (TreeNode* u : nodes_)
            for (TreeNode* v : nodes_)
                best = max(best, pathSum(u, v));
        return best;
    }
private:
    vector<TreeNode*> nodes_;
    unordered_map<TreeNode*, TreeNode*> parent_;
    unordered_map<TreeNode*, int> depth_;
    void collect(TreeNode* node, TreeNode* par, int d) {
        if (!node) return;
        nodes_.push_back(node);
        parent_[node] = par;
        depth_[node] = d;
        collect(node->left, node, d + 1);
        collect(node->right, node, d + 1);
    }
    int pathSum(TreeNode* u, TreeNode* v) {
        int sum = 0;
        while (depth_[u] > depth_[v]) { sum += u->val; u = parent_[u]; }
        while (depth_[v] > depth_[u]) { sum += v->val; v = parent_[v]; }
        while (u != v) { sum += u->val + v->val; u = parent_[u]; v = parent_[v]; }
        return sum + u->val;                     // the LCA, counted once (u == v means a single node)
    }
};

#ifndef LEETCODE_SUBMIT
// ---- test scaffolding: LeetCode level-order array (with nulls) -> tree.
static const optional<int> null = nullopt;
static TreeNode* build(initializer_list<optional<int>> vals) {
    vector<optional<int>> a(vals);
    if (a.empty() || !a[0]) return nullptr;
    TreeNode* root = new TreeNode(*a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size() && a[i]) { cur->left  = new TreeNode(*a[i]); q.push(cur->left);  }
        ++i;
        if (i < a.size() && a[i]) { cur->right = new TreeNode(*a[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}

static void check(initializer_list<optional<int>> in, int want) {
    TreeNode* root = build(in);
    assert(Solution().maxPathSum(root) == want);
    assert(SolutionBrute().maxPathSum(root) == want);
}

int main() {
    check({1, 2, 3}, 6);                                   // sample 1: 2 -> 1 -> 3
    check({-10, 9, 20, null, null, 15, 7}, 42);            // sample 2: 15 -> 20 -> 7, root excluded
    check({-3}, -3);                                       // single negative node: answer is negative
    check({-2, -1}, -1);                                   // best path is one node, not the sum
    check({2, -1}, 2);                                     // the negative child is dropped
    check({-1, -2, -3}, -1);                               // every path through the root is worse
    check({5, 4, 8, 11, null, 13, 4, 7, 2, null, null, null, 1}, 48);   // 7 -> 11 -> 4 -> 5 -> 8 -> 13
    check({1, -2, -3, 1, 3, -2, null, -1}, 3);             // classic: the answer sits low in the tree
    check({2, -1, -2}, 2);                                 // both children negative
    {   // randomized cross-check against the endpoint-pair oracle: small trees, values in [-9, 9]
        mt19937 rng(124);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 + (int)(rng() % 12);
            vector<TreeNode*> nodes;
            nodes.push_back(new TreeNode((int)(rng() % 19) - 9));
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode((int)(rng() % 19) - 9);
                while (true) {                             // attach at a random free slot
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            assert(Solution().maxPathSum(nodes[0]) == SolutionBrute().maxPathSum(nodes[0]));
        }
    }
    {   // 3e4 nodes at the stated limit, left-skewed, all +1000: the answer is the whole chain
        TreeNode* root = new TreeNode(1000);
        TreeNode* cur = root;
        for (int i = 1; i < 30000; ++i) { cur->left = new TreeNode(1000); cur = cur->left; }
        assert(Solution().maxPathSum(root) == 30000 * 1000);   // 3e7 still fits in int
    }
    puts("binary-tree-maximum-path-sum: ok");
}
#endif
