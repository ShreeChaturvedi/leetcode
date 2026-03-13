// construct-binary-search-tree-from-preorder-traversal | LC 1008 | Medium |
// https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/
// Approaches: 1) recursive split at the first larger value, O(n^2)
//             2) one pass with an upper bound, O(n)  <- primary
//             3) monotonic stack, O(n)
//
// The tree is forced. preorder[0] is the root; every following value smaller than it belongs to the
// left subtree, and because a preorder lists the whole left subtree before the whole right one, the
// smaller values form a prefix. So the split point is the first index with a value > root, and each
// side recurses. That is approach 1, O(n^2) when the tree is a spine.
//
// The O(n) version replaces the scan with a bound carried down the recursion. Consume values left to
// right; a value belongs to the current subtree only while it stays below the bound inherited from
// the nearest ancestor whose left child we are inside. The bound is the real content of this problem:
// checking only against the current node is not enough. In [8,5,1,7,10,12] the recursion sitting at
// node 7 (right child of 5) sees 10, and 10 > 7, so a "compare to the current node" version hangs 10
// under 7 and produces a non-BST. The correct bound at that point is 8, inherited from the root,
// which stops the right subtree of 7 before 10 and lets 10 return to the root's right side.
//
// Values are unique (stated), so no >= / > tie-break question arises. n <= 100 and values <= 1000, so
// all three approaches pass the judge; the O(n) ones are the point of the exercise, not the speed.
#include <bits/stdc++.h>
using namespace std;

// LeetCode already declares TreeNode; repeated here so the file compiles standalone.
// Paste from `class Solution` down.
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* l, TreeNode* r) : val(x), left(l), right(r) {}
};

// ===== Approach 2: one pass, upper bound carried down. Time O(n), Space O(h) recursion. PRIMARY.
class Solution {
    // Builds the largest subtree whose values are all < bound, starting at preorder[i], and leaves i
    // on the first value that does not fit.
    TreeNode* build(const vector<int>& preorder, size_t& i, int bound) {
        if (i == preorder.size() || preorder[i] > bound) return nullptr;
        TreeNode* node = new TreeNode(preorder[i++]);
        node->left = build(preorder, i, node->val);  // left subtree: below this node
        node->right = build(preorder, i, bound);     // right subtree: below the inherited bound
        return node;
    }

public:
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        size_t i = 0;
        return build(preorder, i, INT_MAX);
    }
};

// ===== Approach 3: monotonic stack. Time O(n), Space O(h). Same bounds, made explicit.
// The stack holds the path from the root to the last inserted node, values decreasing. A new value
// smaller than the top is that node's left child. A larger one pops until the top is bigger than it;
// the last popped node is its parent, and it becomes that node's right child. Popping is exactly the
// "the bound came from an ancestor" step of approach 2.
class SolutionStack {
public:
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        TreeNode* root = new TreeNode(preorder[0]);
        vector<TreeNode*> st{root};
        for (size_t i = 1; i < preorder.size(); ++i) {
            TreeNode* node = new TreeNode(preorder[i]);
            if (preorder[i] < st.back()->val) {
                st.back()->left = node;
            } else {
                TreeNode* parent = nullptr;
                while (!st.empty() && st.back()->val < preorder[i]) {
                    parent = st.back();
                    st.pop_back();
                }
                parent->right = node;
            }
            st.push_back(node);
        }
        return root;
    }
};

// ===== Approach 1: split at the first larger value. Time O(n^2) on a spine, Space O(h).
// Kept because it is where the bound trick comes from: the scan is looking for the same thing the
// bound already knows.
class SolutionSplit {
    TreeNode* build(const vector<int>& p, int lo, int hi) {  // inclusive range
        if (lo > hi) return nullptr;
        TreeNode* node = new TreeNode(p[lo]);
        int split = lo + 1;
        while (split <= hi && p[split] < p[lo]) ++split;
        node->left = build(p, lo + 1, split - 1);
        node->right = build(p, split, hi);
        return node;
    }

public:
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        return build(preorder, 0, (int)preorder.size() - 1);
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
// LeetCode's level-order form: nulls kept between real nodes, trailing nulls dropped.
vector<string> serialize(TreeNode* root) {
    vector<string> out;
    if (!root) return out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* n = q.front();
        q.pop();
        if (!n) {
            out.push_back("null");
            continue;
        }
        out.push_back(to_string(n->val));
        q.push(n->left);
        q.push(n->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    return out;
}

void preorderOf(TreeNode* n, vector<int>& out) {
    if (!n) return;
    out.push_back(n->val);
    preorderOf(n->left, out);
    preorderOf(n->right, out);
}

// Full BST check with inherited bounds, which is the invariant approach 2 has to get right.
bool isBST(TreeNode* n, long lo, long hi) {
    if (!n) return true;
    if (n->val <= lo || n->val >= hi) return false;
    return isBST(n->left, lo, n->val) && isBST(n->right, n->val, hi);
}

// Every approach must return the same tree, it must be a BST, and its preorder must be the input.
void checkAll(vector<int> preorder, const vector<string>& want) {
    auto a = preorder, b = preorder, c = preorder;
    TreeNode* roots[3] = {Solution().bstFromPreorder(a), SolutionStack().bstFromPreorder(b),
                          SolutionSplit().bstFromPreorder(c)};
    for (TreeNode* r : roots) {
        assert(serialize(r) == want);
        assert(isBST(r, LONG_MIN, LONG_MAX));
        vector<int> pre;
        preorderOf(r, pre);
        assert(pre == preorder);
    }
}
}  // namespace

int main() {
    // sample 1. Node 7 is a right child of 5 and 10 follows it: a version that only compares the
    // next value with the current node hangs 10 under 7 and fails isBST here.
    checkAll({8, 5, 1, 7, 10, 12}, {"8", "5", "10", "1", "7", "null", "12"});

    // sample 2: two nodes, the second is a right child
    checkAll({1, 3}, {"1", "null", "3"});

    // single node
    checkAll({42}, {"42"});

    // strictly increasing: a right spine, the O(n^2) case for approach 1
    checkAll({1, 2, 3, 4, 5}, {"1", "null", "2", "null", "3", "null", "4", "null", "5"});

    // strictly decreasing: a left spine
    checkAll({5, 4, 3, 2, 1}, {"5", "4", "null", "3", "null", "2", "null", "1"});

    // Deep nesting where the bound must come from two levels up: after 2 (left child of 3, itself a
    // left child of 10), the value 4 belongs to 3's right, and 8 belongs to 10's left-subtree root
    // 3 as its right... the exact shape is asserted below.
    checkAll({10, 3, 2, 4, 15, 12, 20}, {"10", "3", "15", "2", "4", "12", "20"});

    // The bound must survive several right descents: 6 must not land under 3 or 4, it belongs to
    // the right of 5, and 20 must escape all of them back up to the root.
    checkAll({10, 5, 3, 4, 6, 20}, {"10", "5", "20", "3", "6", "null", "null", "null", "4"});

    // n at the stated limit of 100. A balanced BST over 1..100, emitted in preorder. Not every
    // permutation is a legal input: the statement guarantees the array really is some BST's
    // preorder, so the test has to generate it from a tree rather than shuffle values.
    {
        vector<int> big;
        function<void(int, int)> emit = [&](int lo, int hi) {
            if (lo > hi) return;
            int mid = lo + (hi - lo) / 2;
            big.push_back(mid);
            emit(lo, mid - 1);
            emit(mid + 1, hi);
        };
        emit(1, 100);
        assert(big.size() == 100);
        auto a = big, b = big, c = big;
        TreeNode* r1 = Solution().bstFromPreorder(a);
        TreeNode* r2 = SolutionStack().bstFromPreorder(b);
        TreeNode* r3 = SolutionSplit().bstFromPreorder(c);
        assert(serialize(r1) == serialize(r2));
        assert(serialize(r1) == serialize(r3));
        assert(isBST(r1, LONG_MIN, LONG_MAX));
        vector<int> pre;
        preorderOf(r1, pre);
        assert(pre == big);
    }

    // the right spine at the limit, the worst case for approach 1's rescan
    {
        vector<int> spine(100);
        iota(spine.begin(), spine.end(), 1);
        auto a = spine, b = spine, c = spine;
        TreeNode* r1 = Solution().bstFromPreorder(a);
        assert(serialize(r1) == serialize(SolutionStack().bstFromPreorder(b)));
        assert(serialize(r1) == serialize(SolutionSplit().bstFromPreorder(c)));
        assert(isBST(r1, LONG_MIN, LONG_MAX));
        for (TreeNode* n = r1; n; n = n->right) assert(n->left == nullptr);
    }

    puts("construct-binary-search-tree-from-preorder-traversal: ok");
}
#endif
