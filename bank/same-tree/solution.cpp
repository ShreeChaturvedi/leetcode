// same-tree | LC 100 | Easy | https://leetcode.com/problems/same-tree/
// Approaches: 1) recursive DFS on the pair  <- primary  2) explicit stack of pairs
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 1: walk both trees in lockstep. Time O(n), Space O(h). PRIMARY.
// "Same" here is structural, not just multiset-of-values: shape has to line up too, which is why
// the null check compares the two pointers rather than testing them one at a time. p == q catches
// both-null (equal, keep going) and the two mismatch cases fall out of `!p || !q`. Recursing on
// (left, left) and (right, right) is what enforces shape.
class Solution {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p || !q) return p == q;                          // both null -> true, one null -> false
        return p->val == q->val && isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
    }
};

// ===== Approach 2: iterative, a stack of node pairs. Time O(n), Space O(n).
// Same traversal with the call stack made explicit. Worth having because the recursive version
// is O(h) deep and h can be 100 here but 1e5 in the sibling problems, where it would blow the stack.
class SolutionIter {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        vector<pair<TreeNode*, TreeNode*>> st{{p, q}};
        while (!st.empty()) {
            auto [a, b] = st.back();
            st.pop_back();
            if (!a || !b) {
                if (a != b) return false;
                continue;
            }
            if (a->val != b->val) return false;
            st.push_back({a->left, b->left});
            st.push_back({a->right, b->right});
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
// Build a tree from LeetCode's level-order array, where nullopt is `null`. Children slots are
// only emitted for non-null nodes, which is exactly what the queue below reproduces, so the
// literals in the tests read the same as the ones on the problem page.
static TreeNode* build(initializer_list<optional<int>> level) {
    vector<optional<int>> a(level);
    if (a.empty() || !a[0]) return nullptr;
    TreeNode* root = new TreeNode(*a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i < a.size() && a[i]) { cur->left = new TreeNode(*a[i]); q.push(cur->left); }
        ++i;
        if (i < a.size() && a[i]) { cur->right = new TreeNode(*a[i]); q.push(cur->right); }
        ++i;
    }
    return root;
}

static void check(TreeNode* p, TreeNode* q, bool want) {
    assert(Solution().isSameTree(p, q) == want);
    assert(SolutionIter().isSameTree(p, q) == want);
}

int main() {
    check(build({1, 2, 3}), build({1, 2, 3}), true);           // sample 1
    check(build({1, 2}), build({1, nullopt, 2}), false);       // sample 2: same values, other side
    check(build({1, 2, 1}), build({1, 1, 2}), false);          // sample 3: values swapped
    check(nullptr, nullptr, true);                             // both empty (0 nodes is allowed)
    check(build({1}), nullptr, false);                         // one empty
    check(build({1}), build({1}), true);                       // single node, equal
    check(build({1}), build({2}), false);                      // single node, different value
    check(build({-10000, 10000}), build({-10000, 10000}), true);   // stated value bounds
    check(build({1, 2, 3, 4}), build({1, 2, 3, nullopt, 4}), false);  // deep shape difference
    {                                                          // 100 nodes, the stated maximum,
        vector<optional<int>> a;                               // built as a full-ish tree
        for (int i = 0; i < 100; ++i) a.push_back(i);
        TreeNode *x = nullptr, *y = nullptr;                   // reuse `build` via a small shim
        auto make = [&](int flip) {
            TreeNode* root = new TreeNode(0);
            queue<TreeNode*> q;
            q.push(root);
            for (int i = 1; i < 100;) {
                TreeNode* cur = q.front();
                q.pop();
                cur->left = new TreeNode(i == 99 && flip ? -1 : i);
                q.push(cur->left);
                ++i;
                if (i < 100) { cur->right = new TreeNode(i); q.push(cur->right); ++i; }
            }
            return root;
        };
        x = make(0);
        y = make(0);
        check(x, y, true);
        check(x, make(1), false);                              // differs only at the last node
    }
    puts("same-tree: ok");
}
#endif
