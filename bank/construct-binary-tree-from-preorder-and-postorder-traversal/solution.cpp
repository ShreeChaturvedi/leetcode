// construct-binary-tree-from-preorder-and-postorder-traversal | LC 889 | Medium | https://leetcode.com/problems/construct-binary-tree-from-preorder-and-postorder-traversal/
// Approaches: 1) single-pass stack over preorder, close nodes when postorder catches up  <- primary
//             2) recursive split using a value -> postorder index map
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

// ===== Approach 1: one stack, one pass. Time O(n), Space O(n). PRIMARY.
// Preorder and postorder do not determine the tree: a node with one child looks identical whether
// that child is left or right, which is why the problem says any valid answer. This builds the
// tree that always fills left first.
//
// Walk preorder, which is exactly the order nodes are entered. The stack holds the chain of nodes
// entered but not yet finished, root at the bottom. Each new node is attached to the top of the
// stack (left if free, else right) and pushed. Postorder is the order nodes are FINISHED, so a
// separate index j into postorder says which node should close next: while the stack top's value
// equals postorder[j], that node's subtree is complete, so pop it and advance j. Both indices move
// forward only, hence one pass.
class Solution {
public:
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        if (preorder.empty()) return nullptr;
        vector<TreeNode*> stack{new TreeNode(preorder[0])};
        size_t j = 0;                                 // next node to finish, in postorder
        for (size_t i = 1; i < preorder.size(); ++i) {
            while (!stack.empty() && stack.back()->val == postorder[j]) {
                stack.pop_back();                     // that subtree is done
                ++j;
            }
            TreeNode* node = new TreeNode(preorder[i]);
            if (!stack.back()->left) stack.back()->left = node;   // fill left first, always
            else stack.back()->right = node;
            stack.push_back(node);
        }
        return stack.front();
    }
};

// ===== Approach 2: recursive split. Time O(n), Space O(n). The textbook derivation.
// In preorder the root is first and the left subtree's root is second; in postorder the left
// subtree's root is the LAST element of the left block. So finding preorder[preStart+1] in
// postorder gives the left block's end, hence the left size, hence where to cut both arrays. The
// value -> postorder index map turns that lookup from O(n) into O(1), which is the difference
// between O(n^2) and O(n) on a degenerate chain. Values are distinct, so the map is well defined.
class SolutionRecursive {
    unordered_map<int, int> postIndex;

    TreeNode* build(const vector<int>& pre, int preStart, const vector<int>& post, int postStart,
                    int len) {
        if (len <= 0) return nullptr;
        TreeNode* root = new TreeNode(pre[preStart]);
        if (len == 1) return root;                    // no children to split
        int leftLen = postIndex[pre[preStart + 1]] - postStart + 1;
        root->left = build(pre, preStart + 1, post, postStart, leftLen);
        root->right = build(pre, preStart + 1 + leftLen, post, postStart + leftLen,
                            len - 1 - leftLen);
        return root;
    }

public:
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        postIndex.clear();
        for (int i = 0; i < (int)postorder.size(); ++i) postIndex[postorder[i]] = i;
        return build(preorder, 0, postorder, 0, (int)preorder.size());
    }
};

#ifndef LEETCODE_SUBMIT
static void preWalk(TreeNode* t, vector<int>& out) {
    if (!t) return;
    out.push_back(t->val);
    preWalk(t->left, out);
    preWalk(t->right, out);
}
static void postWalk(TreeNode* t, vector<int>& out) {
    if (!t) return;
    postWalk(t->left, out);
    postWalk(t->right, out);
    out.push_back(t->val);
}
static void freeTree(TreeNode* t) {
    if (!t) return;
    freeTree(t->left); freeTree(t->right); delete t;
}
static vector<int> levelOrder(TreeNode* t) {          // trailing nulls trimmed, LeetCode style
    vector<int> out;
    if (!t) return out;
    queue<TreeNode*> q;
    q.push(t);
    while (!q.empty()) {
        TreeNode* n = q.front(); q.pop();
        if (!n) continue;
        out.push_back(n->val);
        q.push(n->left); q.push(n->right);
    }
    return out;
}

// The answer is not unique, so the only honest assertion is that the tree round-trips: its own
// preorder and postorder traversals must reproduce the two input arrays exactly.
template <class S>
static void roundTrip(vector<int> pre, vector<int> post) {
    TreeNode* root = S().constructFromPrePost(pre, post);
    vector<int> gotPre, gotPost;
    preWalk(root, gotPre);
    postWalk(root, gotPost);
    assert(gotPre == pre);
    assert(gotPost == post);
    freeTree(root);
}

// Random binary tree, then its two traversals, as test input generated the legal way round.
static TreeNode* randomTree(mt19937& rng, vector<int>& labels, int& next) {
    if (next >= (int)labels.size()) return nullptr;
    TreeNode* root = new TreeNode(labels[next++]);
    int shape = uniform_int_distribution<int>(0, 3)(rng);
    if (shape != 1) root->left = randomTree(rng, labels, next);
    if (shape != 2) root->right = randomTree(rng, labels, next);
    return root;
}

int main() {
    {   // sample 1: the full tree of 7. Both approaches happen to rebuild it exactly, since every
        // node here has either two children or none, the case where the answer IS unique.
        vector<int> pre{1, 2, 4, 5, 3, 6, 7}, post{4, 5, 2, 6, 7, 3, 1};
        TreeNode* a = Solution().constructFromPrePost(pre, post);
        assert((levelOrder(a) == vector<int>{1, 2, 3, 4, 5, 6, 7}));
        freeTree(a);
        roundTrip<Solution>(pre, post);
        roundTrip<SolutionRecursive>(pre, post);
    }
    {   // sample 2: single node, the stated minimum length
        vector<int> pre{1}, post{1};
        roundTrip<Solution>(pre, post);
        roundTrip<SolutionRecursive>(pre, post);
    }
    {   // the ambiguous case: two nodes. [1,2]/[2,1] is both "2 is the left child" and "2 is the
        // right child". Assert the round trip, not the shape, and check this build picks left.
        vector<int> pre{1, 2}, post{2, 1};
        roundTrip<Solution>(pre, post);
        roundTrip<SolutionRecursive>(pre, post);
        TreeNode* a = Solution().constructFromPrePost(pre, post);
        assert(a->left && a->left->val == 2 && !a->right);
        freeTree(a);
    }
    {   // left-leaning chain of 30, the stated maximum length. O(n^2) lookup would be the risk here.
        int n = 30;
        vector<int> pre(n), post(n);
        for (int i = 0; i < n; ++i) pre[i] = i + 1;
        for (int i = 0; i < n; ++i) post[i] = n - i;
        roundTrip<Solution>(pre, post);
        roundTrip<SolutionRecursive>(pre, post);
    }
    {   // right-leaning chain: same preorder, same postorder as the left chain. Identical input,
        // and any tree matching it is accepted, which is the whole point of the round-trip check.
        vector<int> pre{1, 2, 3}, post{3, 2, 1};
        roundTrip<Solution>(pre, post);
        roundTrip<SolutionRecursive>(pre, post);
    }
    {   // 500 random trees of up to 30 distinct nodes, each fed back as its own traversals
        mt19937 rng(20260726);
        for (int t = 0; t < 500; ++t) {
            int n = uniform_int_distribution<int>(1, 30)(rng);
            vector<int> labels(n);
            iota(labels.begin(), labels.end(), 1);
            shuffle(labels.begin(), labels.end(), rng);
            int next = 0;
            TreeNode* src = randomTree(rng, labels, next);
            if (!src) continue;
            vector<int> pre, post;
            preWalk(src, pre);
            postWalk(src, post);
            freeTree(src);
            roundTrip<Solution>(pre, post);
            roundTrip<SolutionRecursive>(pre, post);
        }
    }
    puts("construct-binary-tree-from-preorder-and-postorder-traversal: ok");
}
#endif
