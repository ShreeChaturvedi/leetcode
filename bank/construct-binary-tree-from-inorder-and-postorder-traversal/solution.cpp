// construct-binary-tree-from-inorder-and-postorder-traversal | LC 106 | Medium | https://leetcode.com/problems/construct-binary-tree-from-inorder-and-postorder-traversal/
// Approaches: 1) postorder cursor running backwards, right subtree built before left, inorder index map  <- primary
//             2) recursive split with explicit index ranges, linear scan for the root, O(n^2)
// C++ only: pure index bookkeeping, identical in every language.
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

// ===== Approach 1: backwards postorder cursor + inorder index map. Time O(n), Space O(n). PRIMARY.
// Postorder is left, right, ROOT, so read it from the END: the last element is the root, and
// stripping it leaves ... right subtree, root-of-right, at the new end. So a single cursor walking
// backwards emits nodes in the order root, entire right subtree, entire left subtree. That order is
// the one constraint on the code: node->right MUST be built before node->left, or the cursor hands
// the right subtree's nodes to the left side. It is the mirror image of LC 105, where preorder runs
// forwards and left goes first.
//
// The inorder index map turns "where does this value split inorder" from a scan into a lookup,
// which is the difference between O(n^2) and O(n) on the 3000-node skewed input the constraints
// allow. Values are guaranteed unique, which is what makes the map well defined.
//
// Unlike LC 889 (preorder + postorder), this pair determines the tree UNIQUELY, so the tests below
// assert the exact structure rather than a round trip. The reason is the one-child case: given
// postorder [2,1] the node 2 hangs off 1, and preorder cannot say which side, but inorder can --
// [2,1] puts 2 before 1 so 2 is the left child, [1,2] puts it after so 2 is the right child. Same
// postorder, different tree, and inorder is what separates them. main() asserts exactly that pair.
class Solution {
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        unordered_map<int, int> pos;
        pos.reserve(inorder.size() * 2);
        for (int i = 0; i < (int)inorder.size(); ++i) pos[inorder[i]] = i;
        int cursor = (int)postorder.size() - 1;
        return go(postorder, pos, cursor, 0, (int)inorder.size() - 1);
    }
private:
    TreeNode* go(const vector<int>& post, const unordered_map<int, int>& pos, int& cursor,
                 int lo, int hi) {
        if (lo > hi) return nullptr;
        int val = post[cursor--];
        TreeNode* node = new TreeNode(val);
        int mid = pos.at(val);
        node->right = go(post, pos, cursor, mid + 1, hi);   // must run BEFORE the left side
        node->left  = go(post, pos, cursor, lo, mid - 1);
        return node;
    }
};

// ===== Approach 2: explicit ranges on both arrays, root found by scanning. Time O(n^2), Space O(n).
// Same split, spelled out: the root is postorder's last element, its inorder position gives
// leftLen = mid - inLo, and postorder is laid out as [left block | right block | root], so the left
// block is postLo .. postLo + leftLen - 1 and the right block is the rest before the root. No shared
// cursor, so the two recursive calls may run in either order, which is the thing the primary version
// buys its speed by giving up. The find() is the O(n) part: on a skewed 3000-node tree that is ~4.5e6
// comparisons. Kept because working out both blocks by hand is what makes the cursor version obvious.
class SolutionRanges {
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        return go(inorder, 0, postorder, 0, (int)inorder.size());
    }
private:
    TreeNode* go(const vector<int>& in, int inLo, const vector<int>& post, int postLo, int len) {
        if (len <= 0) return nullptr;
        int val = post[postLo + len - 1];                  // postorder's last element is the root
        int mid = (int)(find(in.begin() + inLo, in.begin() + inLo + len, val) - in.begin());
        int leftLen = mid - inLo;
        TreeNode* node = new TreeNode(val);
        node->left  = go(in, inLo, post, postLo, leftLen);
        node->right = go(in, mid + 1, post, postLo + leftLen, len - leftLen - 1);
        return node;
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
static void inorderOf(TreeNode* n, vector<int>& out) {
    if (!n) return;
    inorderOf(n->left, out);
    out.push_back(n->val);
    inorderOf(n->right, out);
}
static void postorderOf(TreeNode* n, vector<int>& out) {
    if (!n) return;
    postorderOf(n->left, out);
    postorderOf(n->right, out);
    out.push_back(n->val);
}
static void preorderOf(TreeNode* n, vector<int>& out) {
    if (!n) return;
    out.push_back(n->val);
    preorderOf(n->left, out);
    preorderOf(n->right, out);
}

static void check(vector<int> in, vector<int> post, initializer_list<optional<int>> want) {
    vector<int> i1 = in, p1 = post, i2 = in, p2 = post;
    assert(same(Solution().buildTree(i1, p1), build(want)));
    assert(same(SolutionRanges().buildTree(i2, p2), build(want)));
}

int main() {
    check({9, 3, 15, 20, 7}, {9, 15, 7, 20, 3}, {3, 9, 20, null, null, 15, 7});  // sample 1
    check({-1}, {-1}, {-1});                                                     // sample 2

    // There is no ...WRONG class in this file, because nothing plausible survives the two samples.
    // Building left before right with the backwards cursor returns [3,20,null,7,null,15,...] on
    // sample 1 and walks the cursor off the front of postorder; splitting postorder as
    // [right | left | root] hangs 20 off the root instead of 9; treating inorder as a sorted BST
    // order gives leftLen 0 for root 3. Checked, all three, before writing this down. The one error
    // the samples COULD hide is putting a lone child on the wrong side -- sample 1's tree has no
    // single-child node and sample 2 has one node total -- but that error is only reachable by not
    // using inorder to pick the side, and without inorder there is no way to produce sample 1's
    // shape either. The pair below pins it regardless, because it is the fact that separates this
    // problem from LC 889.
    //
    // The uniqueness pair. Both trees have postorder [2,1] and preorder [1,2]; only the inorder
    // differs, and it is enough. This is exactly what LC 889 cannot do, which is why that problem
    // says "any valid answer" and this one does not.
    check({2, 1}, {2, 1}, {1, 2});          // 2 comes before 1 in inorder -> left child
    check({1, 2}, {2, 1}, {1, null, 2});    // 2 comes after 1  in inorder -> right child
    {
        vector<int> pre1, post1, pre2, post2;
        preorderOf(build({1, 2}), pre1);         postorderOf(build({1, 2}), post1);
        preorderOf(build({1, null, 2}), pre2);   postorderOf(build({1, null, 2}), post2);
        assert(pre1 == pre2 && post1 == post2);  // indistinguishable from preorder + postorder
    }

    check({3, 2, 1}, {3, 2, 1}, {1, 2, null, 3});       // fully left-skewed
    check({1, 2, 3}, {3, 2, 1}, {1, null, 2, null, 3}); // fully right-skewed, same postorder as above
    check({2, 1, 3}, {2, 3, 1}, {1, 2, 3});             // balanced
    check({1, 2, 3, 4}, {2, 1, 4, 3}, {3, 1, 4, null, 2});   // right child of a left child
    check({-3000, 0, 3000}, {-3000, 3000, 0}, {0, -3000, 3000});  // the stated value bounds

    {   // randomized round trip: random tree -> its two traversals -> rebuild -> compare structures.
        // Because the answer is unique, comparing structures is legitimate here; there is no need to
        // settle for "the traversals match", the way LC 889 has to.
        mt19937 rng(106);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 40);
            vector<int> vals(n);
            iota(vals.begin(), vals.end(), -20);                 // distinct, spanning negatives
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
            vector<int> in, post;
            inorderOf(nodes[0], in);
            postorderOf(nodes[0], post);
            vector<int> i1 = in, p1 = post, i2 = in, p2 = post;
            assert(same(Solution().buildTree(i1, p1), nodes[0]));
            assert(same(SolutionRanges().buildTree(i2, p2), nodes[0]));
        }
    }
    {   // 3000 nodes, the stated limit, as a right-skewed chain. The map version only; the scanning
        // one would do ~4.5e6 comparisons here, which is the whole reason it is not primary.
        int n = 3000;
        vector<int> in(n), post(n);
        for (int i = 0; i < n; ++i) { in[i] = i; post[i] = n - 1 - i; }  // root last, root-first reversed
        TreeNode* root = Solution().buildTree(in, post);
        int depth = 0;
        for (TreeNode* cur = root; cur; cur = cur->right) {
            assert(cur->val == depth);
            assert(!cur->left);
            ++depth;
        }
        assert(depth == n);
    }
    puts("construct-binary-tree-from-inorder-and-postorder-traversal: ok");
}
#endif
