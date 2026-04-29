// insert-into-a-binary-search-tree | LC 701 | Medium |
// https://leetcode.com/problems/insert-into-a-binary-search-tree/
// Approaches: 1) iterative walk down to the empty slot, O(h) time O(1) space  <- primary
//             2) the recursive one-liner, O(h) time O(h) stack
//
// Leaf insertion: walk down as a lookup would, and hang the new node where the search falls off the
// tree. No rebalancing, no rotations. That is the shape the examples show, and any valid BST is
// accepted anyway.
//
// Three things the statement hands you that shrink the code:
//   - "the number of nodes is in the range [0, 10^4]", so root can be null and the answer is then a
//     one-node tree. That is the only case the iterative version has to special-case.
//   - "guaranteed that val does not exist in the original BST", so there is no equal-key branch to
//     decide and the walk never stops early.
//   - values fit in int (|val| <= 10^8), no overflow anywhere.
// Height can be 10^4 on a degenerate (already sorted) insertion order, which is why the iterative
// version is primary: 10^4 recursion frames is survivable in C++ but pointless.
#include <bits/stdc++.h>
using namespace std;

// Definition for a binary tree node (LeetCode supplies this in the editor).
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

// ===== Approach 1: iterative descent. Time O(h), Space O(1). PRIMARY.
class Solution {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        TreeNode* node = new TreeNode(val);
        if (!root) return node;
        TreeNode* cur = root;
        while (true) {
            if (val < cur->val) {
                if (!cur->left) { cur->left = node; break; }
                cur = cur->left;
            } else {                       // val > cur->val; equality is ruled out by the statement
                if (!cur->right) { cur->right = node; break; }
                cur = cur->right;
            }
        }
        return root;
    }
};

// ===== Approach 2: recursion. Time O(h), Space O(h).
// Returning the subtree root and reassigning it on the way back up is what makes the null case
// collapse into the general case: the empty child is just a null subtree that becomes a leaf.
class SolutionRec {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        if (!root) return new TreeNode(val);
        if (val < root->val) root->left  = insertIntoBST(root->left, val);
        else                 root->right = insertIntoBST(root->right, val);
        return root;
    }
};

#ifndef LEETCODE_SUBMIT
// LeetCode-style level order build/serialize, "null" for absent children, trailing nulls trimmed.
static TreeNode* build(const vector<optional<int>>& a) {
    if (a.empty() || !a[0]) return nullptr;
    TreeNode* root = new TreeNode(*a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size()) { if (a[i]) { cur->left  = new TreeNode(*a[i]); q.push(cur->left);  } ++i; }
        if (i < a.size()) { if (a[i]) { cur->right = new TreeNode(*a[i]); q.push(cur->right); } ++i; }
    }
    return root;
}
static string serialize(TreeNode* root) {
    vector<string> out;
    if (root) {
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* cur = q.front(); q.pop();
            if (!cur) { out.push_back("null"); continue; }
            out.push_back(to_string(cur->val));
            q.push(cur->left);
            q.push(cur->right);
        }
        while (!out.empty() && out.back() == "null") out.pop_back();
    }
    string s;
    for (size_t i = 0; i < out.size(); ++i) s += (i ? "," : "") + out[i];
    return s;
}
static void inorder(TreeNode* t, vector<int>& out) {
    if (!t) return;
    inorder(t->left, out);
    out.push_back(t->val);
    inorder(t->right, out);
}
// The judge accepts any valid BST, so the real contract is: still a BST, still holds everything it
// held, and now holds val once.
static void checkValid(TreeNode* before, TreeNode* after, int val) {
    vector<int> b, a;
    inorder(before, b);
    inorder(after, a);
    assert(is_sorted(a.begin(), a.end()) && adjacent_find(a.begin(), a.end()) == a.end());
    b.push_back(val);
    sort(b.begin(), b.end());
    assert(a == b);
}
// Both accepted approaches happen to produce the exact trees the examples print, so pin that too.
static void check(vector<optional<int>> in, int val, const string& want) {
    {
        TreeNode* before = build(in);
        TreeNode* got = Solution().insertIntoBST(build(in), val);
        assert(serialize(got) == want);
        checkValid(before, got, val);
    }
    {
        TreeNode* got = SolutionRec().insertIntoBST(build(in), val);
        assert(serialize(got) == want);
    }
}
int main() {
    check({4, 2, 7, 1, 3}, 5, "4,2,7,1,3,5");                              // sample 1
    check({40, 20, 60, 10, 30, 50, 70}, 25, "40,20,60,10,30,50,70,null,null,25");  // sample 2
    check({4, 2, 7, 1, 3, nullopt, nullopt}, 5, "4,2,7,1,3,5");            // sample 3, explicit nulls

    check({}, 5, "5");                     // empty tree, the [0, 10^4] lower bound
    check({1}, 2, "1,null,2");             // single node, insert to the right
    check({1}, 0, "1,0");                  // single node, insert to the left
    check({5, 3, 8}, 100000000, "5,3,8,null,null,null,100000000");    // value at the upper bound
    check({5, 3, 8}, -100000000, "5,3,8,-100000000");                 // value at the lower bound

    {   // 10^4 nodes inserted in increasing order: a right spine of height 10^4, the worst case for
        // both the descent and the recursion.
        int n = 10000;
        TreeNode* rootA = nullptr;
        TreeNode* rootB = nullptr;
        for (int i = 1; i <= n; ++i) {
            rootA = Solution().insertIntoBST(rootA, i);
            rootB = SolutionRec().insertIntoBST(rootB, i);
        }
        vector<int> a, b, want(n);
        inorder(rootA, a);
        inorder(rootB, b);
        iota(want.begin(), want.end(), 1);
        assert(a == want && b == want);
        TreeNode* cur = rootA;
        for (int i = 1; i < n; ++i) { assert(cur->val == i && !cur->left); cur = cur->right; }
        assert(cur->val == n && !cur->right);
    }
    {   // random insertion order, checked as a BST invariant rather than a fixed shape.
        // The insert mutates in place, so the "before" tree cannot be reused; compare against a
        // sorted list grown alongside it instead.
        mt19937 rng(701);
        vector<int> vals(2000);
        iota(vals.begin(), vals.end(), -1000);
        shuffle(vals.begin(), vals.end(), rng);
        TreeNode* root = nullptr;
        vector<int> seen;
        for (int v : vals) {
            root = Solution().insertIntoBST(root, v);
            seen.push_back(v);
            sort(seen.begin(), seen.end());
            vector<int> got;
            inorder(root, got);
            assert(got == seen);   // in-order of a BST is sorted, and holds exactly what was inserted
        }
    }
    puts("insert-into-a-binary-search-tree: ok");
}
#endif
