// lowest-common-ancestor-of-a-binary-search-tree | LC 235 | Medium | https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/
// Approaches: 1) iterative descent on the BST ordering O(h) time, O(1) space  <- primary
//             2) the same rule recursively O(h) space
// C++ only: no language-specific twist here.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// ===== Approach 1: walk down once. Time O(h), Space O(1). PRIMARY.
// The BST gives it away: if both targets are smaller than the current node, the LCA is on the left;
// if both are bigger, on the right; the first node that SPLITS them (or equals one of them) is the
// answer. "A node can be a descendant of itself", so the p == cur case is a hit, not a miss.
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        TreeNode* cur = root;
        while (cur) {
            if (p->val < cur->val && q->val < cur->val)      cur = cur->left;
            else if (p->val > cur->val && q->val > cur->val) cur = cur->right;
            else return cur;                                 // split point, or cur is p or q
        }
        return nullptr;
    }
};

// ===== Approach 2: the same rule as recursion. Time O(h), Space O(h) stack.
// Reads closer to the invariant, costs a frame per level. n can be 1e5 and the tree can be a chain,
// so on a skewed input this is 1e5 frames deep while approach 1 uses none.
class SolutionRec {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root) return nullptr;
        if (p->val < root->val && q->val < root->val) return lowestCommonAncestor(root->left, p, q);
        if (p->val > root->val && q->val > root->val) return lowestCommonAncestor(root->right, p, q);
        return root;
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

static TreeNode* find(TreeNode* root, int val) {             // the judge passes real node pointers
    while (root && root->val != val) root = val < root->val ? root->left : root->right;
    assert(root && "test asked for a value that is not in the tree");
    return root;
}

static void check(initializer_list<optional<int>> in, int pv, int qv, int want) {
    TreeNode* root = build(in);
    TreeNode* p = find(root, pv);
    TreeNode* q = find(root, qv);
    assert(Solution().lowestCommonAncestor(root, p, q)->val == want);
    assert(SolutionRec().lowestCommonAncestor(root, p, q)->val == want);
    assert(Solution().lowestCommonAncestor(root, q, p)->val == want);   // argument order is irrelevant
}

int main() {
    check({6, 2, 8, 0, 4, 7, 9, null, null, 3, 5}, 2, 8, 6);   // sample 1, split at the root
    check({6, 2, 8, 0, 4, 7, 9, null, null, 3, 5}, 2, 4, 2);   // sample 2, p is q's ancestor
    check({2, 1}, 2, 1, 2);                                    // sample 3, two nodes total
    check({6, 2, 8, 0, 4, 7, 9, null, null, 3, 5}, 3, 5, 4);   // both deep under the same parent
    check({6, 2, 8, 0, 4, 7, 9, null, null, 3, 5}, 0, 5, 2);   // split lower down, not at the root
    check({5, 3, 8, 2, 4, 7, 9}, 4, 4, 4);                     // p == q (a node is its own descendant)
    {                                                          // 1e5-node right chain: approach 1 is
        TreeNode* root = new TreeNode(0);                      // iterative, so no stack risk
        TreeNode* cur = root;
        vector<TreeNode*> nodes{root};
        for (int i = 1; i < 100000; ++i) { cur->right = new TreeNode(i); cur = cur->right; nodes.push_back(cur); }
        assert(Solution().lowestCommonAncestor(root, nodes[40000], nodes[99999])->val == 40000);
        assert(Solution().lowestCommonAncestor(root, nodes[0], nodes[1])->val == 0);
    }
    {                                                          // values span the stated +-1e9 range
        TreeNode* root = build({0, -1000000000, 1000000000});
        TreeNode* p = find(root, -1000000000), *q = find(root, 1000000000);
        assert(Solution().lowestCommonAncestor(root, p, q)->val == 0);
    }
    puts("lowest-common-ancestor-of-a-binary-search-tree: ok");
}
#endif
