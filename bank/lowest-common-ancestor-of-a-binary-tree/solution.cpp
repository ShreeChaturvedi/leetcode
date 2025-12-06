// lowest-common-ancestor-of-a-binary-tree | LC 236 | Medium | https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/
// Approaches: 1) one post-order DFS, "return whatever you found" O(n)  <- primary
//             2) parent map + ancestor set, the version that generalizes to repeated queries O(n)
//             3) root-to-node paths, longest common prefix. Kept as the independent oracle.
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// ===== Approach 1: one post-order pass. Time O(n), Space O(h). PRIMARY.
// No BST here, so the `lowest-common-ancestor-of-a-binary-search-tree` trick of comparing values
// against root->val does not apply. There is no ordering to steer by, only structure.
//
// The recursion returns "the most useful thing found in this subtree":
//   nullptr        neither p nor q is down here
//   p (or q)       exactly one of them is down here, and this is it
//   the LCA        both are down here
// Base case returns the node itself on hitting p or q, and crucially does NOT recurse further. That
// is what makes the p-is-an-ancestor-of-q case work: the search stops at p and reports p upward,
// which is the correct answer. A version that keeps descending to "confirm" q is below still gets
// the right node but does strictly more work for nothing.
//
// At an internal node: if both children came back non-null, p and q are on opposite sides, so THIS
// node is the split point and therefore the LCA. If exactly one came back non-null, pass it up
// unchanged. The first node that sees both sides non-null is by construction the lowest such node.
//
// The problem guarantees both p and q exist in the tree. Without that guarantee this returns p when
// only p is present, which is wrong, and you would need a second pass to confirm presence.
class Solution {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        if (!root || root == p || root == q) return root;
        TreeNode* l = lowestCommonAncestor(root->left, p, q);
        TreeNode* r = lowestCommonAncestor(root->right, p, q);
        if (l && r) return root;    // p and q split here
        return l ? l : r;           // whichever side found something, or nullptr
    }
};

// ===== Approach 2: parent pointers + ancestor set. Time O(n), Space O(n).
// Turn it into the "intersection of two linked lists" problem: record every node's parent, walk up
// from p marking ancestors, then walk up from q and return the first marked node. Worth knowing
// because it is iterative (no stack-depth worry on a 1e5-node degenerate chain, where approach 1
// recurses 1e5 deep) and because the parent map is built once and reused across many queries.
class SolutionParents {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        unordered_map<TreeNode*, TreeNode*> parent{{root, nullptr}};
        vector<TreeNode*> stk{root};
        while (!stk.empty() && (!parent.count(p) || !parent.count(q))) {
            TreeNode* n = stk.back(); stk.pop_back();
            for (TreeNode* c : {n->left, n->right})
                if (c) { parent[c] = n; stk.push_back(c); }
        }
        unordered_set<TreeNode*> seen;
        for (TreeNode* n = p; n; n = parent[n]) seen.insert(n);
        for (TreeNode* n = q; n; n = parent[n])
            if (seen.count(n)) return n;
        return nullptr;
    }
};

// ===== Approach 3: root-to-node paths. Time O(n), Space O(n). Oracle for the randomized test.
// Literal definition: the LCA is the last shared node of the two root-to-node paths. Shares no code
// with approach 1, which is the point.
class SolutionPaths {
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        vector<TreeNode*> a, b, cur;
        pathTo(root, p, cur, a);
        cur.clear();
        pathTo(root, q, cur, b);
        TreeNode* ans = nullptr;
        for (size_t i = 0; i < a.size() && i < b.size() && a[i] == b[i]; ++i) ans = a[i];
        return ans;
    }
private:
    bool pathTo(TreeNode* n, TreeNode* t, vector<TreeNode*>& cur, vector<TreeNode*>& out) {
        if (!n) return false;
        cur.push_back(n);
        if (n == t || pathTo(n->left, t, cur, out) || pathTo(n->right, t, cur, out)) {
            if (n == t) out = cur;
            cur.pop_back();
            return true;
        }
        cur.pop_back();
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
// --- test scaffolding: build from a LeetCode-style level-order array with -1001 for null ---
static const int NUL = -1001;
static TreeNode* build(const vector<int>& a, vector<TreeNode*>& all) {
    if (a.empty() || a[0] == NUL) return nullptr;
    vector<TreeNode*> nodes;
    auto mk = [&](int v) { TreeNode* n = new TreeNode(v); all.push_back(n); return n; };
    TreeNode* root = mk(a[0]);
    nodes.push_back(root);
    size_t i = 1;
    for (size_t k = 0; k < nodes.size() && i < a.size(); ++k) {
        TreeNode* cur = nodes[k];
        if (i < a.size()) { if (a[i] != NUL) { cur->left = mk(a[i]); nodes.push_back(cur->left); } ++i; }
        if (i < a.size()) { if (a[i] != NUL) { cur->right = mk(a[i]); nodes.push_back(cur->right); } ++i; }
    }
    return root;
}
static TreeNode* find(TreeNode* r, int v) {
    if (!r) return nullptr;
    if (r->val == v) return r;
    TreeNode* l = find(r->left, v);
    return l ? l : find(r->right, v);
}

int main() {
    {   // sample 1: p and q in different subtrees, answer is the root
        vector<TreeNode*> all;
        TreeNode* root = build({3, 5, 1, 6, 2, 0, 8, NUL, NUL, 7, 4}, all);
        TreeNode *p = find(root, 5), *q = find(root, 1);
        assert(Solution().lowestCommonAncestor(root, p, q) == root);
        assert(SolutionParents().lowestCommonAncestor(root, p, q) == root);
        assert(SolutionPaths().lowestCommonAncestor(root, p, q) == root);
        for (TreeNode* n : all) delete n;
    }
    {   // sample 2: q is a DESCENDANT of p, so the answer is p itself. The case the
        // "keep searching to confirm" instinct overcomplicates.
        vector<TreeNode*> all;
        TreeNode* root = build({3, 5, 1, 6, 2, 0, 8, NUL, NUL, 7, 4}, all);
        TreeNode *p = find(root, 5), *q = find(root, 4);
        assert(Solution().lowestCommonAncestor(root, p, q) == p);
        assert(SolutionParents().lowestCommonAncestor(root, p, q) == p);
        for (TreeNode* n : all) delete n;
    }
    {   // sample 3: the two-node minimum, n = 2
        vector<TreeNode*> all;
        TreeNode* root = build({1, 2}, all);
        TreeNode *p = find(root, 1), *q = find(root, 2);
        assert(Solution().lowestCommonAncestor(root, p, q) == root);
        for (TreeNode* n : all) delete n;
    }
    {   // degenerate left chain: both targets on the same single branch, deeper one is the LCA
        vector<TreeNode*> all;
        TreeNode* root = new TreeNode(0); all.push_back(root);
        TreeNode* cur = root;
        for (int i = 1; i < 8; ++i) { cur->left = new TreeNode(i); all.push_back(cur->left); cur = cur->left; }
        TreeNode *p = find(root, 3), *q = find(root, 7);
        assert(Solution().lowestCommonAncestor(root, p, q) == p);
        assert(SolutionParents().lowestCommonAncestor(root, p, q) == p);
        for (TreeNode* n : all) delete n;
    }
    {   // full value range: -1e9 .. 1e9, and node identity (not value) is what matters
        vector<TreeNode*> all;
        TreeNode* root = build({1000000000, -1000000000, 7}, all);
        TreeNode *p = find(root, -1000000000), *q = find(root, 7);
        assert(Solution().lowestCommonAncestor(root, p, q) == root);
        for (TreeNode* n : all) delete n;
    }
    {   // randomized: every (p, q) pair on random shapes, all three approaches must agree
        mt19937 rng(236);
        for (int t = 0; t < 300; ++t) {
            int n = 2 + rng() % 12;
            vector<TreeNode*> all;
            TreeNode* root = new TreeNode(0); all.push_back(root);
            for (int v = 1; v < n; ++v) {
                TreeNode* cur = root;
                while (true) {
                    bool goLeft = rng() % 2;
                    TreeNode*& child = goLeft ? cur->left : cur->right;
                    if (!child) { child = new TreeNode(v); all.push_back(child); break; }
                    cur = child;
                }
            }
            for (TreeNode* p : all) for (TreeNode* q : all) {
                if (p == q) continue;
                TreeNode* want = SolutionPaths().lowestCommonAncestor(root, p, q);
                assert(Solution().lowestCommonAncestor(root, p, q) == want);
                assert(SolutionParents().lowestCommonAncestor(root, p, q) == want);
            }
            for (TreeNode* nd : all) delete nd;
        }
    }
    {   // scale: 1e5 nodes in a balanced tree, both approaches finish
        int n = 100000;
        vector<TreeNode*> nodes;
        for (int i = 0; i < n; ++i) nodes.push_back(new TreeNode(i));
        for (int i = 0; i < n; ++i) {
            if (2 * i + 1 < n) nodes[i]->left = nodes[2 * i + 1];
            if (2 * i + 2 < n) nodes[i]->right = nodes[2 * i + 2];
        }
        // heap indices 40000 and 70000 meet at their common heap ancestor
        TreeNode* got = Solution().lowestCommonAncestor(nodes[0], nodes[40000], nodes[70000]);
        int a = 40000, b = 70000;
        while (a != b) { if (a > b) a = (a - 1) / 2; else b = (b - 1) / 2; }
        assert(got == nodes[a]);
        assert(SolutionParents().lowestCommonAncestor(nodes[0], nodes[40000], nodes[70000]) == nodes[a]);
        for (TreeNode* nd : nodes) delete nd;
    }
    puts("lowest-common-ancestor-of-a-binary-tree: ok");
}
#endif
