// subtree-of-another-tree | LC 572 | Easy | https://leetcode.com/problems/subtree-of-another-tree/
// Approaches: 1) DFS anchored at every node + isSameTree O(n*m)  <- primary
//             2) serialize both, substring search O(n+m)
// C++ only: the string-matching variant is the only interesting idea and it ports unchanged.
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

// ===== Approach 1: try every node as the anchor. Time O(n*m) worst case, Space O(h). PRIMARY.
// n <= 2000 and m <= 1000, so 2e6 comparisons is nothing. "Subtree" means node + ALL its
// descendants, so a partial match is not a match: isSame has to reach the leaves on both sides.
class Solution {
public:
    bool isSubtree(TreeNode* root, TreeNode* subRoot) {
        if (!root) return subRoot == nullptr;
        if (isSame(root, subRoot)) return true;
        return isSubtree(root->left, subRoot) || isSubtree(root->right, subRoot);
    }
private:
    bool isSame(TreeNode* a, TreeNode* b) {
        if (!a || !b) return a == b;
        return a->val == b->val && isSame(a->left, b->left) && isSame(a->right, b->right);
    }
};

// ===== Approach 2: serialize to strings, then substring search. Time O(n+m), Space O(n+m).
// Two traps that make the naive version wrong:
//   - null children MUST be emitted ('#'), or [1,2] and [1,null,2] serialize the same.
//   - values need delimiters, or subRoot [2] "matches" inside root [12].
// Emitting "^val" before each node and "#" for null kills both: every value is preceded by '^'
// and followed by a non-digit, so a match can only start at a real node boundary.
class SolutionSerialize {
public:
    bool isSubtree(TreeNode* root, TreeNode* subRoot) {
        string a, b;
        dump(root, a);
        dump(subRoot, b);
        return a.find(b) != string::npos;
    }
private:
    void dump(TreeNode* node, string& s) {
        if (!node) { s += '#'; return; }
        s += '^';
        s += to_string(node->val);
        dump(node->left, s);
        dump(node->right, s);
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

static void check(initializer_list<optional<int>> r, initializer_list<optional<int>> s, bool want) {
    TreeNode* root = build(r);
    TreeNode* sub = build(s);
    assert(Solution().isSubtree(root, sub) == want);
    assert(SolutionSerialize().isSubtree(root, sub) == want);
}

int main() {
    check({3, 4, 5, 1, 2}, {4, 1, 2}, true);                          // sample 1
    check({3, 4, 5, 1, 2, null, null, null, null, 0},                 // sample 2: the match has an
          {4, 1, 2}, false);                                          // extra child, so not a subtree
    check({1}, {1}, true);                                            // both single nodes
    check({1, 1}, {1}, true);                                         // the leaf, not the root, matches
    check({1, 2}, {1, null, 2}, false);                               // same values, mirrored shape
    check({12}, {2}, false);                                          // value prefix trap for approach 2
    check({-1, -2, -3}, {-3}, true);                                  // negative values
    check({1, 2, 3}, {1, 2, 3, 4}, false);                            // subRoot bigger than root
    {                                                                 // 2000-node all-same chain vs a
        TreeNode* root = new TreeNode(1);                             // 1000-node chain: worst case for
        TreeNode* cur = root;                                         // approach 1, and it still matches
        for (int i = 1; i < 2000; ++i) { cur->left = new TreeNode(1); cur = cur->left; }
        TreeNode* sub = new TreeNode(1);
        TreeNode* c2 = sub;
        for (int i = 1; i < 1000; ++i) { c2->left = new TreeNode(1); c2 = c2->left; }
        assert(Solution().isSubtree(root, sub) == true);
        assert(SolutionSerialize().isSubtree(root, sub) == true);
        c2->left = new TreeNode(2);                                   // one differing leaf: no match
        assert(Solution().isSubtree(root, sub) == false);
        assert(SolutionSerialize().isSubtree(root, sub) == false);
    }
    puts("subtree-of-another-tree: ok");
}
#endif
