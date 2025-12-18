// create-binary-tree-from-descriptions | LC 2196 | Medium | https://leetcode.com/problems/create-binary-tree-from-descriptions/
// Approaches: 1) hash map val -> node + a child set O(n)  <- primary  2) array-indexed nodes, values <= 1e5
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

// ===== Approach 1: one pass, hash map plus a child set. Time O(n), Space O(n). PRIMARY.
// Descriptions arrive in arbitrary order, so a node may be named as a parent before it exists and as
// a child after it already does. Create-on-demand through the map fixes both: every value maps to
// exactly one node, whichever row mentions it first. Wiring is then direct, no recursion needed.
// The root is the one value that is never a child, and there is exactly one because the input is a
// valid tree. Track children in a set and subtract.
class Solution {
public:
    TreeNode* createBinaryTree(vector<vector<int>>& descriptions) {
        unordered_map<int, TreeNode*> node;
        unordered_set<int> isChild;
        node.reserve(descriptions.size() * 2);

        auto get = [&](int v) {
            TreeNode*& slot = node[v];
            if (!slot) slot = new TreeNode(v);
            return slot;
        };
        for (const auto& d : descriptions) {
            TreeNode* p = get(d[0]);
            TreeNode* c = get(d[1]);
            (d[2] ? p->left : p->right) = c;
            isChild.insert(d[1]);
        }
        for (const auto& [val, ptr] : node)
            if (!isChild.count(val)) return ptr;
        return nullptr;                                 // unreachable on valid input
    }
};

// ===== Approach 2: values are bounded by 1e5, so index arrays replace the hash maps.
// Time O(n + V), Space O(V) with V = 100001. Same shape, no hashing constant. Worth knowing when the
// value range is small and stated; useless the moment values are arbitrary ints.
class SolutionArray {
public:
    TreeNode* createBinaryTree(vector<vector<int>>& descriptions) {
        const int V = 100001;
        vector<TreeNode*> node(V, nullptr);
        vector<char> seen(V, 0), isChild(V, 0);

        auto get = [&](int v) {
            if (!node[v]) node[v] = new TreeNode(v);
            seen[v] = 1;
            return node[v];
        };
        for (const auto& d : descriptions) {
            TreeNode* p = get(d[0]);
            TreeNode* c = get(d[1]);
            (d[2] ? p->left : p->right) = c;
            isChild[d[1]] = 1;
        }
        for (const auto& d : descriptions)
            if (seen[d[0]] && !isChild[d[0]]) return node[d[0]];
        return nullptr;
    }
};

#ifndef LEETCODE_SUBMIT
// Serialize level order with -1 for null, trailing nulls trimmed: matches LeetCode's output form.
static vector<int> serialize(TreeNode* root) {
    vector<int> out;
    if (!root) return out;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front(); q.pop();
        if (!cur) { out.push_back(-1); continue; }
        out.push_back(cur->val);
        q.push(cur->left);
        q.push(cur->right);
    }
    while (!out.empty() && out.back() == -1) out.pop_back();
    return out;
}
static void check(vector<vector<int>> desc, vector<int> want) {
    vector<vector<int>> copy = desc;
    assert(serialize(Solution().createBinaryTree(desc)) == want);
    assert(serialize(SolutionArray().createBinaryTree(copy)) == want);
}
int main() {
    // sample 1: rows out of order, and 50 is named as a parent only after 20 exists
    check({{20, 15, 1}, {20, 17, 0}, {50, 20, 1}, {50, 80, 0}, {80, 19, 1}},
          {50, 20, 80, 15, 17, 19});
    // sample 2: a chain that alternates sides
    check({{1, 2, 1}, {2, 3, 0}, {3, 4, 1}}, {1, 2, -1, -1, 3, 4});
    check({{1, 2, 1}}, {1, 2});                          // single description, the minimum input
    check({{1, 2, 0}}, {1, -1, 2});                      // single right child
    check({{5, 3, 1}, {5, 6, 0}, {3, 2, 1}, {3, 4, 0}}, {5, 3, 6, 2, 4});   // full two levels
    // the root appears last and only as a parent; every earlier row builds the subtree first
    check({{2, 3, 1}, {3, 4, 0}, {1, 2, 0}}, {1, -1, 2, 3, -1, -1, 4});
    check({{100000, 1, 1}}, {100000, 1});                // value bounds

    // 10^4 descriptions, the stated limit: a left-leaning chain given bottom-up.
    {
        const int n = 10000;
        vector<vector<int>> chain;
        for (int v = n; v >= 2; --v) chain.push_back({v - 1, v, 1});
        TreeNode* root = Solution().createBinaryTree(chain);
        assert(root && root->val == 1);
        int depth = 0;
        for (TreeNode* cur = root; cur; cur = cur->left) ++depth;
        assert(depth == n);
    }
    puts("create-binary-tree-from-descriptions: ok");
}
#endif
