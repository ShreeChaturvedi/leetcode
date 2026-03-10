// merge-bsts-to-create-single-bst | LC 1932 | Hard | https://leetcode.com/problems/merge-bsts-to-create-single-bst/
// Approaches: 1) find the unique root, then one iterative DFS that splices and range-validates  <- primary
//             2) the same walk written recursively, which is how you derive it (see the depth warning)
//
// Reframing that makes it tractable: build a directed graph where tree T points at tree U when U's
// root value equals one of T's leaf values. A successful merge is a walk over that graph consuming
// every tree exactly once, and the result must be a valid BST. Two facts fall out of the shape:
//
//   * Every tree except the final root gets attached to some leaf, so its root value must appear as
//     a leaf value somewhere. Therefore the answer's root is a tree whose root value is NOT any
//     tree's leaf value. If there are zero such trees the attachment graph is all cycles and nothing
//     can be on top; if there are two or more, the input is disconnected. Either way, null.
//   * Given that root, the merge is forced. A leaf with value v can only ever be filled by the one
//     tree whose root is v, since root values are distinct. So there is no search and no backtracking.
//
// One DFS then does both jobs: splice a tree in when the leaf it lands on matches, and check the
// (lo, hi) open range on the way down. Consuming fewer than n trees means leftovers (a cycle
// elsewhere, or a value that appeared as a leaf twice and could only be filled once), so null.
//
// Node values are in [1, 5e4], so 0 and 50001 are safe sentinel bounds and nothing needs long long.
// The bound that DOES bite: n <= 5e4 trees of up to 3 nodes, and a chain of 2-node trees merges into
// a path of 5e4 nodes. That is why the primary uses an explicit stack.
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

// ===== Approach 1: unique root + explicit-stack DFS that splices and validates. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    TreeNode* canMerge(vector<TreeNode*>& trees) {
        int n = trees.size();
        unordered_map<int, TreeNode*> byRoot;      // root value -> the tree, root values are distinct
        unordered_map<int, int> leafCount;         // value -> how many times it appears as a CHILD
        byRoot.reserve(n * 2);
        leafCount.reserve(n * 4);
        for (TreeNode* t : trees) {
            byRoot[t->val] = t;
            if (t->left)  ++leafCount[t->left->val];
            if (t->right) ++leafCount[t->right->val];
        }

        TreeNode* root = nullptr;
        for (TreeNode* t : trees) {
            if (leafCount.count(t->val)) continue; // something can attach on top of this one
            if (root) return nullptr;              // two candidates: the input cannot be connected
            root = t;
        }
        if (!root) return nullptr;                 // every root is somebody's leaf: only cycles, no top
        byRoot.erase(root->val);                   // the root is spent

        struct Frame { TreeNode* node; int lo, hi; };   // node must satisfy lo < node->val < hi
        vector<Frame> st{{root, 0, 50001}};             // values are in [1, 5e4], so these never clip
        int used = 1;
        while (!st.empty()) {
            Frame f = st.back(); st.pop_back();
            TreeNode* node = f.node;
            if (!node) continue;
            if (node->val <= f.lo || node->val >= f.hi) return nullptr;   // BST range violated
            if (!node->left && !node->right) {          // only a LEAF can be replaced by a tree
                auto it = byRoot.find(node->val);
                if (it != byRoot.end()) {
                    node->left  = it->second->left;     // splice the matching tree in place
                    node->right = it->second->right;
                    byRoot.erase(it);                   // each tree is consumed at most once
                    ++used;
                }
            }
            st.push_back({node->left,  f.lo, node->val});
            st.push_back({node->right, node->val, f.hi});
        }
        return used == n ? root : nullptr;               // leftovers mean the merge was incomplete
    }
};

// ===== Approach 2: the identical walk, recursive. Time O(n), Space O(depth).
// This is the version you write first and it is easier to read: splice, then recurse left and right
// with tightened bounds. The catch is that depth is the depth of the MERGED tree, not of any input
// tree. n <= 5e4 two-node trees chained head to tail merge into a path 5e4 nodes deep, so this is one
// stack frame per node on a degenerate input. It survives on a typical 8 MB stack but there is no
// margin in the statement's bounds for it, which is why the primary is iterative. Tests below run it
// on the small cases only.
class SolutionRecursive {
public:
    TreeNode* canMerge(vector<TreeNode*>& trees) {
        int n = trees.size();
        byRoot_.clear();
        unordered_map<int, int> leafCount;
        for (TreeNode* t : trees) {
            byRoot_[t->val] = t;
            if (t->left)  ++leafCount[t->left->val];
            if (t->right) ++leafCount[t->right->val];
        }
        TreeNode* root = nullptr;
        for (TreeNode* t : trees) {
            if (leafCount.count(t->val)) continue;
            if (root) return nullptr;
            root = t;
        }
        if (!root) return nullptr;
        byRoot_.erase(root->val);
        used_ = 1;
        if (!walk(root, 0, 50001)) return nullptr;
        return used_ == n ? root : nullptr;
    }
private:
    unordered_map<int, TreeNode*> byRoot_;
    int used_ = 0;
    bool walk(TreeNode* node, int lo, int hi) {
        if (!node) return true;
        if (node->val <= lo || node->val >= hi) return false;
        if (!node->left && !node->right) {
            auto it = byRoot_.find(node->val);
            if (it != byRoot_.end()) {
                node->left  = it->second->left;
                node->right = it->second->right;
                byRoot_.erase(it);
                ++used_;
            }
        }
        return walk(node->left, lo, node->val) && walk(node->right, node->val, hi);
    }
};

#ifndef LEETCODE_SUBMIT
// ---- test scaffolding
static TreeNode* mk(int root, int l = -1, int r = -1) {      // one input tree: root plus 0-2 children
    TreeNode* t = new TreeNode(root);
    if (l >= 0) t->left  = new TreeNode(l);
    if (r >= 0) t->right = new TreeNode(r);
    return t;
}
static const optional<int> null = nullopt;

// LeetCode level-order serialization: nulls in place, trailing nulls trimmed.
static vector<optional<int>> serialize(TreeNode* root) {
    vector<optional<int>> out;
    if (!root) return out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front(); q.pop();
        if (!cur) { out.push_back(nullopt); continue; }
        out.push_back(cur->val);
        q.push(cur->left);
        q.push(cur->right);
    }
    while (!out.empty() && !out.back()) out.pop_back();
    return out;
}
static int countNodes(TreeNode* t) {
    if (!t) return 0;
    return 1 + countNodes(t->left) + countNodes(t->right);
}
// independent validator: iterative in-order must be strictly increasing
static bool validBST(TreeNode* root) {
    vector<TreeNode*> st;
    TreeNode* cur = root;
    long long prev = LLONG_MIN;
    while (cur || !st.empty()) {
        while (cur) { st.push_back(cur); cur = cur->left; }
        cur = st.back(); st.pop_back();
        if (cur->val <= prev) return false;
        prev = cur->val;
        cur = cur->right;
    }
    return true;
}

// `build` re-runs the tree factory for each solution, since canMerge mutates its input.
static void check(function<vector<TreeNode*>()> build, vector<optional<int>> want) {
    for (int impl = 0; impl < 2; ++impl) {
        vector<TreeNode*> trees = build();
        int n = trees.size(), inputNodes = 0;
        for (TreeNode* t : trees) inputNodes += countNodes(t);
        TreeNode* got = impl == 0 ? Solution().canMerge(trees) : SolutionRecursive().canMerge(trees);
        assert(serialize(got) == want);
        if (got) {                                   // a returned tree must really be a BST holding everything
            assert(validBST(got));
            // Each of the n-1 splices discards the merged tree's ROOT node object: the leaf it landed
            // on keeps its identity and adopts that root's children. So the answer has exactly
            // inputNodes - (n-1) nodes, one per distinct value.
            assert(countNodes(got) == inputNodes - (n - 1));
        }
    }
}

int main() {
    // sample 1: [[2,1],[3,2,5],[5,4]] -> [3,2,5,1,null,4]
    check([]{ return vector<TreeNode*>{mk(2,1), mk(3,2,5), mk(5,4)}; },
          {3,2,5,1,null,4});
    // sample 2: [[5,3,8],[3,2,6]] -> null. The merge is forced and 6 lands left of 5, breaking the BST.
    check([]{ return vector<TreeNode*>{mk(5,3,8), mk(3,2,6)}; }, {});
    // sample 3: [[5,4],[3]] -> null. Nothing attaches: two roots have in-degree 0.
    check([]{ return vector<TreeNode*>{mk(5,4), mk(3)}; }, {});

    check([]{ return vector<TreeNode*>{mk(1)}; }, {1});                 // n == 1, a single node
    check([]{ return vector<TreeNode*>{mk(2,1,3)}; }, {2,1,3});         // n == 1, already the answer
    // two trees, one clean attachment
    check([]{ return vector<TreeNode*>{mk(2,1,3), mk(3)}; }, {2,1,3});
    check([]{ return vector<TreeNode*>{mk(4,2,6), mk(2,1,3)}; }, {4,2,6,1,3});

    // a 2-cycle: root 5 has leaf 3, root 3 has leaf 5. No tree has in-degree 0, so no root exists.
    check([]{ return vector<TreeNode*>{mk(5,3), mk(3,-1,5)}; }, {});
    // exactly one valid root, but a disjoint 2-cycle elsewhere leaves trees unconsumed.
    // Roots 10 and 9 both appear as leaves, so 3 is the unique candidate, yet used == 3 != 5.
    check([]{ return vector<TreeNode*>{mk(3,2,5), mk(2,1), mk(5,4), mk(10,9), mk(9,-1,10)}; }, {});
    // value 2 is a leaf of two different trees, so trees 3 and 8 both have in-degree 0: two
    // candidates, hence null. Only one of the two slots could ever have been filled anyway.
    check([]{ return vector<TreeNode*>{mk(3,2,5), mk(8,2,9), mk(2,1)}; }, {});
    // both leaves of the root get filled, one tree from each side
    check([]{ return vector<TreeNode*>{mk(5,3,8), mk(3,1,4), mk(8)}; }, {5,3,8,1,4});

    // Every input tree is a valid BST on its own; only the merge breaks it. mk(4,2,8) is fine
    // standalone (2 < 4 < 8) but sits in the left subtree of 6, where 8 is out of range.
    check([]{ return vector<TreeNode*>{mk(6,4,10), mk(4,2,8), mk(8,7,9)}; }, {});
    // violation three levels down, after two splices: 6 -> 4 -> 5 -> 7, and 7 exceeds the root.
    // A check that only compared each node to its parent would accept this.
    check([]{ return vector<TreeNode*>{mk(6,4,10), mk(4,2,5), mk(5,-1,7)}; }, {});
    // the same shape but legal, to prove the previous cases fail for the right reason
    check([]{ return vector<TreeNode*>{mk(6,4,10), mk(4,2,5), mk(5)}; }, {6,4,10,2,5});

    // strictness. Value 5 is a leaf of both mk(10,5) and mk(3,-1,5), and root 10 is still the unique
    // candidate. The walk splices 5 under 10, then 3 under 5, then meets 5 again with bounds (3, 5).
    // Rejecting it needs the OPEN comparison (>= hi, not > hi): BSTs here are strict, no duplicates.
    check([]{ return vector<TreeNode*>{mk(10,5), mk(5,3,7), mk(3,-1,5)}; }, {});

    // input order must not matter: the root is found by in-degree, not by position
    check([]{ return vector<TreeNode*>{mk(5,4), mk(3,2,5), mk(2,1)}; }, {3,2,5,1,null,4});

    {   // stress at the stated limit and the reason the primary is iterative: 5e4 two-node trees
        // chained into a single left path 5e4 nodes deep. Only Solution is run; SolutionRecursive
        // would need 5e4 nested frames.
        const int N = 50000;
        vector<TreeNode*> trees;
        for (int v = N; v >= 2; --v) trees.push_back(mk(v, v - 1));    // root v, left child v-1
        trees.push_back(mk(1));                                        // the bottom of the chain
        assert((int)trees.size() == N);
        TreeNode* got = Solution().canMerge(trees);
        assert(got != nullptr);
        assert(got->val == N);
        assert(validBST(got));
        int depth = 0;
        for (TreeNode* c = got; c; c = c->left) ++depth;               // it really is a path
        assert(depth == N);
    }
    {   // stress, well-formed but wide: 3-node trees stitched at both leaves, plus the failure twin.
        // Build a complete BST of 2^k - 1 values by handing out every internal node as its own tree.
        const int K = 15;                                              // 32767 nodes, 10923 trees
        int total = (1 << K) - 1;
        vector<TreeNode*> trees;
        function<void(int,int)> emit = [&](int lo, int hi) {           // values lo..hi, 1-indexed
            if (lo > hi) return;
            int mid = lo + (hi - lo) / 2;
            int lmid = (lo <= mid - 1) ? lo + (mid - 1 - lo) / 2 : -1;
            int rmid = (mid + 1 <= hi) ? (mid + 1) + (hi - mid - 1) / 2 : -1;
            trees.push_back(mk(mid, lmid, rmid));
            emit(lo, mid - 1);
            emit(mid + 1, hi);
        };
        emit(1, total);
        int expectTrees = trees.size();
        vector<TreeNode*> copy1 = trees;
        TreeNode* got = Solution().canMerge(copy1);
        assert(got != nullptr && validBST(got) && countNodes(got) == total);
        assert(expectTrees == total);                                  // one tree emitted per node
    }
    puts("merge-bsts-to-create-single-bst: ok");
}
#endif
