// kth-smallest-element-in-a-bst | LC 230 | Medium | https://leetcode.com/problems/kth-smallest-element-in-a-bst/
// Approaches: 1) iterative inorder with an explicit stack, stop at k O(h+k)  <- primary
//             2) recursive inorder with a counter O(h+k)
//             3) subtree-size augmentation, the stated follow-up: O(h) per query
// C++ only: the stack walk is identical in every language.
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

// ===== Approach 1: iterative inorder, stop as soon as k values have popped.
// Time O(h + k), Space O(h). PRIMARY.
// Inorder on a BST is sorted, so the k-th pop IS the answer. Iterative beats recursive here because
// the early exit is a plain `return` instead of unwinding through a flag.
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        TreeNode* cur = root;
        while (cur || !st.empty()) {
            while (cur) { st.push(cur); cur = cur->left; }   // dive to the smallest unvisited node
            cur = st.top(); st.pop();
            if (--k == 0) return cur->val;
            cur = cur->right;
        }
        return -1;                                           // unreachable: 1 <= k <= n
    }
};

// ===== Approach 2: recursive inorder with a counter. Time O(h + k), Space O(h).
// Same traversal; the counter is a member so the early exit can short-circuit both recursive calls.
class SolutionRec {
public:
    int kthSmallest(TreeNode* root, int k) {
        k_ = k;
        ans_ = -1;
        inorder(root);
        return ans_;
    }
private:
    int k_ = 0, ans_ = -1;
    void inorder(TreeNode* node) {
        if (!node || k_ == 0) return;
        inorder(node->left);
        if (k_ == 0) return;                                 // answer already found on the left
        if (--k_ == 0) { ans_ = node->val; return; }
        inorder(node->right);
    }
};

// ===== Approach 3: the follow-up. If the BST is modified often and you query k-th a lot, store the
// subtree node count in each node; then a query descends once, O(h), and an insert/delete updates
// counts along its own path. Time O(n) to build the counts, O(h) per query, Space O(n).
class SolutionAugmented {
public:
    int kthSmallest(TreeNode* root, int k) {
        count_.clear();
        size(root);
        while (root) {
            int left = root->left ? count_[root->left] : 0;
            if (k == left + 1) return root->val;
            if (k <= left) { root = root->left; }
            else { k -= left + 1; root = root->right; }      // skip the left subtree and the root
        }
        return -1;
    }
private:
    unordered_map<TreeNode*, int> count_;                    // a real implementation puts this in the node
    int size(TreeNode* node) {
        if (!node) return 0;
        return count_[node] = 1 + size(node->left) + size(node->right);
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

static void check(initializer_list<optional<int>> in, int k, int want) {
    TreeNode* root = build(in);
    assert(Solution().kthSmallest(root, k) == want);
    assert(SolutionRec().kthSmallest(root, k) == want);
    assert(SolutionAugmented().kthSmallest(root, k) == want);
}

// balanced BST over sorted[lo..hi]
static TreeNode* fromSorted(const vector<int>& v, int lo, int hi) {
    if (lo > hi) return nullptr;
    int mid = lo + (hi - lo) / 2;
    TreeNode* node = new TreeNode(v[mid]);
    node->left = fromSorted(v, lo, mid - 1);
    node->right = fromSorted(v, mid + 1, hi);
    return node;
}

int main() {
    check({3, 1, 4, null, 2}, 1, 1);                 // sample 1
    check({5, 3, 6, 2, 4, null, null, 1}, 3, 3);     // sample 2
    check({3, 1, 4, null, 2}, 4, 4);                 // k == n, the largest value
    check({3, 1, 4, null, 2}, 2, 2);                 // the node that is a right child of a left child
    check({1}, 1, 1);                                // single node
    check({0, null, 1}, 1, 0);                       // val 0 is legal (0 <= Node.val <= 1e4)
    check({5, 4, null, 3, null, 2, null, 1}, 2, 2);  // left-skewed: inorder is the whole chain
    {                                                // 10000 nodes, the stated limit
        vector<int> v(10000);
        iota(v.begin(), v.end(), 0);
        TreeNode* root = fromSorted(v, 0, 9999);
        assert(Solution().kthSmallest(root, 1) == 0);
        assert(Solution().kthSmallest(root, 5000) == 4999);
        assert(Solution().kthSmallest(root, 10000) == 9999);
        assert(SolutionRec().kthSmallest(root, 5000) == 4999);
        assert(SolutionAugmented().kthSmallest(root, 5000) == 4999);
    }
    puts("kth-smallest-element-in-a-bst: ok");
}
#endif
