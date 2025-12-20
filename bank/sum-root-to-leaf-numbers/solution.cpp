// sum-root-to-leaf-numbers | LC 129 | Medium | https://leetcode.com/problems/sum-root-to-leaf-numbers/
// Approaches: 1) DFS carrying the number built so far, add only at leaves O(n) <- primary
//             2) iterative DFS with an explicit (node, value) stack O(n), no recursion
// The one thing to get right is the definition of a leaf: no left AND no right. A node with a
// single child is on the path, not the end of it, so [1,2] is 12 and not 12 + 1. Depth <= 10 and
// the answer is promised to fit in a 32-bit int, so no overflow guard is needed and no leading-zero
// handling either: cur*10 + val builds 0 -> 1 as the number 1 on its own.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: recursive DFS, value passed down. Time O(n), Space O(h) <= O(10). PRIMARY.
class Solution {
public:
    int sumNumbers(TreeNode* root) { return dfs(root, 0); }
private:
    int dfs(TreeNode* node, int cur) {
        if (!node) return 0;
        cur = cur * 10 + node->val;
        if (!node->left && !node->right) return cur;        // leaf: the path ends, bank the number
        return dfs(node->left, cur) + dfs(node->right, cur);
    }
};

// ===== Approach 2: iterative, explicit stack of (node, prefix). Time O(n), Space O(h).
// Same traversal without recursion. Useful when the depth bound is not given; here it is 10, so
// this is a stylistic alternative rather than a necessary one.
class SolutionIterative {
public:
    int sumNumbers(TreeNode* root) {
        if (!root) return 0;
        int total = 0;
        vector<pair<TreeNode*, int>> st{{root, 0}};
        while (!st.empty()) {
            auto [node, cur] = st.back();
            st.pop_back();
            cur = cur * 10 + node->val;
            if (!node->left && !node->right) { total += cur; continue; }
            if (node->left) st.push_back({node->left, cur});
            if (node->right) st.push_back({node->right, cur});
        }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
// LeetCode level-order notation: nullopt is the "null" in [4,9,0,5,1].
static TreeNode* build(const vector<optional<int>>& level) {
    if (level.empty() || !level[0]) return nullptr;
    TreeNode* root = new TreeNode(*level[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < level.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < level.size() && level[i]) cur->left = new TreeNode(*level[i]);
        ++i;
        if (i < level.size() && level[i]) cur->right = new TreeNode(*level[i]);
        ++i;
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    return root;
}

static void both(const vector<optional<int>>& level, int want) {
    assert(Solution().sumNumbers(build(level)) == want);
    assert(SolutionIterative().sumNumbers(build(level)) == want);
}

int main() {
    both({1, 2, 3}, 25);                                   // sample 1: 12 + 13
    both({4, 9, 0, 5, 1}, 1026);                           // sample 2: 495 + 491 + 40
    both({5}, 5);                                          // single node, which is itself a leaf
    both({0}, 0);
    both({1, 2}, 12);                                      // one child: 1 is NOT a leaf, so not 12 + 1
    both({0, 1}, 1);                                       // leading zero: the path 0->1 is the number 1
    both({1, nullopt, 2, nullopt, 3}, 123);                // right-skewed chain
    {   // depth 10, the stated maximum: a left chain 1,0,0,... is the number 1000000000, still int32
        TreeNode* root = new TreeNode(1);
        TreeNode* cur = root;
        for (int i = 1; i < 10; ++i) { cur->left = new TreeNode(0); cur = cur->left; }
        assert(Solution().sumNumbers(root) == 1000000000);
        assert(SolutionIterative().sumNumbers(root) == 1000000000);
    }
    {   // perfect tree of depth 7, 64 leaves of 7 digits each; cross-check the two walkers
        vector<optional<int>> level;
        for (int i = 0; i < 127; ++i) level.push_back((i % 9) + 1);
        int a = Solution().sumNumbers(build(level)), b = SolutionIterative().sumNumbers(build(level));
        assert(a == b && a > 0);
    }
    {   // 1000 nodes, the stated node limit, as a complete depth-10 tree. The values have to be 0:
        // depth 10 forces ~500 leaves, and any nonzero digit up top would put every path near 1e9,
        // so a legal max-size case (answer fits in int32) is necessarily almost all zeros.
        vector<optional<int>> level(1000, optional<int>(0));
        assert(Solution().sumNumbers(build(level)) == 0);
        assert(SolutionIterative().sumNumbers(build(level)) == 0);
    }
    puts("sum-root-to-leaf-numbers: ok");
}
#endif
