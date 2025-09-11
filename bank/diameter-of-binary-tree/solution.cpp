// diameter-of-binary-tree | LC 543 | Easy | https://leetcode.com/problems/diameter-of-binary-tree/
// Approaches: 1) one DFS returning depth while tracking the best split O(n) <- primary
//             2) recompute depth at every node O(n^2), the version you optimize away from
// The answer is counted in EDGES, not nodes: a path through k nodes has length k - 1. A single-node
// tree therefore answers 0, and the path is not required to pass through the root.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: post-order DFS, depth up and answer sideways. Time O(n), Space O(h). PRIMARY.
// Every path has one highest node. At that node the path is leftDepth + rightDepth edges, so take
// the max of that over all nodes. depth() returns what the PARENT needs (edges below this node)
// while the diameter is accumulated as a side effect: two different quantities, one traversal.
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        int best = 0;
        depth(root, best);
        return best;
    }

private:
    int depth(TreeNode* n, int& best) {
        if (!n) return -1;                               // -1 so a leaf's depth is 0 edges
        int l = depth(n->left, best), r = depth(n->right, best);
        best = max(best, l + r + 2);                     // path through n, in edges
        return 1 + max(l, r);
    }
};

// ===== Approach 2: height at every node. Time O(n^2), Space O(h).
// The obvious first draft: at each node, height(left) + height(right), recursed independently. It
// recomputes every subtree's height once per ancestor, which is quadratic on a path-shaped tree.
// Approach 1 is exactly this with the height reused instead of recomputed.
class SolutionQuadratic {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        if (!root) return 0;
        int through = height(root->left) + height(root->right) + 2;
        return max({through, diameterOfBinaryTree(root->left), diameterOfBinaryTree(root->right)});
    }

private:
    int height(TreeNode* n) {                            // edges from n down to its deepest leaf
        return n ? 1 + max(height(n->left), height(n->right)) : -1;
    }
};

#ifndef LEETCODE_SUBMIT
// Level-order builder, LeetCode's array format. nullopt is "null": children of a null are omitted.
static TreeNode* build(const vector<optional<int>>& a) {
    if (a.empty() || !a[0]) return nullptr;
    TreeNode* root = new TreeNode(*a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* n = q.front();
        q.pop();
        if (i < a.size() && a[i]) { n->left = new TreeNode(*a[i]); q.push(n->left); }
        ++i;
        if (i < a.size() && a[i]) { n->right = new TreeNode(*a[i]); q.push(n->right); }
        ++i;
    }
    return root;
}
static void check(const vector<optional<int>>& a, int want) {
    TreeNode* root = build(a);
    assert(Solution().diameterOfBinaryTree(root) == want);
    assert(SolutionQuadratic().diameterOfBinaryTree(root) == want);
}
int main() {
    constexpr optional<int> N = nullopt;
    check({1, 2, 3, 4, 5}, 3);                           // sample 1: 4-2-1-3, three edges
    check({1, 2}, 1);                                    // sample 2
    check({1}, 0);                                       // single node: zero edges, not one
    check({}, 0);                                        // empty tree
    check({1, 2, 3, 4, 5, N, N, 6, 7}, 4);               // deepest path skips the root's right side
    check({1, 2, N, 3, N, 4, N, 5}, 4);                  // left-leaning chain of five nodes
    check({1, N, 2, N, 3, N, 4}, 3);                     // right-leaning chain
    {                                                    // the path need not touch the root
        //        1
        //       / \
        //      2   9        the best path is 5-4-3-2-6-7-8: six edges, root not on it
        //     / \
        //    3   6
        //   /     \
        //  4       7
        // /         \
        // 5          8
        TreeNode* root = build({1, 2, 9, 3, 6, N, N, 4, N, N, 7, 5, N, N, 8});
        assert(Solution().diameterOfBinaryTree(root) == 6);
        assert(SolutionQuadratic().diameterOfBinaryTree(root) == 6);
    }
    {                                                    // large: n = 1e4 as a right chain
        TreeNode* root = new TreeNode(0);                // approach 2 is quadratic, so it sits this out
        TreeNode* cur = root;
        for (int i = 1; i < 10000; ++i) { cur->right = new TreeNode(i); cur = cur->right; }
        assert(Solution().diameterOfBinaryTree(root) == 9999);
    }
    {                                                    // large: perfect tree of depth 13
        function<TreeNode*(int)> grow = [&](int d) -> TreeNode* {
            if (d == 0) return nullptr;
            return new TreeNode(d, grow(d - 1), grow(d - 1));
        };
        assert(Solution().diameterOfBinaryTree(grow(13)) == 24);   // 2 * (13 - 1) edges
    }
    puts("diameter-of-binary-tree: ok");
}
#endif
