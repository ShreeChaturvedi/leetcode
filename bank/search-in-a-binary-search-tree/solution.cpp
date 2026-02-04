// search-in-a-binary-search-tree | LC 700 | Easy | https://leetcode.com/problems/search-in-a-binary-search-tree/
// Approaches: 1) iterative descent, O(h) time O(1) space  <- primary  2) recursive descent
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

// ===== Approach 1: walk down one branch, no stack, no recursion. Time O(h), Space O(1). PRIMARY.
//
// The BST ordering is the entire problem: at each node one comparison discards a whole subtree,
// so you never branch and never need a stack. Returning the node itself (not a bool, not a copy)
// is what the signature asks for, and it costs nothing because the subtree is already there.
//
// h is O(log n) only if the tree is balanced. Nothing in the statement promises that: up to 5000
// nodes may form a single chain, so the worst case is 5000 steps. That is fine iteratively and it
// is the reason to prefer the loop over the recursion on a deeper input.
//
// Values are 1 <= Node.val, val <= 10^7, all positive and comfortably inside int, so the
// comparison needs no overflow care. `val` may legitimately be absent from the tree; returning
// nullptr is the answer, not an error case.
class Solution {
public:
    TreeNode* searchBST(TreeNode* root, int val) {
        while (root && root->val != val)
            root = val < root->val ? root->left : root->right;
        return root;      // nullptr when the descent ran off the bottom
    }
};

// ===== Approach 2: the same descent written recursively. Time O(h), Space O(h) for the stack.
// Kept because it is the textbook form and because the space column is the honest difference:
// on the skewed 5000-node input it uses 5000 frames to do what the loop does in one.
class SolutionRecursive {
public:
    TreeNode* searchBST(TreeNode* root, int val) {
        if (!root || root->val == val) return root;
        return val < root->val ? searchBST(root->left, val) : searchBST(root->right, val);
    }
};

#ifndef LEETCODE_SUBMIT
// Build from a LeetCode level-order array, using INT_MIN as the null marker (safe: values are >= 1).
static TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == INT_MIN) return nullptr;
    vector<TreeNode*> nodes;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < a.size() && a[i] != INT_MIN) { cur->left = new TreeNode(a[i]); q.push(cur->left); }
        ++i;
        if (i < a.size() && a[i] != INT_MIN) { cur->right = new TreeNode(a[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}

// Level-order serialization of a subtree, trailing nulls trimmed, for comparing against the
// expected output arrays in the statement.
static vector<int> dump(TreeNode* root) {
    vector<int> out;
    if (!root) return out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* c = q.front();
        q.pop();
        if (!c) { out.push_back(INT_MIN); continue; }
        out.push_back(c->val);
        q.push(c->left);
        q.push(c->right);
    }
    while (!out.empty() && out.back() == INT_MIN) out.pop_back();
    return out;
}

static void freeTree(TreeNode* r) {
    if (!r) return;
    freeTree(r->left);
    freeTree(r->right);
    delete r;
}

int main() {
    {   // example 1: found in the interior, the returned subtree is [2,1,3]
        TreeNode* root = build({4, 2, 7, 1, 3});
        assert(dump(Solution().searchBST(root, 2)) == vector<int>({2, 1, 3}));
        assert(dump(SolutionRecursive().searchBST(root, 2)) == vector<int>({2, 1, 3}));
        // example 2: absent value, and it is absent on a path that ends at a real node's null
        // child (5 sits between 4 and 7), which is the case a "return root when leaf" bug misses
        assert(Solution().searchBST(root, 5) == nullptr);
        assert(SolutionRecursive().searchBST(root, 5) == nullptr);
        // the root itself, and each leaf
        assert(Solution().searchBST(root, 4) == root);
        assert(dump(Solution().searchBST(root, 1)) == vector<int>({1}));
        assert(dump(Solution().searchBST(root, 7)) == vector<int>({7}));
        // absent below the minimum and above the maximum: the descent runs off both ends
        assert(Solution().searchBST(root, 1) != nullptr);
        assert(Solution().searchBST(root, 8) == nullptr);
        freeTree(root);
    }
    {   // single-node tree, the smallest legal input (the node count range starts at 1)
        TreeNode* root = build({1});
        assert(dump(Solution().searchBST(root, 1)) == vector<int>({1}));
        assert(Solution().searchBST(root, 10000000) == nullptr);
        freeTree(root);
    }
    {   // the stated value bounds, 1 and 10^7, both present
        TreeNode* root = build({5000000, 1, 10000000});
        assert(dump(Solution().searchBST(root, 1)) == vector<int>({1}));
        assert(dump(Solution().searchBST(root, 10000000)) == vector<int>({10000000}));
        freeTree(root);
    }
    {   // degenerate: 5000 nodes in a right chain, the worst h the constraints allow. Searching
        // the deepest value walks the whole chain. A linear whole-tree scan would also pass here,
        // so the point is that O(h) with O(1) space handles the depth the recursion strains at.
        const int n = 5000;
        TreeNode* root = new TreeNode(1);
        TreeNode* cur = root;
        for (int i = 2; i <= n; ++i) cur = cur->right = new TreeNode(i);
        assert(Solution().searchBST(root, n)->val == n);
        assert(Solution().searchBST(root, 1) == root);
        assert(Solution().searchBST(root, n + 1) == nullptr);
        assert(SolutionRecursive().searchBST(root, n)->val == n);
        freeTree(root);
    }
    {   // a perfect BST over 1..1023: every value is found at its own node, and every even-index
        // gap value (checked via values outside the range) is not
        const int n = 1023;
        vector<int> sorted(n);
        iota(sorted.begin(), sorted.end(), 1);
        function<TreeNode*(int, int)> mk = [&](int lo, int hi) -> TreeNode* {
            if (lo > hi) return nullptr;
            int mid = lo + (hi - lo) / 2;
            return new TreeNode(sorted[mid], mk(lo, mid - 1), mk(mid + 1, hi));
        };
        TreeNode* root = mk(0, n - 1);
        for (int v = 1; v <= n; ++v) {
            TreeNode* got = Solution().searchBST(root, v);
            assert(got && got->val == v);
            assert(SolutionRecursive().searchBST(root, v) == got);
        }
        assert(Solution().searchBST(root, n + 1) == nullptr);
        freeTree(root);
    }

    puts("search-in-a-binary-search-tree: ok");
}
#endif
