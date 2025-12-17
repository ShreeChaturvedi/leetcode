// path-sum-iii | LC 437 | Medium | https://leetcode.com/problems/path-sum-iii/
// Approaches: 1) running root-to-node prefix sum + hash map of seen prefixes, one DFS, O(n) <- primary
//             2) O(n^2): start a fresh downward walk from every node, kept for the derivation
// Paths go downward but need not start at the root or end at a leaf. That is exactly "count the
// subarrays summing to k" (LC 560) lifted onto the root-to-node chain.
// Overflow is real: 1000 nodes at 1e9 each makes a prefix sum of 1e12, so every running sum and
// every map key is long long. `targetSum` itself is small (|t| <= 1000) but the prefixes are not.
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

// ===== Approach 1: prefix sums along the current root-to-node path. Time O(n), Space O(h). PRIMARY.
// Let cur = sum of values from the root down to the current node. A downward path ending here with
// sum t corresponds to an ancestor (or the virtual empty prefix) whose running sum is cur - t. So
// keep a count of every running sum currently on the path and add seen[cur - t].
// Two details that are the whole problem:
//   - seen[0] = 1 seeds the empty prefix, which is what lets a path start at the root.
//   - the decrement on the way back up is mandatory. Without it, sums from a sibling subtree stay
//     in the map and get credited to paths that are not vertical.
// The count itself can exceed int in principle only if there were huge numbers of matches; with
// n <= 1000 the maximum is C(1000, 2)-ish, well inside int, but the accumulator is long long anyway.
class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        unordered_map<long long, int> seen;
        seen.reserve(64);
        seen[0] = 1;                               // the empty prefix: paths that start at the root
        long long total = 0;
        dfs(root, 0LL, (long long)targetSum, seen, total);
        return (int)total;
    }
private:
    void dfs(TreeNode* node, long long cur, long long t,
             unordered_map<long long, int>& seen, long long& total) {
        if (!node) return;
        cur += node->val;
        auto it = seen.find(cur - t);
        if (it != seen.end()) total += it->second;
        ++seen[cur];
        dfs(node->left,  cur, t, seen, total);
        dfs(node->right, cur, t, seen, total);
        --seen[cur];                               // leaving the path: undo, or siblings see it
    }
};

// ===== Approach 2: every node as a starting point, walk down. Time O(n*h) (O(n^2) skewed), Space O(h).
// The obvious first solution: for each node, count downward paths that start exactly there.
// Do not fold this into approach 1's traversal; keeping it separate is what makes the prefix-sum
// speedup visible.
class SolutionBrute {
public:
    int pathSum(TreeNode* root, int targetSum) {
        if (!root) return 0;
        return from(root, (long long)targetSum)
             + pathSum(root->left, targetSum)
             + pathSum(root->right, targetSum);
    }
private:
    int from(TreeNode* node, long long remaining) {
        if (!node) return 0;
        remaining -= node->val;
        int hit = (remaining == 0) ? 1 : 0;        // a path may continue past a zero-sum prefix
        return hit + from(node->left, remaining) + from(node->right, remaining);
    }
};

#ifndef LEETCODE_SUBMIT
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

int main() {
    auto check = [](vector<int> level, int t, int want) {
        TreeNode* r = build(level);
        assert(Solution().pathSum(r, t) == want);
        assert(SolutionBrute().pathSum(r, t) == want);
    };
    check({10, 5, -3, 3, 2, null, 11, 3, -2, null, 1}, 8, 3);   // sample 1
    check({5, 4, 8, 11, null, 13, 4, 7, 2, null, null, 5, 1}, 22, 3);  // sample 2
    check({}, 0, 0);                               // empty tree
    check({1}, 1, 1);                              // single node that matches
    check({1}, 0, 0);                              // single node, target 0: the empty path does not count
    check({0, 0, 0}, 0, 5);                        // zeros: root, each child, and root+each child
    check({-2, null, -3}, -5, 1);                  // negatives, the path is the whole chain
    check({1, -2, -3, 1, 3, -2, null, -1}, -1, 4);
    // the sibling-leak trap: without the decrement on the way back up, the left subtree's prefixes
    // would be credited to the right subtree
    check({1, 2, 3, 4, null, null, null}, 3, 2);   // 1+2 and 3
    {   // randomized cross-check against the start-from-every-node reference
        mt19937 rng(437);
        for (int trial = 0; trial < 800; ++trial) {
            int n = 1 + (int)(rng() % 14);
            vector<TreeNode*> nodes{new TreeNode((int)(rng() % 11) - 5)};
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode((int)(rng() % 11) - 5);
                while (true) {
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            for (int t = -6; t <= 6; ++t)
                assert(Solution().pathSum(nodes[0], t) == SolutionBrute().pathSum(nodes[0], t));
        }
    }
    {   // the overflow case that actually discriminates. A chain whose running sum lands on exactly
        // 2^32: 4 * 1e9 + 294967296 = 4294967296. In long long that prefix is 4294967296 and matches
        // nothing, so the answer is 0. In a 32-bit int it wraps to exactly 0, collides with the
        // seeded empty prefix, and the buggy version reports 1. Every value is inside the stated
        // [-1e9, 1e9] and the target is inside [-1000, 1000], so this is a real judge input.
        const int chain[] = {1000000000, 1000000000, 1000000000, 1000000000, 294967296};
        TreeNode* wrap = new TreeNode(chain[0]);
        TreeNode* w = wrap;
        for (int i = 1; i < 5; ++i) { w->left = new TreeNode(chain[i]); w = w->left; }
        assert(Solution().pathSum(wrap, 0) == 0);
        assert(SolutionBrute().pathSum(wrap, 0) == 0);
    }
    {   // depth: a 1000-node chain of 1e9 values, prefix sums up to 1e12. Note that this one alone
        // does NOT catch a 32-bit prefix sum (1e9 has order 2^23 mod 2^32, so no two of the first
        // 1000 prefixes collide) which is why the wrapping case above exists.
        TreeNode* root = new TreeNode(1000000000);
        TreeNode* cur = root;
        for (int i = 1; i < 1000; ++i) { cur->left = new TreeNode(1000000000); cur = cur->left; }
        assert(Solution().pathSum(root, 0) == 0);
        TreeNode* alt = new TreeNode(1000000000);
        alt->left = new TreeNode(-1000000000);
        alt->left->left = new TreeNode(1000);
        assert(Solution().pathSum(alt, 1000) == 2);        // {1e9, -1e9, 1000} and {1000}
        assert(SolutionBrute().pathSum(alt, 1000) == 2);
    }
    puts("path-sum-iii: ok");
}
#endif
