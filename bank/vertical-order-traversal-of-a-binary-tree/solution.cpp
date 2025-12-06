// vertical-order-traversal-of-a-binary-tree | LC 987 | Hard | https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/
// Approaches: 1) collect (col, row, val) triples, sort once lexicographically O(n log n)  <- primary
//             2) nested ordered containers: map<col, map<row, multiset<val>>>, no explicit sort
//             3) the wrong one everybody writes: BFS append order, no value tie-break. Kept to fail.
// C++ only: the whole problem is a comparator, and a triple sort says it identically everywhere.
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

// ===== THE POINT OF THIS PROBLEM =====================================================
// The traversal is trivial. The ordering rule is the whole exercise, and it is three keys deep:
//
//     sort by col ASC, then by row ASC, then by VALUE ASC.
//
// That third key is what makes this Hard. Two nodes can share the exact same (row, col) cell, and
// when they do, the answer does NOT use tree order, BFS order, or left-before-right. It uses the
// numeric value. Example 3 in the statement exists only to punish this: [1,2,3,4,6,5,7] and
// [1,2,3,4,5,6,7] have nodes 5 and 6 at the same (2, 0) but swapped in the tree, and both trees
// return the SAME answer [[4],[2],[1,5,6],[3],[7]]. Any solution that appends in traversal order
// passes example 1, passes example 2, and fails example 3.
//
// Corollary: BFS buys you nothing here. It gives row order for free, but you still have to sort
// inside a cell, so you may as well DFS and sort all three keys at once.
// =====================================================================================

// ===== Approach 1: one vector of (col, row, val), one sort. Time O(n log n), Space O(n). PRIMARY.
// tuple's operator< is lexicographic, so the three-key rule is literally the default comparator.
// Emit in that order, then cut a new output column every time col changes.
class Solution {
public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        vector<tuple<int, int, int>> nodes;             // (col, row, val) in exactly the sort order
        dfs(root, 0, 0, nodes);
        sort(nodes.begin(), nodes.end());
        vector<vector<int>> out;
        for (size_t i = 0; i < nodes.size(); ++i) {
            if (i == 0 || get<0>(nodes[i]) != get<0>(nodes[i - 1])) out.push_back({});
            out.back().push_back(get<2>(nodes[i]));
        }
        return out;
    }
private:
    void dfs(TreeNode* n, int row, int col, vector<tuple<int, int, int>>& out) {
        if (!n) return;
        out.push_back({col, row, n->val});
        dfs(n->left,  row + 1, col - 1, out);
        dfs(n->right, row + 1, col + 1, out);
    }
};

// ===== Approach 2: map<col, map<row, multiset<val>>>. Time O(n log n), Space O(n).
// Same three keys, expressed as three nested ordered containers instead of one comparator. The
// multiset is not optional: values inside a cell can repeat (0 <= Node.val <= 1000 says nothing
// about distinctness), and a set would silently drop the duplicate. Slower in practice than one
// flat sort because of the pointer chasing, but it is the version that reads as the spec.
class SolutionNestedMaps {
public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        map<int, map<int, multiset<int>>> grid;
        dfs(root, 0, 0, grid);
        vector<vector<int>> out;
        for (auto& [col, rows] : grid) {
            out.push_back({});
            for (auto& [row, vals] : rows)
                for (int v : vals) out.back().push_back(v);
        }
        return out;
    }
private:
    void dfs(TreeNode* n, int row, int col, map<int, map<int, multiset<int>>>& grid) {
        if (!n) return;
        grid[col][row].insert(n->val);
        dfs(n->left,  row + 1, col - 1, grid);
        dfs(n->right, row + 1, col + 1, grid);
    }
};

// ===== Approach 3: BFS, append in visit order, NO value tie-break. WRONG. Kept on purpose.
// This is the natural first attempt and it is accepted on examples 1 and 2. main() asserts that it
// disagrees with the real answer on example 3, so the file proves the trap instead of describing it.
class SolutionNoTieBreak {
public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        map<int, vector<int>> cols;
        queue<pair<TreeNode*, int>> q;
        if (root) q.push({root, 0});
        while (!q.empty()) {
            auto [n, c] = q.front(); q.pop();
            cols[c].push_back(n->val);                  // row order is right, cell order is not
            if (n->left)  q.push({n->left,  c - 1});
            if (n->right) q.push({n->right, c + 1});
        }
        vector<vector<int>> out;
        for (auto& [c, v] : cols) out.push_back(v);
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

static void check(initializer_list<optional<int>> tree, vector<vector<int>> want) {
    assert(Solution().verticalTraversal(build(tree)) == want);
    assert(SolutionNestedMaps().verticalTraversal(build(tree)) == want);
}

int main() {
    check({3, 9, 20, null, null, 15, 7}, {{9}, {3, 15}, {20}, {7}});          // sample 1
    check({1, 2, 3, 4, 5, 6, 7}, {{4}, {2}, {1, 5, 6}, {3}, {7}});            // sample 2
    check({1, 2, 3, 4, 6, 5, 7}, {{4}, {2}, {1, 5, 6}, {3}, {7}});            // sample 3, THE tie-break

    // The two trees above are mirror-swapped at (2, 0) and must give the same answer.
    assert(Solution().verticalTraversal(build({1, 2, 3, 4, 5, 6, 7}))
           == Solution().verticalTraversal(build({1, 2, 3, 4, 6, 5, 7})));

    // ...and the no-tie-break version proves why it is Hard: right on sample 2, wrong on sample 3.
    assert((SolutionNoTieBreak().verticalTraversal(build({1, 2, 3, 4, 5, 6, 7}))
            == vector<vector<int>>{{4}, {2}, {1, 5, 6}, {3}, {7}}));
    assert((SolutionNoTieBreak().verticalTraversal(build({1, 2, 3, 4, 6, 5, 7}))
            == vector<vector<int>>{{4}, {2}, {1, 6, 5}, {3}, {7}}));          // 6 before 5: WRONG

    check({1}, {{1}});                                                       // single node
    check({1, 2}, {{2}, {1}});                                               // left child only
    check({1, null, 2}, {{1}, {2}});                                         // right child only
    check({0, 0, 0, 0, 0, 0, 0}, {{0}, {0}, {0, 0, 0}, {0}, {0}});           // all equal values

    // Two nodes with the SAME value in the SAME cell (2, 0): a multiset is required here, a plain
    // set would silently drop one of the 4s and return a column of size 2.
    check({1, 2, 3, null, 4, 4, null}, {{2}, {1, 4, 4}, {3}});

    // Rows matter before values: 9 sits above 1 in column 0, so 9 comes first even though 9 > 1.
    check({9, null, 20, 1, null}, {{9, 1}, {20}});

    {   // left-skewed chain of 1000, the stated node limit: 1000 columns of one node each
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        for (int i = 1; i < 1000; ++i) { cur->left = new TreeNode(i); cur = cur->left; }
        vector<vector<int>> got = Solution().verticalTraversal(root);
        assert(got.size() == 1000);
        for (int i = 0; i < 1000; ++i) {
            assert(got[i].size() == 1);
            assert(got[i][0] == 999 - i);                                    // leftmost col first
        }
        assert(SolutionNestedMaps().verticalTraversal(root) == got);
    }
    {   // random trees: the two correct approaches must agree, and the flat output must be
        // non-decreasing under (col, row, val) by construction.
        mt19937 rng(987);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 60);
            vector<TreeNode*> nodes{new TreeNode((int)(rng() % 5))};         // tiny value range
            for (int i = 1; i < n; ++i) {                                    // forces cell collisions
                TreeNode* fresh = new TreeNode((int)(rng() % 5));
                while (true) {
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            vector<vector<int>> a = Solution().verticalTraversal(nodes[0]);
            vector<vector<int>> b = SolutionNestedMaps().verticalTraversal(nodes[0]);
            assert(a == b);
            size_t total = 0;
            for (auto& col : a) {
                total += col.size();
                assert(!col.empty());
            }
            assert(total == (size_t)n);                                      // nothing lost or doubled
        }
    }
    puts("vertical-order-traversal-of-a-binary-tree: ok");
}
#endif
