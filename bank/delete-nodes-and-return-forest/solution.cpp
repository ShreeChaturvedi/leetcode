// delete-nodes-and-return-forest | LC 1110 | Medium | https://leetcode.com/problems/delete-nodes-and-return-forest/
// Approaches: 1) DFS carrying an "is this a root right now" flag O(n)  <- primary
//             2) the same rule on an explicit stack, no recursion
#include <bits/stdc++.h>
using namespace std;

// LeetCode already declares TreeNode; it is repeated here so the file compiles standalone.
// Paste from `class Solution` down.
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: DFS with an isRoot flag. Time O(n + d), Space O(h + d). PRIMARY.
// The whole problem is one predicate. A surviving node is a root of the output forest exactly when
//
//     it is not deleted  AND  (it is the original root  OR  its parent was deleted)
//
// Nothing else creates a root. In particular a node does NOT become a root because its sibling or a
// grandparent went away, and a deleted node never enters the forest even if its parent was deleted
// too. So the flag passed down to a child is precisely "was I, the parent, deleted", and the child
// asks that question about its own parent, not about anything higher up.
//
// The second job is detaching. A deleted node returns nullptr, and the parent assigns that return
// value straight into node->left / node->right, so the edge into a deleted node disappears in the
// same pass that discovers it. Recursing before the assignment matters: the deleted node's own
// children still have to be visited to be promoted, and they are reachable only through the pointer
// that is about to be overwritten.
//
// n <= 1000 with distinct values 1..1000, so a hash set of the delete list is O(1) per query, and a
// 1000-node chain is the deepest the recursion can get.
class Solution {
public:
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        unordered_set<int> doomed(to_delete.begin(), to_delete.end());
        vector<TreeNode*> forest;
        function<TreeNode*(TreeNode*, bool)> dfs = [&](TreeNode* node, bool isRoot) -> TreeNode* {
            if (!node) return nullptr;
            bool deleted = doomed.count(node->val) > 0;
            if (isRoot && !deleted) forest.push_back(node);
            node->left = dfs(node->left, deleted);             // children are roots iff I am deleted
            node->right = dfs(node->right, deleted);
            return deleted ? nullptr : node;                   // tells my parent to drop the edge
        };
        dfs(root, true);                                       // the original root counts as a root
        return forest;
    }
};

// ===== Approach 2: same rule, explicit stack. Time O(n + d), Space O(n + d).
// Kept because it makes the detach step concrete: the child pointer can be cleared the moment the
// child is known to be deleted, as long as the child has already been pushed, since the stack is
// what keeps the doomed subtree reachable after the edge is gone.
class SolutionIterative {
public:
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        unordered_set<int> doomed(to_delete.begin(), to_delete.end());
        vector<TreeNode*> forest;
        if (!root) return forest;
        vector<pair<TreeNode*, bool>> stk{{root, true}};       // (node, is it a forest root)
        while (!stk.empty()) {
            auto [node, isRoot] = stk.back();
            stk.pop_back();
            bool deleted = doomed.count(node->val) > 0;
            if (isRoot && !deleted) forest.push_back(node);
            if (node->left) {
                stk.push_back({node->left, deleted});
                if (doomed.count(node->left->val)) node->left = nullptr;
            }
            if (node->right) {
                stk.push_back({node->right, deleted});
                if (doomed.count(node->right->val)) node->right = nullptr;
            }
        }
        return forest;
    }
};

#ifndef LEETCODE_SUBMIT
static TreeNode* build(const vector<int>& level) {              // -1 is null; real values are 1..1000
    if (level.empty() || level[0] == -1) return nullptr;
    TreeNode* root = new TreeNode(level[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < level.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < level.size()) {
            if (level[i] != -1) { cur->left = new TreeNode(level[i]); q.push(cur->left); }
            ++i;
        }
        if (i < level.size()) {
            if (level[i] != -1) { cur->right = new TreeNode(level[i]); q.push(cur->right); }
            ++i;
        }
    }
    return root;
}
static void ser(TreeNode* n, string& s) {                       // preorder with null markers
    if (!n) { s += "#,"; return; }
    s += to_string(n->val) + ",";
    ser(n->left, s);
    ser(n->right, s);
}
static string ser(TreeNode* n) { string s; ser(n, s); return s; }

static void check(vector<int> level, vector<int> toDelete, vector<vector<int>> wantForest) {
    vector<string> want;
    for (auto& f : wantForest) want.push_back(ser(build(f)));
    sort(want.begin(), want.end());
    for (int impl = 0; impl < 2; ++impl) {
        TreeNode* root = build(level);                          // fresh tree: both impls mutate it
        vector<int> td = toDelete;
        vector<TreeNode*> got = impl == 0 ? Solution().delNodes(root, td)
                                          : SolutionIterative().delNodes(root, td);
        vector<string> gs;
        for (auto* t : got) gs.push_back(ser(t));
        sort(gs.begin(), gs.end());                             // the forest may come back in any order
        assert(gs == want);
    }
}
int main() {
    check({1, 2, 3, 4, 5, 6, 7}, {3, 5}, {{1, 2, -1, 4}, {6}, {7}});   // sample 1
    check({1, 2, 4, -1, 3}, {3}, {{1, 2, 4}});                         // sample 2
    check({1}, {1}, {});                                               // delete the only node: empty forest
    check({1}, {2}, {{1}});                                            // to_delete misses everything
    check({1, 2, 3}, {}, {{1, 2, 3}});                                 // nothing to delete
    check({1, 2, 3}, {1}, {{2}, {3}});                                 // deleting the root promotes both kids
    check({1, 2, 3}, {2, 3}, {{1}});                                   // both leaves go, root stays alone
    check({1, 2, 3}, {1, 2, 3}, {});                                   // delete everything
    check({1, 2, -1, 3, -1, 4}, {2}, {{1}, {3, 4}});                   // left chain: 3 is promoted, 4 rides
                                                                       // along and is NOT a separate root
    check({1, 2, 3, 4, 5}, {2, 4}, {{1, -1, 3}, {5}});                 // parent and one child both deleted:
                                                                       // 5 is promoted, 4's absence is not
                                                                       // a second promotion
    check({1, 2, 3, 4, 5, 6, 7}, {1, 2, 3}, {{4}, {5}, {6}, {7}});     // whole top layer removed
    check({1, 2, 3, 4, 5, 6, 7}, {4, 5, 6, 7}, {{1, 2, 3}});           // whole bottom layer removed
    {   // 1000-node right chain, the stated maximum, deleting every even value.
        // Every odd node's parent is deleted, so the forest is 500 single-node trees.
        vector<int> chain;
        for (int v = 1; v <= 1000; ++v) chain.push_back(v);
        vector<int> toDelete;
        for (int v = 2; v <= 1000; v += 2) toDelete.push_back(v);
        for (int impl = 0; impl < 2; ++impl) {
            TreeNode* root = new TreeNode(1);
            TreeNode* cur = root;
            for (int v = 2; v <= 1000; ++v) { cur->right = new TreeNode(v); cur = cur->right; }
            vector<int> td = toDelete;
            vector<TreeNode*> got = impl == 0 ? Solution().delNodes(root, td)
                                              : SolutionIterative().delNodes(root, td);
            assert(got.size() == 500);
            vector<int> vals;
            for (auto* t : got) {
                assert(!t->left && !t->right);                  // each survivor is isolated
                vals.push_back(t->val);
            }
            sort(vals.begin(), vals.end());
            for (int i = 0; i < 500; ++i) assert(vals[i] == 2 * i + 1);
        }
    }
    {   // a null root is not in the constraints but must not crash
        vector<int> td{1};
        assert(Solution().delNodes(nullptr, td).empty());
        assert(SolutionIterative().delNodes(nullptr, td).empty());
    }
    puts("delete-nodes-and-return-forest: ok");
}
#endif
