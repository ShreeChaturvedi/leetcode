// invert-binary-tree | LC 226 | Easy | https://leetcode.com/problems/invert-binary-tree/
// Approaches: 1) recursive swap O(n)  <- primary   2) iterative BFS swap O(n)
// C++ only: nothing about the mirror changes between languages.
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

// ===== Approach 1: recursion, swap the children at every node. Time O(n), Space O(h). PRIMARY.
// Swap first or recurse first, both work: the swap at a node is independent of its subtrees.
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;
        swap(root->left, root->right);
        invertTree(root->left);
        invertTree(root->right);
        return root;
    }
};

// ===== Approach 2: iterative BFS. Time O(n), Space O(w). No recursion, same visit-and-swap.
class SolutionBFS {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (!root) return nullptr;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* cur = q.front(); q.pop();
            swap(cur->left, cur->right);
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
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

static bool same(TreeNode* a, TreeNode* b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}

static void check(initializer_list<optional<int>> in, initializer_list<optional<int>> want) {
    assert(same(Solution().invertTree(build(in)), build(want)));
    assert(same(SolutionBFS().invertTree(build(in)), build(want)));
}

int main() {
    check({4, 2, 7, 1, 3, 6, 9}, {4, 7, 2, 9, 6, 3, 1});   // sample 1
    check({2, 1, 3}, {2, 3, 1});                            // sample 2
    check({}, {});                                          // sample 3, empty
    check({1}, {1});                                        // single node
    check({1, 2, null, 3}, {1, null, 2, null, 3});          // left-skewed becomes right-skewed
    check({1, 2, 2, 3, 4, 4, 3}, {1, 2, 2, 3, 4, 4, 3});    // symmetric tree is its own mirror
    {                                                       // inverting twice is the identity
        TreeNode* t = build({5, 3, 8, 1, 4, 7, 9});
        assert(same(Solution().invertTree(Solution().invertTree(t)), build({5, 3, 8, 1, 4, 7, 9})));
    }
    puts("invert-binary-tree: ok");
}
#endif
