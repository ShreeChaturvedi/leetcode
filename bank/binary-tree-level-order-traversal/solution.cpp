// binary-tree-level-order-traversal | LC 102 | Medium | https://leetcode.com/problems/binary-tree-level-order-traversal/
// Approaches: 1) BFS queue, one level per outer iteration O(n)  <- primary   2) DFS carrying the depth O(n)
// C++ only: same queue, same recursion, in every language.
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

// ===== Approach 1: BFS. Time O(n), Space O(w) widest level. PRIMARY.
// The whole trick is snapshotting q.size() before the inner loop: that count IS the current level,
// and the children pushed inside the loop belong to the next one.
class Solution {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> out;
        if (!root) return out;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int sz = (int)q.size();
            vector<int> level;
            level.reserve(sz);
            for (int i = 0; i < sz; ++i) {
                TreeNode* cur = q.front(); q.pop();
                level.push_back(cur->val);
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
            out.push_back(move(level));
        }
        return out;
    }
};

// ===== Approach 2: DFS with the depth as an index. Time O(n), Space O(h).
// Preorder still fills each row left to right, because within a level DFS reaches the left subtree's
// nodes before the right subtree's. Worth knowing: it generalizes to "collect per depth" problems
// where BFS is awkward (e.g. right side view, vertical order).
class SolutionDFS {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        vector<vector<int>> out;
        dfs(root, 0, out);
        return out;
    }
private:
    void dfs(TreeNode* node, int depth, vector<vector<int>>& out) {
        if (!node) return;
        if ((int)out.size() == depth) out.push_back({});   // first node seen at this depth
        out[depth].push_back(node->val);
        dfs(node->left, depth + 1, out);
        dfs(node->right, depth + 1, out);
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

static void check(initializer_list<optional<int>> in, vector<vector<int>> want) {
    TreeNode* root = build(in);
    assert(Solution().levelOrder(root) == want);
    assert(SolutionDFS().levelOrder(root) == want);
}

int main() {
    check({3, 9, 20, null, null, 15, 7}, {{3}, {9, 20}, {15, 7}});   // sample 1
    check({1}, {{1}});                                               // sample 2
    check({}, {});                                                   // sample 3, empty
    check({1, 2, 3, 4, null, null, 5},                               // holes inside a level
          {{1}, {2, 3}, {4, 5}});
    check({1, null, 2, null, 3, null, 4},                            // right-skewed: one node per level
          {{1}, {2}, {3}, {4}});
    {                                                                // 2000 nodes, the stated limit,
        TreeNode* root = new TreeNode(0);                            // as a left-skewed chain
        TreeNode* cur = root;
        for (int i = 1; i < 2000; ++i) { cur->left = new TreeNode(i); cur = cur->left; }
        auto got = Solution().levelOrder(root);
        assert(got.size() == 2000);
        assert(got[1999] == vector<int>{1999});
        assert(got == SolutionDFS().levelOrder(root));
    }
    puts("binary-tree-level-order-traversal: ok");
}
#endif
