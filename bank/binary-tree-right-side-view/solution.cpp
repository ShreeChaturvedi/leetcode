// binary-tree-right-side-view | LC 199 | Medium | https://leetcode.com/problems/binary-tree-right-side-view/
// Approaches: 1) DFS right child first, take the first node seen at each depth, O(n) <- primary
//             2) BFS level order, take the last node of each level, O(n)
// "Right side view" is not "the rightmost spine": a node hidden behind nothing at its depth still
// shows, so the answer is one value per depth, not a root-to-leaf path.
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

// ===== Approach 1: pre-order DFS visiting right before left. Time O(n), Space O(h). PRIMARY.
// Visiting right first means the first node reached at depth d is the rightmost one at that depth.
// `out.size() == depth` is exactly the test for "nothing recorded at this depth yet".
class Solution {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> out;
        dfs(root, 0, out);
        return out;
    }
private:
    void dfs(TreeNode* node, int depth, vector<int>& out) {
        if (!node) return;
        if ((int)out.size() == depth) out.push_back(node->val);
        dfs(node->right, depth + 1, out);
        dfs(node->left,  depth + 1, out);
    }
};

// ===== Approach 2: BFS, last node of each level. Time O(n), Space O(w). Iterative, no recursion depth risk.
// With n up to 100 the recursion in approach 1 is safe, but on a 1e5-node skewed tree this is the
// version that survives.
class SolutionBFS {
public:
    vector<int> rightSideView(TreeNode* root) {
        vector<int> out;
        if (!root) return out;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            int sz = q.size();
            for (int i = 0; i < sz; ++i) {
                TreeNode* cur = q.front(); q.pop();
                if (i == sz - 1) out.push_back(cur->val);   // last of the level == rightmost
                if (cur->left)  q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static const int null = INT_MIN;

// LeetCode level-order array to tree, INT_MIN meaning "absent".
static TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == null) return nullptr;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size()) { if (a[i] != null) { cur->left  = new TreeNode(a[i]); q.push(cur->left);  } ++i; }
        if (i < a.size()) { if (a[i] != null) { cur->right = new TreeNode(a[i]); q.push(cur->right); } ++i; }
    }
    return root;
}

int main() {
    auto check = [](vector<int> level, vector<int> want) {
        TreeNode* t = build(level);
        assert(Solution().rightSideView(t) == want);
        assert(SolutionBFS().rightSideView(t) == want);
    };
    check({1, 2, 3, null, 5, null, 4}, {1, 3, 4});          // sample 1
    check({1, null, 3}, {1, 3});                            // sample 2
    check({}, {});                                          // sample 3: empty tree
    check({1}, {1});                                        // single node
    check({1, 2}, {1, 2});                                  // only a left child: it is still visible
    // the trap: the deepest visible node hangs off the LEFT subtree because the right one is shorter
    check({1, 2, 3, 4, null, null, null, 5}, {1, 3, 4, 5});
    {   // left-skewed chain of 100 nodes, the stated maximum
        vector<int> level;
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        vector<int> want{0};
        for (int i = 1; i < 100; ++i) { cur->left = new TreeNode(i); cur = cur->left; want.push_back(i); }
        assert(Solution().rightSideView(root) == want);
        assert(SolutionBFS().rightSideView(root) == want);
    }
    {   // random trees: DFS and BFS must agree, and the length must equal the height
        mt19937 rng(199);
        for (int trial = 0; trial < 500; ++trial) {
            int n = 1 + (int)(rng() % 20);
            vector<TreeNode*> nodes{new TreeNode((int)(rng() % 201) - 100)};
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode((int)(rng() % 201) - 100);
                while (true) {
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            auto a = Solution().rightSideView(nodes[0]);
            auto b = SolutionBFS().rightSideView(nodes[0]);
            assert(a == b);
            function<int(TreeNode*)> height = [&](TreeNode* t) {
                return t ? 1 + max(height(t->left), height(t->right)) : 0;
            };
            assert((int)a.size() == height(nodes[0]));
        }
    }
    puts("binary-tree-right-side-view: ok");
}
#endif
