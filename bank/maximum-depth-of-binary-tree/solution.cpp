// maximum-depth-of-binary-tree | LC 104 | Easy | https://leetcode.com/problems/maximum-depth-of-binary-tree/
// Approaches: 1) recursive DFS O(n)  <- primary   2) iterative BFS, count levels O(n)
// C++ only: the Python is the same three lines with different keywords.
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

// ===== Approach 1: recursive DFS. Time O(n), Space O(h) stack. PRIMARY.
// depth(node) = 1 + max(depth(left), depth(right)), depth(null) = 0.
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }
};

// ===== Approach 2: iterative BFS, one pass per level. Time O(n), Space O(w) widest level.
// The reason to know it: n can be 1e4 and a fully skewed tree is 1e4 stack frames deep. This
// version never recurses, so it cannot blow the stack no matter how degenerate the shape is.
class SolutionBFS {
public:
    int maxDepth(TreeNode* root) {
        if (!root) return 0;
        queue<TreeNode*> q;
        q.push(root);
        int depth = 0;
        while (!q.empty()) {
            ++depth;
            for (int k = (int)q.size(); k > 0; --k) {   // fix the level size BEFORE pushing children
                TreeNode* cur = q.front(); q.pop();
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
        }
        return depth;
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

static void check(TreeNode* root, int want) {
    assert(Solution().maxDepth(root) == want);
    assert(SolutionBFS().maxDepth(root) == want);
}

int main() {
    check(build({3, 9, 20, null, null, 15, 7}), 3);   // sample 1
    check(build({1, null, 2}), 2);                    // sample 2, right-only chain
    check(build({}), 0);                              // empty tree
    check(build({0}), 1);                             // single node (val 0, not a null marker)
    check(build({1, 2, null, 3, null, 4}), 4);        // left-leaning, depth != node count/2
    {                                                 // left-skewed chain of 10000: the stated n limit
        TreeNode* root = new TreeNode(1);
        TreeNode* cur = root;
        for (int i = 1; i < 10000; ++i) { cur->left = new TreeNode(1); cur = cur->left; }
        check(root, 10000);
    }
    puts("maximum-depth-of-binary-tree: ok");
}
#endif
