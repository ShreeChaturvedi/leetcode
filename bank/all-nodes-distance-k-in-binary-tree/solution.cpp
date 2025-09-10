// all-nodes-distance-k-in-binary-tree | LC 863 | Medium | https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/
// Approaches: 1) parent pointers + BFS from target O(n)  <- primary  2) DFS that returns the distance to target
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

// ===== Approach 1: parent map, then BFS. Time O(n), Space O(n). PRIMARY.
// Distance in a tree is only "downward" because the edges point one way. Record each node's parent
// and the tree becomes an undirected graph, at which point "everything exactly k away" is a plain
// BFS stopped at level k. The visited set is what keeps BFS from walking back where it came from.
class Solution {
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        unordered_map<TreeNode*, TreeNode*> parent;
        function<void(TreeNode*, TreeNode*)> link = [&](TreeNode* node, TreeNode* par) {
            if (!node) return;
            parent[node] = par;
            link(node->left, node);
            link(node->right, node);
        };
        link(root, nullptr);

        vector<int> out;
        unordered_set<TreeNode*> seen{target};
        queue<TreeNode*> q;
        q.push(target);
        for (int dist = 0; !q.empty(); ++dist) {
            if (dist == k) {                                    // this whole level is the answer
                while (!q.empty()) { out.push_back(q.front()->val); q.pop(); }
                break;
            }
            for (int sz = q.size(); sz > 0; --sz) {             // expand exactly one level
                TreeNode* u = q.front(); q.pop();
                for (TreeNode* v : {u->left, u->right, parent[u]})
                    if (v && seen.insert(v).second) q.push(v);
            }
        }
        return out;
    }
};

// ===== Approach 2: one DFS, no parent map. Time O(n), Space O(h).
// dfs(node) returns the distance from node down to target, or -1 if target is not in that subtree.
// Only the nodes on the root-to-target path get a non-negative answer. Such a node sits d = L+1
// hops from target, so it is itself an answer when d == k, and its OTHER subtree contributes
// everything k - d - 1 levels deep. Same complexity, no hash maps, easier to get subtly wrong.
class SolutionDFS {
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        vector<int> out;
        dfs(root, target, k, out);
        return out;
    }

private:
    int dfs(TreeNode* node, TreeNode* target, int k, vector<int>& out) {
        if (!node) return -1;
        if (node == target) { subtreeAt(node, k, out); return 0; }
        int L = dfs(node->left, target, k, out);
        if (L >= 0) {
            if (L + 1 == k) out.push_back(node->val);
            else subtreeAt(node->right, k - L - 2, out);
            return L + 1;
        }
        int R = dfs(node->right, target, k, out);
        if (R >= 0) {
            if (R + 1 == k) out.push_back(node->val);
            else subtreeAt(node->left, k - R - 2, out);
            return R + 1;
        }
        return -1;
    }
    void subtreeAt(TreeNode* node, int depth, vector<int>& out) {
        if (!node || depth < 0) return;
        if (depth == 0) { out.push_back(node->val); return; }
        subtreeAt(node->left, depth - 1, out);
        subtreeAt(node->right, depth - 1, out);
    }
};

#ifndef LEETCODE_SUBMIT
// Level-order build with -1 for null. Node values in this problem are 0..500, so -1 is safe.
static TreeNode* build(const vector<int>& level) {
    if (level.empty() || level[0] == -1) return nullptr;
    TreeNode* root = new TreeNode(level[0]);
    queue<TreeNode*> q;
    q.push(root);
    for (size_t i = 1; i < level.size() && !q.empty();) {
        TreeNode* cur = q.front(); q.pop();
        if (i < level.size() && level[i] != -1) { cur->left  = new TreeNode(level[i]); q.push(cur->left); }
        ++i;
        if (i < level.size() && level[i] != -1) { cur->right = new TreeNode(level[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}
static TreeNode* find(TreeNode* root, int val) {
    if (!root) return nullptr;
    if (root->val == val) return root;
    TreeNode* l = find(root->left, val);
    return l ? l : find(root->right, val);
}
static void check(vector<int> level, int targetVal, int k, vector<int> want) {
    TreeNode* root = build(level);
    TreeNode* target = find(root, targetVal);
    assert(target);
    sort(want.begin(), want.end());                             // the answer is order-insensitive
    for (auto got : {Solution().distanceK(root, target, k),
                     SolutionDFS().distanceK(root, target, k)}) {
        sort(got.begin(), got.end());
        assert(got == want);
    }
}
int main() {
    check({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4}, 5, 2, {7, 4, 1});    // sample: down twice AND up through root
    check({1}, 1, 3, {});                                            // sample 2: single node, k too big
    check({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4}, 5, 0, {5});           // k = 0 is the target itself
    check({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4}, 3, 2, {6, 2, 0, 8});  // target is the root, pure downward
    check({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4}, 7, 3, {6, 3});        // target is a leaf, answer is upward
    check({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4}, 7, 1, {2});           // one hop from a leaf: only the parent
    check({3, 5, 1, 6, 2, 0, 8, -1, -1, 7, 4}, 6, 4, {0, 8});        // across the root into the far subtree
    check({0, 1, -1, 2, -1, 3}, 3, 3, {0});                          // left-skewed chain
    {                                                                // 500 nodes, the stated limit:
        TreeNode* root = new TreeNode(0);                            // a right-skewed chain, k = 499
        TreeNode* cur = root;
        for (int i = 1; i < 500; ++i) { cur->right = new TreeNode(i); cur = cur->right; }
        assert((Solution().distanceK(root, root, 499) == vector<int>{499}));
        assert((Solution().distanceK(root, cur, 499) == vector<int>{0}));  // target is the deep end
        assert((Solution().distanceK(root, cur, 1000).empty()));           // k beyond the tree
        assert((SolutionDFS().distanceK(root, cur, 499) == vector<int>{0}));
    }
    puts("all-nodes-distance-k-in-binary-tree: ok");
}
#endif
