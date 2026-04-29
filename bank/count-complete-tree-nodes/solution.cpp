// count-complete-tree-nodes | LC 222 | Medium | https://leetcode.com/problems/count-complete-tree-nodes/
// Approaches: 1) compare left and right spine heights, recurse into the imperfect child only,
//                O(log^2 n)  <- primary
//             2) binary search the last level, testing a position by following its index bits,
//                O(log^2 n)
//             3) plain DFS, O(n), kept because the statement explicitly rules it out
// The statement asks for less than O(n), so counting every node is the thing NOT to do. The lever
// is completeness: walking down the leftmost spine and the rightmost spine of any subtree gives
// two heights, and if they are equal that subtree is PERFECT, so its size is 2^h - 1 with no
// traversal at all. Only one child per level can be imperfect, so the recursion is a single path
// down the tree with an O(log n) height probe at each step.
// Both fast approaches carry a `visits` counter so main() can prove the bound instead of asserting
// it in a comment; delete the counter freely when pasting into LeetCode.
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

// ===== Approach 1: spine-height comparison. Time O(log^2 n), Space O(log n) for the recursion.
// PRIMARY.
// leftHeight walks left-left-left, rightHeight walks right-right-right. In a complete tree the
// left spine is always the longest root-to-leaf path and the right spine the shortest, so
// lh == rh means every level is full: return (1 << lh) - 1 immediately.
// Why it is O(log^2 n) and not O(log n) * O(n): at any node at most one of the two children is
// imperfect, because the last level fills left to right. The perfect child answers from its own
// height probe in O(log n) and stops; the imperfect one recurses. So the call tree is a single
// root-to-leaf path of length h = O(log n), and each step spends O(log n) on probes. The counter
// test below pins this at 50000 nodes: 507 node visits versus 100001 for the plain DFS.
class Solution {
public:
    int countNodes(TreeNode* root) {
        if (!root) return 0;
        ++visits;
        int lh = leftHeight(root), rh = rightHeight(root);
        if (lh == rh) return (1 << lh) - 1;            // perfect subtree, counted without walking it
        return 1 + countNodes(root->left) + countNodes(root->right);
    }

    long long visits = 0;   // instrumentation for the complexity test only; delete freely

private:
    int leftHeight(TreeNode* n) { int h = 0; for (; n; n = n->left)  { ++h; ++visits; } return h; }
    int rightHeight(TreeNode* n) { int h = 0; for (; n; n = n->right) { ++h; ++visits; } return h; }
};

// ===== Approach 2: binary search over the last level. Time O(log^2 n), Space O(1).
// The first d levels are full, so they hold 2^d - 1 nodes; the only question is how many of the
// 2^d slots on the last level exist. Those slots are filled left to right, so "slot k exists" is
// monotone decreasing in k and binary-searchable.
// The addressing trick: the path from the root to last-level slot k is the d-bit binary form of k,
// most significant bit first, 0 = go left and 1 = go right. So an existence test is d pointer
// steps. log(2^d) iterations of a d-step test is O(d^2) = O(log^2 n).
// Iterative, so unlike approach 1 it uses no stack at all.
class SolutionBinarySearch {
public:
    int countNodes(TreeNode* root) {
        if (!root) return 0;
        int d = 0;
        for (TreeNode* n = root; n->left; n = n->left) { ++d; ++visits; }   // depth of the last level
        if (d == 0) { ++visits; return 1; }

        int lo = 0, hi = (1 << d) - 1;                 // slot indices on the last level
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;          // bias up: we want the last existing slot
            if (exists(root, mid, d)) lo = mid; else hi = mid - 1;
        }
        return (1 << d) - 1 + lo + 1;                  // full levels above, plus slots 0..lo
    }

    long long visits = 0;   // instrumentation for the complexity test only; delete freely

private:
    bool exists(TreeNode* n, int k, int d) {
        for (int bit = d - 1; bit >= 0 && n; --bit) {
            ++visits;
            n = (k >> bit & 1) ? n->right : n->left;
        }
        ++visits;
        return n != nullptr;
    }
};

// ===== Approach 3: count every node. Time O(n), Space O(h). The answer the statement rejects.
// Kept precisely so the counter test can show the gap: at the stated maximum of 50000 nodes this
// touches every one of them (plus the null children) while approach 1 touches a few hundred.
class SolutionDFS {
public:
    int countNodes(TreeNode* root) {
        ++visits;
        if (!root) return 0;
        return 1 + countNodes(root->left) + countNodes(root->right);
    }

    long long visits = 0;
};

#ifndef LEETCODE_SUBMIT
// Build the complete tree on n nodes: array index i has children 2i+1 and 2i+2, which is exactly
// "every level full except the last, last level packed left".
static TreeNode* build(int n) {
    if (n == 0) return nullptr;
    vector<TreeNode*> node(n);
    for (int i = 0; i < n; ++i) node[i] = new TreeNode(i + 1);
    for (int i = 0; i < n; ++i) {
        if (2 * i + 1 < n) node[i]->left = node[2 * i + 1];
        if (2 * i + 2 < n) node[i]->right = node[2 * i + 2];
    }
    return node[0];
}
static void freeTree(TreeNode* r) {
    if (!r) return;
    freeTree(r->left); freeTree(r->right); delete r;
}
int main() {
    {   // samples: [1,2,3,4,5,6] is 6 nodes, [] is 0, [1] is 1
        for (int n : {6, 0, 1}) {
            TreeNode* r = build(n);
            assert(Solution().countNodes(r) == n);
            assert(SolutionBinarySearch().countNodes(r) == n);
            assert(SolutionDFS().countNodes(r) == n);
            freeTree(r);
        }
    }
    {   // every size from 0 to 600. This sweeps every shape of last level: empty, one node,
        // exactly half full, one short of full, and full (where lh == rh fires at the root).
        for (int n = 0; n <= 600; ++n) {
            TreeNode* r = build(n);
            assert(Solution().countNodes(r) == n);
            assert(SolutionBinarySearch().countNodes(r) == n);
            freeTree(r);
        }
    }
    {   // perfect trees, where the whole answer comes from one height probe at the root
        for (int h = 1; h <= 14; ++h) {
            int n = (1 << h) - 1;
            TreeNode* r = build(n);
            Solution s;
            assert(s.countNodes(r) == n);
            assert(s.visits <= 2 * h + 2);         // one node plus the two spines, nothing else
            assert(SolutionBinarySearch().countNodes(r) == n);
            freeTree(r);
        }
    }
    {   // THE COMPLEXITY CLAIM, measured rather than asserted in prose.
        // n = 50000 is the stated maximum. h = 16 levels (2^15 - 1 = 32767 < 50000 < 65535).
        // The bound to beat is o(n): both fast approaches must stay near h^2, not near n.
        const int n = 50000;
        TreeNode* r = build(n);
        int h = 0;
        for (long long p = 1; p - 1 < n; p *= 2) ++h;   // h = number of levels = 16
        assert(h == 16);

        Solution a;
        assert(a.countNodes(r) == n);
        assert(a.visits <= 2LL * h * h);               // measured 507; 2*16*16 = 512
        assert(a.visits * 50 < n);                     // and it is two orders below n

        SolutionBinarySearch b;
        assert(b.countNodes(r) == n);
        assert(b.visits <= 2LL * h * h);               // measured 255
        assert(b.visits * 50 < n);

        SolutionDFS c;
        assert(c.countNodes(r) == n);
        assert(c.visits == 2LL * n + 1);               // O(n): every node and every null child
        assert(c.visits > 190LL * a.visits);           // the gap the statement is asking for
        freeTree(r);
    }
    {   // worst shape for approach 1: the last level exactly half full, so the height mismatch
        // persists all the way down and neither child short-circuits early at the top
        const int n = 32768 + 16384;                   // 15 full levels plus half of level 16
        TreeNode* r = build(n);
        Solution a;
        assert(a.countNodes(r) == n);
        assert(a.visits <= 2LL * 16 * 16);             // measured 499
        freeTree(r);
    }
    {   // n one short of a perfect tree: the rightmost slot is the only one missing
        const int n = (1 << 15) - 2;
        TreeNode* r = build(n);
        Solution a;
        assert(a.countNodes(r) == n);
        assert(a.visits <= 3LL * 15 * 15);             // measured 462
        assert(SolutionBinarySearch().countNodes(r) == n);
        freeTree(r);
    }
    puts("count-complete-tree-nodes: ok");
}
#endif
