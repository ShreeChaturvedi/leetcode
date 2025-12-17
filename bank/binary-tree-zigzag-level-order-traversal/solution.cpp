// binary-tree-zigzag-level-order-traversal | LC 103 | Medium
// https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/
// Approaches: 1) BFS by level, reverse odd levels O(n)  <- primary  2) DFS with depth, write into
// level buckets, reverse odd levels at the end O(n)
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

// ===== Approach 1: BFS one level at a time. Time O(n), Space O(width). PRIMARY.
// Do NOT alternate the enqueue order to get the zigzag; that breaks the next level's order.
// Enqueue left-then-right always and fill the level vector back-to-front on odd levels, which
// costs nothing extra because the level's size is known before the inner loop starts.
class Solution {
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> out;
        if (!root) return out;                       // the tree can be empty
        queue<TreeNode*> q;
        q.push(root);
        bool rightToLeft = false;
        while (!q.empty()) {
            int sz = (int)q.size();
            vector<int> level(sz);
            for (int i = 0; i < sz; ++i) {
                TreeNode* n = q.front(); q.pop();
                level[rightToLeft ? sz - 1 - i : i] = n->val;
                if (n->left) q.push(n->left);
                if (n->right) q.push(n->right);
            }
            out.push_back(std::move(level));
            rightToLeft = !rightToLeft;
        }
        return out;
    }
};

// ===== Approach 2: DFS carrying the depth. Time O(n), Space O(height) plus the output.
// Same buckets, no queue. Kept because it is the version that generalizes to "collect per depth".
class SolutionDFS {
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        vector<vector<int>> out;
        dfs(root, 0, out);
        for (size_t d = 1; d < out.size(); d += 2) reverse(out[d].begin(), out[d].end());
        return out;
    }
private:
    void dfs(TreeNode* n, int d, vector<vector<int>>& out) {
        if (!n) return;
        if ((int)out.size() == d) out.push_back({});
        out[d].push_back(n->val);
        dfs(n->left, d + 1, out);
        dfs(n->right, d + 1, out);
    }
};

#ifndef LEETCODE_SUBMIT
// Build from a LeetCode level-order array; INT_MIN stands for null.
static TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == INT_MIN) return nullptr;
    vector<TreeNode*> nodes;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* n = q.front(); q.pop();
        if (i < a.size()) { if (a[i] != INT_MIN) { n->left  = new TreeNode(a[i]); q.push(n->left); }  ++i; }
        if (i < a.size()) { if (a[i] != INT_MIN) { n->right = new TreeNode(a[i]); q.push(n->right); } ++i; }
    }
    return root;
}
static const int N = INT_MIN;

static void check(const vector<int>& a, const vector<vector<int>>& want) {
    assert(Solution().zigzagLevelOrder(build(a)) == want);
    assert(SolutionDFS().zigzagLevelOrder(build(a)) == want);
}

int main() {
    check({3, 9, 20, N, N, 15, 7}, {{3}, {20, 9}, {15, 7}});   // sample 1
    check({1}, {{1}});                                         // sample 2, single node
    check({}, {});                                             // sample 3, empty tree
    check({1, 2, N, 3, N, 4}, {{1}, {2}, {3}, {4}});           // left-leaning chain, one node per level
    check({1, N, 2, N, 3, N, 4}, {{1}, {2}, {3}, {4}});        // right-leaning chain
    check({1, 2, 3, 4, 5, 6, 7},                               // full tree, three levels
          {{1}, {3, 2}, {4, 5, 6, 7}});
    check({0, -100, 100}, {{0}, {100, -100}});                 // value range boundaries

    {   // 2000 nodes at the stated limit: a left chain, so 2000 levels of one node each
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        for (int i = 1; i < 2000; ++i) { cur->left = new TreeNode(i % 101 - 100); cur = cur->left; }
        auto got = Solution().zigzagLevelOrder(root);
        assert(got.size() == 2000);
        for (auto& lv : got) assert(lv.size() == 1);
        assert(got[0][0] == 0 && got[1][0] == 1 % 101 - 100);
    }
    {   // perfect tree of depth 10 (1023 nodes): every level alternates direction
        function<TreeNode*(int, int)> mk = [&](int d, int v) -> TreeNode* {
            if (d == 0) return nullptr;
            TreeNode* n = new TreeNode(v % 201 - 100);
            n->left = mk(d - 1, 2 * v);
            n->right = mk(d - 1, 2 * v + 1);
            return n;
        };
        TreeNode* r = mk(10, 1);
        auto a = Solution().zigzagLevelOrder(r);
        auto b = SolutionDFS().zigzagLevelOrder(r);
        assert(a == b);
        assert(a.size() == 10 && a[9].size() == 512);
    }
    puts("binary-tree-zigzag-level-order-traversal: ok");
}
#endif
