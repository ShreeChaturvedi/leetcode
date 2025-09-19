// construct-binary-tree-from-preorder-and-inorder-traversal | LC 105 | Medium | https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/
// Approaches: 1) hash map of inorder positions + a moving preorder cursor O(n)  <- primary
//             2) naive recursion that searches inorder and copies subarrays O(n^2)
// C++ only: the index bookkeeping is the lesson and it is identical everywhere.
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

// ===== Approach 1: inorder index map + one global preorder cursor. Time O(n), Space O(n). PRIMARY.
// preorder[0] is the root; its position in inorder splits inorder into the left and right subtrees.
// Two things make this O(n) instead of O(n^2):
//   - a value -> inorder index map, so the split point is a lookup instead of a scan (values are
//     guaranteed distinct, which is exactly what makes the map well defined),
//   - a single cursor into preorder that never rewinds. Because preorder emits root, then the ENTIRE
//     left subtree, then the entire right subtree, building left-first consumes exactly the right
//     number of preorder entries before the right subtree starts. No slicing, no index arithmetic
//     for the preorder side at all.
class Solution {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        unordered_map<int, int> pos;
        pos.reserve(inorder.size() * 2);
        for (int i = 0; i < (int)inorder.size(); ++i) pos[inorder[i]] = i;
        int cursor = 0;
        return go(preorder, pos, cursor, 0, (int)inorder.size() - 1);
    }
private:
    TreeNode* go(const vector<int>& pre, const unordered_map<int, int>& pos, int& cursor, int lo, int hi) {
        if (lo > hi) return nullptr;
        int val = pre[cursor++];
        TreeNode* node = new TreeNode(val);
        int mid = pos.at(val);
        node->left  = go(pre, pos, cursor, lo, mid - 1);      // must run BEFORE the right side
        node->right = go(pre, pos, cursor, mid + 1, hi);
        return node;
    }
};

// ===== Approach 2: the obvious recursion. Time O(n^2), Space O(n^2) from the copies.
// Same idea, but it scans inorder for the root and materializes four subvectors per call. On a
// skewed tree with n = 3000 that is ~9e6 element copies. Kept because it is what you write first.
class SolutionSlice {
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        if (preorder.empty()) return nullptr;
        int val = preorder[0];
        int mid = (int)(find(inorder.begin(), inorder.end(), val) - inorder.begin());
        vector<int> preL(preorder.begin() + 1, preorder.begin() + 1 + mid);
        vector<int> inL(inorder.begin(), inorder.begin() + mid);
        vector<int> preR(preorder.begin() + 1 + mid, preorder.end());
        vector<int> inR(inorder.begin() + mid + 1, inorder.end());
        return new TreeNode(val, buildTree(preL, inL), buildTree(preR, inR));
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

static bool same(TreeNode* a, TreeNode* b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}
static void preorderOf(TreeNode* n, vector<int>& out) {
    if (!n) return;
    out.push_back(n->val);
    preorderOf(n->left, out);
    preorderOf(n->right, out);
}
static void inorderOf(TreeNode* n, vector<int>& out) {
    if (!n) return;
    inorderOf(n->left, out);
    out.push_back(n->val);
    inorderOf(n->right, out);
}

static void check(vector<int> pre, vector<int> in, initializer_list<optional<int>> want) {
    vector<int> p1 = pre, i1 = in, p2 = pre, i2 = in;
    assert(same(Solution().buildTree(p1, i1), build(want)));
    assert(same(SolutionSlice().buildTree(p2, i2), build(want)));
}

int main() {
    check({3, 9, 20, 15, 7}, {9, 3, 15, 20, 7}, {3, 9, 20, null, null, 15, 7});   // sample 1
    check({-1}, {-1}, {-1});                                                      // sample 2, single node
    check({1, 2, 3}, {3, 2, 1}, {1, 2, null, 3});                                 // fully left-skewed
    check({1, 2, 3}, {1, 2, 3}, {1, null, 2, null, 3});                           // fully right-skewed
    check({1, 2, 3}, {2, 1, 3}, {1, 2, 3});                                       // balanced
    check({3, 1, 2, 4}, {1, 2, 3, 4}, {3, 1, 4, null, 2});                        // right child of a left child
    {   // randomized round trip: random tree -> its traversals -> rebuild -> compare structures
        mt19937 rng(105);
        for (int trial = 0; trial < 200; ++trial) {
            int n = 1 + (int)(rng() % 40);
            vector<int> vals(n);
            iota(vals.begin(), vals.end(), -20);                // distinct, spanning negatives
            shuffle(vals.begin(), vals.end(), rng);
            vector<TreeNode*> nodes{new TreeNode(vals[0])};
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode(vals[i]);
                while (true) {
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            vector<int> pre, in;
            preorderOf(nodes[0], pre);
            inorderOf(nodes[0], in);
            vector<int> p1 = pre, i1 = in, p2 = pre, i2 = in;
            assert(same(Solution().buildTree(p1, i1), nodes[0]));
            assert(same(SolutionSlice().buildTree(p2, i2), nodes[0]));
        }
    }
    {   // 3000 nodes, the stated limit, as a left-skewed chain: the O(n) version, not the slicing one
        int n = 3000;
        vector<int> pre(n), in(n);
        for (int i = 0; i < n; ++i) { pre[i] = i; in[i] = n - 1 - i; }   // root first, leaf first
        TreeNode* root = Solution().buildTree(pre, in);
        int depth = 0;
        for (TreeNode* cur = root; cur; cur = cur->left) { assert(cur->val == depth); assert(!cur->right); ++depth; }
        assert(depth == n);
    }
    puts("construct-binary-tree-from-preorder-and-inorder-traversal: ok");
}
#endif
