// house-robber-iii | LC 337 | Medium | https://leetcode.com/problems/house-robber-iii/
// Approaches: 1) post-order DFS returning the {rob, skip} pair, one pass O(n)  <- primary
//             2) memoized rob(node) = max(val + grandchildren, children), the direct translation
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

// ===== Approach 1: one post-order pass, two values per node. Time O(n), Space O(h). PRIMARY.
// Each node answers two questions at once:
//   rob  = best total for this subtree WHEN this node is robbed  = val + skip(left) + skip(right)
//   skip = best total for this subtree when it is NOT robbed     = max(rob,skip) of each child
// "skip" takes the max per child, not skip(child): not robbing a node does not forbid robbing its
// child, it only allows it. Answer is max(rob(root), skip(root)).
// Bounds: 1e4 nodes * 1e4 each = 1e8 worst case, inside int. Depth can be 1e4 (a chain), which is
// fine for recursion here.
class Solution {
public:
    int rob(TreeNode* root) {
        auto [r, s] = dfs(root);
        return max(r, s);
    }
private:
    // returns {rob this node, skip this node}
    pair<int, int> dfs(TreeNode* node) {
        if (!node) return {0, 0};
        auto [lr, ls] = dfs(node->left);
        auto [rr, rs] = dfs(node->right);
        return {node->val + ls + rs, max(lr, ls) + max(rr, rs)};
    }
};

// ===== Approach 2: memoized recursion on the grandchildren. Time O(n), Space O(n).
// The literal reading of the problem: either rob this node and skip straight to the four
// grandchildren, or do not and take both children. Without the memo this is exponential, because
// each grandchild is re-solved once per grandparent; the map makes it O(n) but with hashing
// overhead and a second traversal per node. Kept because it is the formulation people write first,
// and it is a genuinely different recurrence, so it works as the test oracle for approach 1.
class SolutionMemo {
public:
    int rob(TreeNode* root) {
        memo_.clear();
        return solve(root);
    }
private:
    unordered_map<TreeNode*, int> memo_;
    int solve(TreeNode* node) {
        if (!node) return 0;
        auto it = memo_.find(node);
        if (it != memo_.end()) return it->second;
        int take = node->val;
        if (node->left)  take += solve(node->left->left)  + solve(node->left->right);
        if (node->right) take += solve(node->right->left) + solve(node->right->right);
        int leave = solve(node->left) + solve(node->right);
        return memo_[node] = max(take, leave);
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
    assert(Solution().rob(root) == want);
    assert(SolutionMemo().rob(root) == want);
}

int main() {
    check({3, 2, 3, null, 3, null, 1}, 7);        // sample 1: 3 + 3 + 1, root plus two grandchildren
    check({3, 4, 5, 1, 3, null, 1}, 9);           // sample 2: 4 + 5, the children beat the root
    check({0}, 0);                                // single node at the low end of the value range
    check({10000}, 10000);                        // single node at the high end
    check({1, 2}, 2);                             // parent-child: only the larger one
    check({2, 1, 1}, 2);                          // root alone beats both children
    check({2, 1, 3}, 4);                          // both children beat the root
    check({4, 1, null, 2, null, 3}, 7);           // left chain 4-1-2-3: take 4 and 3
    check({1, null, 1, null, 1, null, 1}, 2);     // right chain of four 1s: alternate
    {   // randomized cross-check of the pair DFS against the grandchildren recurrence
        mt19937 rng(337);
        for (int trial = 0; trial < 500; ++trial) {
            int n = 1 + (int)(rng() % 14);
            vector<TreeNode*> nodes{new TreeNode((int)(rng() % 20))};
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode((int)(rng() % 20));
                while (true) {                    // attach at a random free slot
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            assert(Solution().rob(nodes[0]) == SolutionMemo().rob(nodes[0]));
        }
    }
    {   // 1e4 nodes at the stated limit, a left chain of 10000s: rob every other house
        TreeNode* root = new TreeNode(10000);
        TreeNode* cur = root;
        for (int i = 1; i < 10000; ++i) { cur->left = new TreeNode(10000); cur = cur->left; }
        assert(Solution().rob(root) == 5000 * 10000);    // 5e7, still inside int
    }
    {   // perfect tree of 14 levels, 16383 nodes, all values 1. For an unweighted tree every leaf
        // is in some maximum independent set, so the optimum here alternates upward FROM THE
        // LEAVES: levels 13, 11, ..., 1. That beats levels 0, 2, ..., 12 (10922 vs 5461), which is
        // the easy thing to assume and is wrong.
        function<TreeNode*(int)> make = [&](int levels) -> TreeNode* {
            if (levels == 0) return nullptr;
            TreeNode* n = new TreeNode(1);
            n->left = make(levels - 1);
            n->right = make(levels - 1);
            return n;
        };
        TreeNode* root = make(14);
        int want = 0;
        for (int d = 13; d >= 0; d -= 2) want += 1 << d;  // 8192 + 2048 + ... + 2 = 10922
        assert(want == 10922);
        assert(Solution().rob(root) == want);
        assert(SolutionMemo().rob(root) == want);
    }
    puts("house-robber-iii: ok");
}
#endif
