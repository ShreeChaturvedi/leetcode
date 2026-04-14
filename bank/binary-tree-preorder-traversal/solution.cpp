// binary-tree-preorder-traversal | LC 144 | Easy | https://leetcode.com/problems/binary-tree-preorder-traversal/
// Approaches: 1) explicit stack, O(n) time O(h) space  <- primary
//             2) recursion, O(n) / O(h) stack
//             3) Morris threading, O(n) time and O(1) auxiliary space (the real follow-up)
// Preorder is node, left, right. Recursion and the stack version are the same walk; the only thing
// here worth owning is Morris, which is the one traversal shape that needs no stack at all.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: explicit stack. Time O(n), Space O(h). PRIMARY.
// Pop, emit, then push right BEFORE left so left comes off the stack first. That right-then-left
// order is the whole trick; reversing it silently produces a mirrored traversal.
class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> out;
        if (!root) return out;
        vector<TreeNode*> st{root};
        while (!st.empty()) {
            TreeNode* n = st.back();
            st.pop_back();
            out.push_back(n->val);
            if (n->right) st.push_back(n->right);
            if (n->left) st.push_back(n->left);
        }
        return out;
    }
};

// ===== Approach 2: recursion. Time O(n), Space O(h) on the call stack.
class SolutionRec {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> out;
        go(root, out);
        return out;
    }

private:
    void go(TreeNode* n, vector<int>& out) {
        if (!n) return;
        out.push_back(n->val);
        go(n->left, out);
        go(n->right, out);
    }
};

// ===== Approach 3: Morris threading. Time O(n), Space O(1) auxiliary. The follow-up answer.
// Identical machinery to Morris inorder, with one line moved. Before descending into a left
// subtree, find that subtree's rightmost node (the inorder predecessor of cur) and point its null
// right pointer back at cur, so finishing the left subtree returns here for free. The difference
// from inorder: emit cur when the thread is CREATED (first visit, node before subtree = preorder)
// rather than when it is found already present (second visit = inorder). The second visit only
// unwires the thread, which is what leaves the tree exactly as it was found.
// Still O(n): each edge is walked at most twice, once looking for a predecessor and once as a
// thread, so the inner rightmost search does not make it quadratic.
class SolutionMorris {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> out;
        TreeNode* cur = root;
        while (cur) {
            if (!cur->left) {                       // no left subtree, emit and go right
                out.push_back(cur->val);
                cur = cur->right;
                continue;
            }
            TreeNode* pred = cur->left;
            while (pred->right && pred->right != cur) pred = pred->right;
            if (!pred->right) {                     // first visit: emit, thread, descend left
                out.push_back(cur->val);
                pred->right = cur;
                cur = cur->left;
            } else {                                // second visit: unthread, do NOT re-emit
                pred->right = nullptr;
                cur = cur->right;
            }
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
// Build from a LeetCode level-order array; -1000 stands in for null (outside the -100..100 range).
static TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == -1000) return nullptr;
    vector<TreeNode*> nodes;
    for (int v : a) nodes.push_back(v == -1000 ? nullptr : new TreeNode(v));
    size_t child = 1;
    for (size_t i = 0; i < nodes.size() && child < nodes.size(); ++i) {
        if (!nodes[i]) continue;
        if (child < nodes.size()) nodes[i]->left = nodes[child++];
        if (child < nodes.size()) nodes[i]->right = nodes[child++];
    }
    return nodes[0];
}
static void check(const vector<int>& level, vector<int> want) {
    assert(Solution().preorderTraversal(build(level)) == want);
    assert(SolutionRec().preorderTraversal(build(level)) == want);
    TreeNode* t = build(level);
    assert(SolutionMorris().preorderTraversal(t) == want);
    assert(SolutionMorris().preorderTraversal(t) == want);   // Morris must leave the tree restored
    assert(Solution().preorderTraversal(t) == want);         // and restored for other walkers too
}
int main() {
    check({1, -1000, 2, 3}, {1, 2, 3});                      // sample 1
    check({1, 2, 3, 4, 5, -1000, 8, -1000, -1000, 6, 7, 9},
          {1, 2, 4, 5, 6, 7, 3, 8, 9});                      // sample 2
    check({}, {});                                           // sample 3, empty tree
    check({1}, {1});                                         // sample 4, single node
    check({1, 2}, {1, 2});                                   // left child only
    check({-100, -1000, 100}, {-100, 100});                  // value bounds, right child only
    check({1, 2, -1000, 3, -1000, 4}, {1, 2, 3, 4});         // left spine: preorder == the spine
    {   // right spine of 100 nodes, the stated max size, worst case for a recursive stack
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        vector<int> want{0};
        for (int i = 1; i < 100; ++i) {
            cur->right = new TreeNode(i % 101 - 50);
            cur = cur->right;
            want.push_back(i % 101 - 50);
        }
        assert(Solution().preorderTraversal(root) == want);
        assert(SolutionMorris().preorderTraversal(root) == want);
    }
    {   // a left spine of 100, the case where Morris threads the deepest and must unwind all of it
        TreeNode* root = new TreeNode(0);
        TreeNode* cur = root;
        vector<int> want{0};
        for (int i = 1; i < 100; ++i) {
            cur->left = new TreeNode(i);
            cur = cur->left;
            want.push_back(i);
        }
        assert(SolutionMorris().preorderTraversal(root) == want);
        assert(SolutionMorris().preorderTraversal(root) == want);
        assert(SolutionRec().preorderTraversal(root) == want);
    }
    {   // random trees: all three walks must agree, and Morris must not corrupt the tree
        mt19937 rng(144);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 + (int)(rng() % 100);
            vector<int> level;
            for (int i = 0; i < n; ++i)
                level.push_back(rng() % 4 == 0 && i ? -1000 : (int)(rng() % 201) - 100);
            TreeNode* t = build(level);
            vector<int> want = SolutionRec().preorderTraversal(t);
            assert(Solution().preorderTraversal(t) == want);
            assert(SolutionMorris().preorderTraversal(t) == want);
            assert(SolutionRec().preorderTraversal(t) == want);   // tree survived the threading
        }
    }
    puts("binary-tree-preorder-traversal: ok");
}
#endif
