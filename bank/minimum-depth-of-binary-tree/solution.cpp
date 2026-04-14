// minimum-depth-of-binary-tree | LC 111 | Easy | https://leetcode.com/problems/minimum-depth-of-binary-tree/
// Approaches: 1) BFS level order, stop at the first leaf O(shallowest)  <- primary
//             2) recursive DFS with the one-child rule O(n)
// C++ only: the Python is the same two algorithms with different keywords.
//
// READ THIS ONE NEXT TO bank/maximum-depth-of-binary-tree/. They look like mirror images and they
// are not. maxDepth is:
//
//     if (!root) return 0;
//     return 1 + max(maxDepth(root->left), maxDepth(root->right));
//
// Swap max for min and it is WRONG, and the failure is not a corner case, it is every tree with a
// one-child node. The reason is the definition, quoted from the statement: "the number of nodes along
// the shortest path from the root node down to the NEAREST LEAF node", and "a leaf is a node with no
// children". A null child is not a leaf. It is not a path that ended, it is a direction that does not
// exist.
//
// max(...) never notices, because a real subtree always beats the 0 that a missing child returns, so
// the missing branch cannot win. min(...) makes that same 0 win every time: for root = [1, null, 2],
// min(0, 1) + 1 = 1, but node 1 has a right child so it is not a leaf and the answer is 2. On the
// stated 10^5-node chain the mirror returns 1 instead of 10^5. Sample 2 of this very problem,
// [2,null,3,null,4,null,5,null,6], is that chain: the samples separate the mirror on their own, so
// SolutionWrongMirror below is asserted against sample 2 rather than against an invented input.
//
// The fix, in both approaches: a node with exactly one child must inherit that child's depth, not
// min-with-zero. Which is really "only leaves terminate the recursion".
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

// ===== Approach 1: BFS level order, return the level of the first leaf seen. PRIMARY.
// Time O(k) where k is the number of nodes above the shallowest leaf (O(n) worst case),
// Space O(w) for the widest level touched.
//
// Why this and not DFS: min-depth is the one place where BFS genuinely beats DFS rather than just
// matching it. DFS must visit all n nodes to be sure no shorter path exists; BFS meets the shallowest
// leaf and stops. A root with a 10^5-node left subtree and a single right child returns after 3 nodes.
// It also cannot blow the stack, and n goes to 10^5 with no balance guarantee, so a skewed tree is
// 10^5 recursion frames deep in approach 2.
//
// The leaf test is `!cur->left && !cur->right`, exactly the statement's definition. There is no
// null-child shortcut to be tempted by here, which is the other reason to prefer this version.
class Solution {
public:
    int minDepth(TreeNode* root) {
        if (!root) return 0;                     // n can be 0; an empty tree has depth 0
        queue<TreeNode*> q;
        q.push(root);
        int depth = 0;
        while (!q.empty()) {
            ++depth;
            for (int k = (int)q.size(); k > 0; --k) {   // fix the level size BEFORE pushing children
                TreeNode* cur = q.front(); q.pop();
                if (!cur->left && !cur->right) return depth;   // first leaf reached = shallowest
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
        }
        return depth;                            // unreachable: any finite tree has a leaf
    }
};

// ===== Approach 2: recursive DFS. Time O(n), Space O(h) stack. The version to write if asked for
// recursion, and the one that has to state the one-child rule out loud.
//
// Three cases, not two:
//   no children      -> 1                       (a leaf, the only place recursion may bottom out)
//   one child        -> 1 + that child's depth  (the missing side contributes NOTHING, not 0)
//   two children     -> 1 + min(left, right)
// Written as: if a child is missing, hand back the other side's value so min() cannot see a zero.
class SolutionDFS {
public:
    int minDepth(TreeNode* root) {
        if (!root) return 0;
        if (!root->left)  return 1 + minDepth(root->right);   // covers the leaf case too: 1 + 0
        if (!root->right) return 1 + minDepth(root->left);
        return 1 + min(minDepth(root->left), minDepth(root->right));
    }
};

#ifndef LEETCODE_SUBMIT
// ===== WRONG on purpose: the literal mirror of maximum-depth-of-binary-tree. See the header.
class SolutionWrongMirror {
public:
    int minDepth(TreeNode* root) {
        if (!root) return 0;
        return 1 + min(minDepth(root->left), minDepth(root->right));
    }
};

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

static void check(TreeNode* root, int want) {
    assert(Solution().minDepth(root) == want);
    assert(SolutionDFS().minDepth(root) == want);
}

int main() {
    check(build({3, 9, 20, null, null, 15, 7}), 2);              // sample 1: leaf 9 at depth 2
    check(build({2, null, 3, null, 4, null, 5, null, 6}), 5);    // sample 2: right chain, answer 5
    check(build({}), 0);                                         // empty tree, n = 0 is allowed
    check(build({0}), 1);                                        // single node, val 0 is not a null marker
    check(build({1, 2}), 2);                                     // one left child only
    check(build({-1000, -1000, null, -1000}), 3);                // left chain at the value lower bound
    check(build({1, 2, 3, 4, null, null, 5, 6}), 3);             // deepest-looking side is not the answer

    // Same shape, both children present at every internal node: min and max agree only here.
    check(build({1, 2, 3, 4, 5, 6, 7}), 3);

    {   // the separating case is sample 2 itself, asserted so the mirror bug cannot come back silently
        TreeNode* chain = build({2, null, 3, null, 4, null, 5, null, 6});
        assert(SolutionWrongMirror().minDepth(chain) == 1);      // WRONG, the answer is 5
        assert(Solution().minDepth(chain) == 5);
        TreeNode* balanced = build({3, 9, 20, null, null, 15, 7});
        assert(SolutionWrongMirror().minDepth(balanced) == 2);   // sample 1 alone does NOT catch it
    }

    {   // n at the stated limit: a 10^5-node left chain. BFS returns 10^5 without recursing at all,
        // and this is where SolutionDFS is 10^5 frames deep.
        TreeNode* root = new TreeNode(1);
        TreeNode* cur = root;
        for (int i = 1; i < 100000; ++i) { cur->left = new TreeNode(1); cur = cur->left; }
        assert(Solution().minDepth(root) == 100000);
        assert(SolutionDFS().minDepth(root) == 100000);
    }

    {   // the case BFS exists for: 10^5 nodes hanging off the left, one leaf at depth 2 on the right.
        // BFS touches 3 nodes; DFS walks the whole left chain before it can rule it out.
        TreeNode* root = new TreeNode(1);
        TreeNode* cur = root;
        for (int i = 1; i < 100000; ++i) { cur->left = new TreeNode(1); cur = cur->left; }
        root->right = new TreeNode(2);
        assert(Solution().minDepth(root) == 2);
        assert(SolutionDFS().minDepth(root) == 2);
    }
    puts("minimum-depth-of-binary-tree: ok");
}
#endif
