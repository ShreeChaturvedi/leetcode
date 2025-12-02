// convert-sorted-array-to-binary-search-tree | LC 108 | Easy | https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/
// Approaches: 1) recursive midpoint split O(n)  <- primary   2) iterative with an explicit stack O(n)
// C++ only: the divide-and-conquer is the whole idea and it does not change shape between languages.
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

// ===== Approach 1: take the middle as the root, recurse on the halves. Time O(n), Space O(log n). PRIMARY.
// The array is sorted, so the middle element splits it into "everything smaller" and "everything larger":
// that is exactly the BST invariant, and halving keeps the two subtree sizes within one of each other,
// which is what makes the result height-balanced. Either midpoint works when the range has even length;
// LeetCode accepts any balanced answer, so lo + (hi - lo) / 2 is fine. Written with lo + (hi - lo) / 2
// rather than (lo + hi) / 2 out of habit, though n <= 10^4 here means the sum could not overflow anyway.
class Solution {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return build(nums, 0, (int)nums.size() - 1);
    }

private:
    TreeNode* build(const vector<int>& a, int lo, int hi) {
        if (lo > hi) return nullptr;
        int mid = lo + (hi - lo) / 2;
        TreeNode* node = new TreeNode(a[mid]);
        node->left  = build(a, lo, mid - 1);
        node->right = build(a, mid + 1, hi);
        return node;
    }
};

// ===== Approach 2: the same split driven by an explicit stack. Time O(n), Space O(log n).
// Each frame is (node, lo, hi) meaning "fill this node's children from a[lo..hi]". Useful when the
// recursion depth is a real concern; here it is only log n, so this is for the technique.
class SolutionIterative {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 0) return nullptr;
        struct Frame { TreeNode* node; int lo, hi; };
        int mid = (n - 1) / 2;
        TreeNode* root = new TreeNode(nums[mid]);
        vector<Frame> st{{root, 0, n - 1}};
        while (!st.empty()) {
            auto [node, lo, hi] = st.back(); st.pop_back();
            int m = lo + (hi - lo) / 2;
            if (lo <= m - 1) {
                int lm = lo + (m - 1 - lo) / 2;
                node->left = new TreeNode(nums[lm]);
                st.push_back({node->left, lo, m - 1});
            }
            if (m + 1 <= hi) {
                int rm = (m + 1) + (hi - m - 1) / 2;
                node->right = new TreeNode(nums[rm]);
                st.push_back({node->right, m + 1, hi});
            }
        }
        return root;
    }
};

#ifndef LEETCODE_SUBMIT
// The judge accepts ANY height-balanced BST over the values, so the tests assert the properties,
// not one particular shape: inorder == the input, and |height(left) - height(right)| <= 1 everywhere.
static void inorder(TreeNode* t, vector<int>& out) {
    if (!t) return;
    inorder(t->left, out);
    out.push_back(t->val);
    inorder(t->right, out);
}

// Returns the height, or -1 if any node below is unbalanced.
static int heightIfBalanced(TreeNode* t) {
    if (!t) return 0;
    int l = heightIfBalanced(t->left);
    if (l < 0) return -1;
    int r = heightIfBalanced(t->right);
    if (r < 0) return -1;
    if (abs(l - r) > 1) return -1;
    return 1 + max(l, r);
}

// Full BST check: every value in the left subtree < node < every value in the right subtree.
static bool isBST(TreeNode* t, long long lo, long long hi) {
    if (!t) return true;
    if (t->val <= lo || t->val >= hi) return false;
    return isBST(t->left, lo, t->val) && isBST(t->right, t->val, hi);
}

static void check(vector<int> nums) {
    for (TreeNode* root : {Solution().sortedArrayToBST(nums), SolutionIterative().sortedArrayToBST(nums)}) {
        vector<int> got;
        inorder(root, got);
        assert(got == nums);                                        // same multiset, in sorted order
        assert(isBST(root, LLONG_MIN, LLONG_MAX));                  // ordering invariant holds
        int h = heightIfBalanced(root);
        assert(h >= 0);                                             // height-balanced everywhere
        int n = (int)nums.size();
        int minH = 0;                                               // a balanced tree on n nodes has
        while ((1 << minH) - 1 < n) ++minH;                         // height ceil(log2(n+1))
        assert(h == minH);
    }
}

int main() {
    check({-10, -3, 0, 5, 9});                      // sample 1
    check({1, 3});                                  // sample 2, even length
    check({0});                                     // single node
    check({-1, 0});                                 // negatives
    check({1, 2, 3, 4, 5, 6, 7});                   // 2^k - 1: a perfect tree, height exactly 3
    check({1, 2, 3, 4, 5, 6, 7, 8});                // one past perfect, forces the +1 level
    check({-10000, 0, 10000});                      // stated value bounds
    {                                               // explicit shape check on the perfect case
        vector<int> a{1, 2, 3, 4, 5, 6, 7};
        TreeNode* r = Solution().sortedArrayToBST(a);
        assert(r->val == 4 && r->left->val == 2 && r->right->val == 6);
        assert(r->left->left->val == 1 && r->right->right->val == 7);
    }
    for (int n = 1; n <= 64; ++n) {                 // every size up to 64
        vector<int> a(n);
        iota(a.begin(), a.end(), -n / 2);
        check(a);
    }
    {                                               // 10^4, the stated limit
        vector<int> big(10000);
        iota(big.begin(), big.end(), -5000);
        TreeNode* r = Solution().sortedArrayToBST(big);
        vector<int> got;
        inorder(r, got);
        assert(got == big);
        assert(heightIfBalanced(r) == 14);          // ceil(log2(10001)) == 14
    }
    puts("convert-sorted-array-to-binary-search-tree: ok");
}
#endif
