// sum-of-nodes-with-even-valued-grandparent | LC 1315 | Medium | https://leetcode.com/problems/sum-of-nodes-with-even-valued-grandparent/
// Approaches: 1) DFS carrying the parent and grandparent values  <- primary  2) iterative BFS over (node, parent, grandparent)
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

// ===== Approach 1: one DFS, threading the two nearest ancestors down. Time O(n), Space O(h). PRIMARY.
// A node needs to know its grandparent, and a top-down walk already knows it: pass the current node's
// value down as the child's parent and the current parent's value down as the child's grandparent.
// Sentinel 0 stands for "no such ancestor" and is safe because 1 <= Node.val <= 100, so a real value is
// never 0 and the root and its two children (which have no grandparent) can never be miscounted as
// having an even one - even though 0 itself is even, the check is `grand % 2 == 0 && grand != 0`.
// Equivalent reformulation: walk every node, and if its own value is even add the values of its four
// grandchildren. Same traversal, same cost; the ancestor-threading form is the one that generalises to
// "k levels up".
// Sizes: n <= 10^4 nodes with val <= 100, so the sum is at most 10^6 and fits in an int. Depth can also
// be 10^4 (a fully skewed tree), which is the reason Approach 2 exists.
class Solution {
public:
    int sumEvenGrandparent(TreeNode* root) {
        return dfs(root, 0, 0);
    }

private:
    static int dfs(TreeNode* node, int parent, int grand) {
        if (!node) return 0;
        int add = (grand != 0 && grand % 2 == 0) ? node->val : 0;
        return add + dfs(node->left, node->val, parent) + dfs(node->right, node->val, parent);
    }
};

// ===== Approach 2: BFS, queueing each node with its parent and grandparent values. Time O(n), Space O(n).
// The tree can be a 10^4-node chain, so the recursive version sits 10^4 frames deep. That is survivable
// on a normal 8 MB stack but it is the only real risk in this problem, and the explicit queue removes it
// entirely. The state carried per node is the same pair of ancestor values.
class SolutionBFS {
public:
    int sumEvenGrandparent(TreeNode* root) {
        if (!root) return 0;
        int total = 0;
        struct Item { TreeNode* node; int parent, grand; };
        queue<Item> q;
        q.push({root, 0, 0});
        while (!q.empty()) {
            Item it = q.front();
            q.pop();
            if (it.grand != 0 && it.grand % 2 == 0) total += it.node->val;
            if (it.node->left)  q.push({it.node->left,  it.node->val, it.parent});
            if (it.node->right) q.push({it.node->right, it.node->val, it.parent});
        }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
// No WRONG class: sample 1 already separates every plausible misreading. Checking the PARENT instead of
// the grandparent gives 28, summing the grandparents' own values gives 32, and treating "grandparent" as
// "any even ancestor" gives 47. The expected answer is 18, so the sample rejects all three.

static const int null = INT_MIN;

static TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == null) return nullptr;
    TreeNode* root = new TreeNode(a[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < a.size()) { if (a[i] != null) { cur->left  = new TreeNode(a[i]); q.push(cur->left);  } ++i; }
        if (i < a.size()) { if (a[i] != null) { cur->right = new TreeNode(a[i]); q.push(cur->right); } ++i; }
    }
    return root;
}

// Reference: materialise the parent pointers first, then look each node's grandparent up directly.
// No traversal-order reasoning, so it independently confirms the threaded-ancestor version.
static int viaParentMap(TreeNode* root) {
    if (!root) return 0;
    unordered_map<TreeNode*, TreeNode*> parent{{root, nullptr}};
    vector<TreeNode*> order{root};
    for (size_t i = 0; i < order.size(); ++i) {
        TreeNode* cur = order[i];
        for (TreeNode* c : {cur->left, cur->right})
            if (c) { parent[c] = cur; order.push_back(c); }
    }
    int total = 0;
    for (TreeNode* node : order) {
        TreeNode* p = parent[node];
        TreeNode* g = p ? parent[p] : nullptr;
        if (g && g->val % 2 == 0) total += node->val;
    }
    return total;
}

static void checkAll(vector<int> level, int want) {
    TreeNode* r = build(level);
    assert(Solution().sumEvenGrandparent(r) == want);
    assert(SolutionBFS().sumEvenGrandparent(r) == want);
    assert(viaParentMap(r) == want);
}

int main() {
    // sample 1: grandparent 6 covers 2 + 7 + 1 + 3 = 13, grandparent 8 covers 5. Total 18.
    checkAll({6, 7, 8, 2, 7, 1, 3, 9, null, 1, 4, null, null, null, 5}, 18);
    checkAll({1}, 0);                                   // sample 2: a single node has no grandparent
    checkAll({2}, 0);                                   // even root, still no grandchildren
    checkAll({2, 4, 6}, 0);                             // depth 1: nobody has a grandparent yet
    checkAll({2, 4, 6, 8, 10, 12, 14}, 44);             // first depth where it fires: 8+10+12+14
    checkAll({1, 2, 3, 4, 5, 6, 7}, 0);                 // odd grandparent, nothing counts
    checkAll({2, 3, 3, 4, null, null, 5}, 9);           // sparse: only 4 and 5 have grandparent 2
    checkAll({100, 1, 1, 100, 100, 100, 100}, 400);     // value range maximum, all four grandchildren
    checkAll({2, 2, null, 2, null, 2}, 4);              // left-leaning chain of 2s: depths 2 and 3

    // Randomised cross-check against the parent-map reference on small trees with mixed parities.
    {
        mt19937 rng(1315);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + (int)(rng() % 15);
            vector<int> level;
            level.push_back(1 + (int)(rng() % 100));
            for (int i = 1; i < 2 * n; ++i)
                level.push_back((rng() % 4 == 0) ? null : (int)(1 + rng() % 100));
            TreeNode* r = build(level);
            int want = viaParentMap(r);
            assert(Solution().sumEvenGrandparent(r) == want);
            assert(SolutionBFS().sumEvenGrandparent(r) == want);
        }
    }

    // n at the stated limit as a fully skewed chain: worst case for recursion depth.
    {
        TreeNode* root = new TreeNode(2);
        TreeNode* cur = root;
        int n = 10000;
        for (int i = 1; i < n; ++i) { cur->right = new TreeNode(2); cur = cur->right; }
        int want = 2 * (n - 2);                          // every node except the top two has grandparent 2
        assert(Solution().sumEvenGrandparent(root) == want);
        assert(SolutionBFS().sumEvenGrandparent(root) == want);
        assert(viaParentMap(root) == want);
    }
    puts("sum-of-nodes-with-even-valued-grandparent: ok");
}
#endif
