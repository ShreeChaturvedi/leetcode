// maximum-width-of-binary-tree | LC 662 | Medium | https://leetcode.com/problems/maximum-width-of-binary-tree/
// Approaches: 1) BFS level by level, heap indices rebased to 0 each level  <- primary
//             2) DFS preorder, leftmost index per depth, same rebasing
//
// Number the nodes as in a complete binary tree (root 1, children 2i and 2i+1) and a level's
// width is just last - first + 1, nulls in between counted for free.
//
// ON OVERFLOW, since this is where the problem is usually mistaught. The raw index really does
// blow up: 3000 nodes allow a chain 3000 deep, so the index reaches 2^3000 and no fixed-width
// type holds it. VERIFIED with -fsanitize=undefined: a 64-bit unnormalized version trips
// "signed integer overflow: 9223372036854775807 * 2" on a 2998-deep chain. But it does not
// produce a wrong answer, and that is the part people assert without checking: the level's
// width is a *difference* of indices, and two's-complement wraparound is a ring homomorphism,
// so the difference survives mod 2^32 as long as the true width is under 2^32. The statement
// guarantees the answer fits in a signed 32-bit int, so it always is. Measured on the two
// extreme trees in main(), unnormalized uint32, unnormalized int64 and the rebased version
// below all return the same correct numbers.
// So rebasing is not what saves the answer, it is what makes the code defined rather than
// lucky. After rebasing, a level's indices lie in [0, width-1] with width <= 2^31-1, and their
// children reach 2*(2^31-2)+1 = 2^32-3, which still exceeds int. Hence unsigned long long.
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

// ===== Approach 1: BFS, one level at a time. Time O(n), Space O(n). PRIMARY.
// The queue holds (node, index) for exactly one level, so the front is the leftmost and the
// back is the rightmost. Children are numbered off the *rebased* parent index, which keeps the
// whole level inside [0, width-1] instead of letting it grow like 2^depth.
class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        if (!root) return 0;
        unsigned long long best = 0;
        vector<pair<TreeNode*, unsigned long long>> level{{root, 0ULL}};
        while (!level.empty()) {
            unsigned long long first = level.front().second;
            best = max(best, level.back().second - first + 1);
            vector<pair<TreeNode*, unsigned long long>> next;
            next.reserve(level.size() * 2);
            for (auto [node, idx] : level) {
                unsigned long long b = idx - first;          // rebase: leftmost becomes 0
                if (node->left)  next.push_back({node->left,  2 * b});
                if (node->right) next.push_back({node->right, 2 * b + 1});
            }
            level.swap(next);
        }
        return (int)best;
    }
};

// ===== Approach 2: DFS preorder, left child before right. Time O(n), Space O(h).
// Going left-first means the first node reached at each depth is that depth's leftmost, so
// firstAt[depth] is final before any other node at that depth is visited and can be used to
// rebase on the spot. Same bound as approach 1: every stored index stays under 2^32.
// O(h) space beats approach 1's O(n) on a wide tree, and loses on a 3000-deep chain, where
// the recursion is 3000 frames.
class SolutionDFS {
public:
    int widthOfBinaryTree(TreeNode* root) {
        vector<unsigned long long> firstAt;
        unsigned long long best = 0;
        dfs(root, 0, 0ULL, firstAt, best);
        return (int)best;
    }

private:
    void dfs(TreeNode* node, size_t depth, unsigned long long idx,
             vector<unsigned long long>& firstAt, unsigned long long& best) {
        if (!node) return;
        if (depth == firstAt.size()) firstAt.push_back(idx);    // leftmost at this depth
        unsigned long long b = idx - firstAt[depth];
        best = max(best, b + 1);
        dfs(node->left,  depth + 1, 2 * b,     firstAt, best);
        dfs(node->right, depth + 1, 2 * b + 1, firstAt, best);
    }
};

#ifndef LEETCODE_SUBMIT
static const int NUL = INT_MIN;                                 // node values are -100..100

// LeetCode level-order array, NUL for null, trailing nulls omitted.
static TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size()) { if (a[i] != NUL) { cur->left  = new TreeNode(a[i]); q.push(cur->left);  } ++i; }
        if (i < a.size()) { if (a[i] != NUL) { cur->right = new TreeNode(a[i]); q.push(cur->right); } ++i; }
    }
    return root;
}

static TreeNode* chain(int nodes, bool goLeft, bool forkAtEnd) {
    TreeNode* root = new TreeNode(1);
    TreeNode* cur = root;
    for (int i = 1; i < nodes; ++i) {
        TreeNode* n = new TreeNode(1);
        (goLeft ? cur->left : cur->right) = n;
        cur = n;
    }
    if (forkAtEnd) { cur->left = new TreeNode(1); cur->right = new TreeNode(1); }
    return root;
}

// Left spine of 30 that then turns right, and a right spine of 31. Level 31 runs from raw
// index 2^31+1 to 2^32-1, so its width is exactly 2^31-1 = INT_MAX, the largest answer the
// problem's own guarantee permits. 63 nodes, well inside the 3000 limit.
static TreeNode* widestPermitted(bool addDeeperLevel) {
    TreeNode* root = new TreeNode(1);
    TreeNode* c = root;
    for (int i = 0; i < 30; ++i) { c->left = new TreeNode(1); c = c->left; }
    c->right = new TreeNode(1);
    c = root;
    for (int i = 0; i < 31; ++i) { c->right = new TreeNode(1); c = c->right; }
    if (addDeeperLevel) { c->left = new TreeNode(1); c->right = new TreeNode(1); }
    return root;
}

static void both(TreeNode* root, int want) {
    assert(Solution().widthOfBinaryTree(root) == want);
    assert(SolutionDFS().widthOfBinaryTree(root) == want);
}

int main() {
    // The three samples. Sample 2 is the one where the widest level is mostly nulls: level 4
    // is 6, null, null, null, null, null, 7.
    both(build({1, 3, 2, 5, 3, NUL, 9}), 4);
    both(build({1, 3, 2, 5, NUL, NUL, 9, 6, NUL, 7}), 7);
    both(build({1, 3, 2, 5}), 2);

    // Single node: the tree always has at least 1 node, so this is the smallest legal input.
    both(build({0}), 1);
    // Every level holds one node, so the answer is 1 no matter how deep.
    both(chain(3000, true, false), 1);
    both(chain(3000, false, false), 1);
    // 2998-deep right chain forking at the bottom. Raw index there is about 2^2999; the answer
    // is still 2, which is the wraparound point made above.
    both(chain(2998, false, true), 2);
    // Deep chain that alternates sides, so no side of the index is trivially constant.
    { TreeNode* root = new TreeNode(1); TreeNode* c = root;
      for (int i = 1; i < 2998; ++i) { TreeNode* n = new TreeNode(1);
          (i % 2 ? c->left : c->right) = n; c = n; }
      c->left = new TreeNode(1); c->right = new TreeNode(1);
      both(root, 2); }

    // Widest input the guarantee allows: exactly INT_MAX. Anything wider is not a legal input,
    // because the statement promises the answer fits in a signed 32-bit int.
    both(widestPermitted(false), INT_MAX);
    // Same tree with one more level hanging off the far right. That level's children are
    // computed from a rebased index of 2^31-2, so the products run to 2^32-3 and would not fit
    // in int; the answer is still the level below, INT_MAX.
    both(widestPermitted(true), INT_MAX);

    // Perfect tree of depth 10: 2047 nodes, widest level is 1024.
    { vector<int> a(2047, 7); both(build(a), 1024); }

    // Random trees, BFS against DFS. Grown by attaching each new node under a random free slot,
    // so the shapes are lopsided rather than balanced.
    { mt19937 rng(662);
      for (int t = 0; t < 500; ++t) {
        int n = 1 + rng() % 60;
        TreeNode* root = new TreeNode(0);
        vector<TreeNode*> nodes{root};
        for (int i = 1; i < n; ++i) {
            TreeNode* p = nodes[rng() % nodes.size()];
            while (p->left && p->right) p = nodes[rng() % nodes.size()];
            TreeNode* c = new TreeNode((int)(rng() % 201) - 100);
            if (p->left) p->right = c;
            else if (p->right) p->left = c;
            else if (rng() & 1) p->left = c; else p->right = c;
            nodes.push_back(c);
        }
        assert(Solution().widthOfBinaryTree(root) == SolutionDFS().widthOfBinaryTree(root));
      } }

    puts("maximum-width-of-binary-tree: ok");
}
#endif
