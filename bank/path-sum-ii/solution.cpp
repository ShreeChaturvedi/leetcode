// path-sum-ii | LC 113 | Medium | https://leetcode.com/problems/path-sum-ii/
// Approaches: 1) DFS with one shared path vector, push/pop backtracking O(n) space  <- primary
//             2) DFS passing the path by value: same answer, O(n) copies, kept for the contrast
//             3) iterative DFS carrying (node, remaining, path) on an explicit stack
// C++ only: backtracking bookkeeping, identical in any language.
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

// ===== Approach 1: DFS, one path vector, push before recursing and pop after. PRIMARY.
// Time O(n^2) worst case (n/2 leaves each copying a path of length up to n into the output; the
// traversal itself is O(n)). Space O(h) besides the output.
//
// Two things people get wrong:
//   - "leaf" means BOTH children null. A node with one child is not a leaf, so a partial sum that
//     hits the target at such a node must not be reported. Testing `!node` instead would also
//     report every root-to-null path twice.
//   - values can be negative (-1000 <= val), so you cannot prune when the running sum passes the
//     target. There is no early exit here; every root-to-leaf path must be walked.
class Solution {
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<vector<int>> out;
        vector<int> path;
        dfs(root, targetSum, path, out);
        return out;
    }
private:
    void dfs(TreeNode* n, int rest, vector<int>& path, vector<vector<int>>& out) {
        if (!n) return;
        path.push_back(n->val);
        rest -= n->val;
        if (!n->left && !n->right && rest == 0) out.push_back(path);   // leaf and exact
        dfs(n->left,  rest, path, out);
        dfs(n->right, rest, path, out);
        path.pop_back();                                               // undo, this is the backtrack
    }
};

// ===== Approach 2: same DFS, path passed by value. Time O(n * h) extra copying, Space O(n * h).
// Reads cleaner and needs no pop, which is why it is the common first draft. At n = 5000 in a
// skewed tree it copies a vector of length up to 5000 at every one of 5000 calls: 1.25e7 int
// copies for an answer that may be empty. The pop_back in approach 1 is what buys that back.
class SolutionCopyPath {
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<vector<int>> out;
        dfs(root, targetSum, {}, out);
        return out;
    }
private:
    void dfs(TreeNode* n, int rest, vector<int> path, vector<vector<int>>& out) {
        if (!n) return;
        path.push_back(n->val);
        rest -= n->val;
        if (!n->left && !n->right && rest == 0) { out.push_back(path); return; }
        dfs(n->left,  rest, path, out);
        dfs(n->right, rest, path, out);
    }
};

// ===== Approach 3: explicit stack. Time O(n * h), Space O(n * h).
// No recursion, so no stack-depth risk on a 5000-node chain. Pushing right before left keeps the
// output in the same left-to-right order the recursive versions produce. The state carried per
// frame is the full path, which is the price of dropping the call stack that held it implicitly.
class SolutionIterative {
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<vector<int>> out;
        if (!root) return out;
        struct Frame { TreeNode* node; int rest; vector<int> path; };
        vector<Frame> st{{root, targetSum, {}}};
        while (!st.empty()) {
            Frame f = std::move(st.back());
            st.pop_back();
            f.path.push_back(f.node->val);
            int rest = f.rest - f.node->val;
            if (!f.node->left && !f.node->right) {
                if (rest == 0) out.push_back(f.path);
                continue;
            }
            if (f.node->right) st.push_back({f.node->right, rest, f.path});
            if (f.node->left)  st.push_back({f.node->left,  rest, f.path});
        }
        return out;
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

static void check(initializer_list<optional<int>> tree, int target, vector<vector<int>> want) {
    TreeNode* t = build(tree);
    assert(Solution().pathSum(t, target) == want);
    assert(SolutionCopyPath().pathSum(t, target) == want);
    assert(SolutionIterative().pathSum(t, target) == want);
}

int main() {
    check({5, 4, 8, 11, null, 13, 4, 7, 2, null, null, 5, 1}, 22,
          {{5, 4, 11, 2}, {5, 8, 4, 5}});                            // sample 1
    check({1, 2, 3}, 5, {});                                         // sample 2, no path works
    check({1, 2}, 0, {});                                            // sample 3
    check({}, 0, {});                                                // empty tree, n = 0 is allowed
    check({1}, 1, {{1}});                                            // single node hit
    check({1}, 0, {});                                               // single node miss

    // A node whose running sum hits the target but which is NOT a leaf. Reporting {1,1} here is
    // the classic bug; the only real path is {1,1,-2} with sum 0.
    check({1, 1, null, -2, null}, 2, {});
    check({1, 1, null, -2, null}, 0, {{1, 1, -2}});

    // Negative values mean no pruning: this path overshoots to 1000 before coming back to 0.
    check({1000, -1000, null, 0, null}, 0, {{1000, -1000, 0}});

    // Several leaves matching, plus zero-valued nodes so a prefix can repeat the target.
    check({0, 0, 0, 0, 0, 0, 0}, 0, {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}});

    // Target reachable only through the right spine.
    check({1, 2, 3, null, null, null, 4}, 8, {{1, 3, 4}});

    {   // 5000 nodes, the stated limit, as a right-skewed chain of 1s. One path, length 5000.
        // Also the depth check for the recursive versions.
        int n = 5000;
        TreeNode* root = new TreeNode(1);
        TreeNode* cur = root;
        for (int i = 1; i < n; ++i) { cur->right = new TreeNode(1); cur = cur->right; }
        vector<vector<int>> got = Solution().pathSum(root, n);
        assert(got.size() == 1 && got[0] == vector<int>(n, 1));
        assert(Solution().pathSum(root, n - 1).empty());             // no prefix counts, leaf only
        assert(SolutionIterative().pathSum(root, n) == got);
    }
    {   // random trees: all three implementations must agree exactly, order included
        mt19937 rng(113);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 30);
            vector<TreeNode*> nodes{new TreeNode((int)(rng() % 5) - 2)};
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode((int)(rng() % 5) - 2);
                while (true) {
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            for (int target = -4; target <= 4; ++target) {
                vector<vector<int>> a = Solution().pathSum(nodes[0], target);
                assert(SolutionCopyPath().pathSum(nodes[0], target) == a);
                assert(SolutionIterative().pathSum(nodes[0], target) == a);
                for (auto& p : a) assert(accumulate(p.begin(), p.end(), 0) == target);
            }
        }
    }
    puts("path-sum-ii: ok");
}
#endif
