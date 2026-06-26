// binary-tree-cameras | LC 968 | Hard | https://leetcode.com/problems/binary-tree-cameras/
// Approaches: 1) greedy post-order over three node states, O(n) time O(h) space  <- primary
//             2) exact tree DP, three costs per node, the formulation that proves the greedy
//             3) brute force over every subset of nodes, exponential, test oracle only
// C++ only: the recursion is the whole problem and reads the same in every language.
//
// A camera at v covers v, v's parent, and v's children, so this is minimum dominating set on a
// tree. The general graph version is NP-hard; on a tree the parent/child structure collapses it.
//
// Why the greedy works. A leaf is never worth a camera: the set covered by a camera at a leaf
// (leaf + its parent) is a strict subset of the set covered by a camera at the leaf's parent
// (parent + parent's parent + all of the parent's children). So any solution with a camera on a
// leaf can be rewritten with the camera pushed up to the parent, never using more cameras. Apply
// that exchange bottom-up and an optimal solution exists in which a camera is placed only at the
// moment some child would otherwise stay uncovered. That is exactly the rule below, and it is why
// the post-order pass does not need to weigh alternatives: at each node the decision is forced.
//
// Three states come back from the recursion:
//   NEEDS_COVER  this node has no camera and nothing above/below covers it yet
//   HAS_CAMERA   a camera sits on this node (so its parent is covered too)
//   COVERED      no camera here, but a child has one, so this node is already covered
// nullptr returns COVERED: an absent child must never force its parent to spend a camera.
//
// The root is where solutions leak a camera. The post-order pass only ever places a camera when a
// CHILD reports NEEDS_COVER, and the root has no parent to run that check for it. If the root comes
// back NEEDS_COVER it is still uncovered and costs one more camera. Both official examples happen
// to leave the root covered, so a version missing that fixup passes them and then answers 0 for the
// single-node tree; SolutionNoRootFixWRONG below pins that down.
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

// ===== Approach 1: greedy post-order state machine. Time O(n), Space O(h). PRIMARY.
class Solution {
public:
    int minCameraCover(TreeNode* root) {
        cameras_ = 0;
        // The root has no parent, so nobody else can cover it: pay for it here.
        return dfs(root) == NEEDS_COVER ? cameras_ + 1 : cameras_;
    }

private:
    enum State { NEEDS_COVER, HAS_CAMERA, COVERED };
    int cameras_ = 0;

    State dfs(TreeNode* node) {
        if (!node) return COVERED;                 // absent children never demand a camera
        State l = dfs(node->left), r = dfs(node->right);
        if (l == NEEDS_COVER || r == NEEDS_COVER) {
            ++cameras_;                            // a child is uncovered: the parent must pay now
            return HAS_CAMERA;
        }
        if (l == HAS_CAMERA || r == HAS_CAMERA) return COVERED;
        return NEEDS_COVER;                        // both children covered by their own children
    }
};

// ===== Approach 2: exact tree DP, three costs per node. Time O(n), Space O(h).
// dfs(node) returns the minimum camera count for node's subtree under three conditions:
//   cam     node holds a camera, everything in the subtree covered
//   cov     node is covered by a child's camera, everything in the subtree covered
//   bare    node is NOT covered, but every strict descendant is (the parent will cover it)
// nullptr = {INF, 0, 0}: it cannot hold a camera, and it is trivially fine in the other two.
//   cam  = 1 + min over each child of all three states (a camera here covers both children)
//   cov  = at least one child holds a camera and the other is covered somehow
//   bare = both children covered WITHOUT a camera, since a child camera would cover this node
// Answer = min(cam, cov) at the root: "bare" is not an option there because no parent exists to
// cover the root, which is the same root case the greedy has to special-case. This formulation
// proves the greedy rather than assuming it, and it is the cross-check in the tests.
class SolutionDP {
public:
    int minCameraCover(TreeNode* root) {
        auto [cam, cov, bare] = dfs(root);
        (void)bare;
        return min(cam, cov);
    }

private:
    static constexpr int INF = 1'000'000;          // large enough that INF+INF stays inside int
    // {cam, cov, bare}
    array<int, 3> dfs(TreeNode* node) {
        if (!node) return {INF, 0, 0};
        auto L = dfs(node->left), R = dfs(node->right);
        int cam = 1 + min({L[0], L[1], L[2]}) + min({R[0], R[1], R[2]});
        int cov = min(L[0] + min(R[0], R[1]), R[0] + min(L[0], L[1]));
        int bare = L[1] + R[1];
        return {min(cam, INF), min(cov, INF), min(bare, INF)};
    }
};

// ===== Approach 3: brute force over every subset of nodes. Time O(2^n * n), Space O(n).
// Kept only as the oracle for the randomized tests. It also states the problem plainly: pick a set
// S of nodes so that every node is in S or adjacent to a node in S (closed-neighbourhood
// domination), minimizing |S|.
class SolutionBrute {
public:
    int minCameraCover(TreeNode* root) {
        vector<TreeNode*> nodes;
        unordered_map<TreeNode*, int> id;
        collect(root, nodes, id);
        int n = (int)nodes.size();
        assert(n <= 20);
        // covers[i] = bitmask of nodes covered by a camera at node i
        vector<int> covers(n, 0);
        for (int i = 0; i < n; ++i) {
            covers[i] |= 1 << i;
            if (nodes[i]->left)  covers[i] |= 1 << id[nodes[i]->left];
            if (nodes[i]->right) covers[i] |= 1 << id[nodes[i]->right];
        }
        for (int i = 0; i < n; ++i)                // a camera also covers the node's parent
            for (int c : {0, 1}) {
                TreeNode* ch = c ? nodes[i]->right : nodes[i]->left;
                if (ch) covers[id[ch]] |= 1 << i;
            }
        int full = (1 << n) - 1, best = n;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (__builtin_popcount(mask) >= best) continue;
            int cov = 0;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) cov |= covers[i];
            if (cov == full) best = __builtin_popcount(mask);
        }
        return best;
    }

private:
    void collect(TreeNode* node, vector<TreeNode*>& nodes, unordered_map<TreeNode*, int>& id) {
        if (!node) return;
        id[node] = (int)nodes.size();
        nodes.push_back(node);
        collect(node->left, nodes, id);
        collect(node->right, nodes, id);
    }
};

#ifndef LEETCODE_SUBMIT
// ===== The plausible wrong answer: the same greedy without the root fixup. It passes BOTH official
// examples (in each, the root ends up COVERED or takes a camera because a child needed one) and
// then reports 0 cameras for a one-node tree and 1 for a four-node chain that needs 2.
class SolutionNoRootFixWRONG {
public:
    int minCameraCover(TreeNode* root) {
        cameras_ = 0;
        dfs(root);
        return cameras_;
    }

private:
    enum State { NEEDS_COVER, HAS_CAMERA, COVERED };
    int cameras_ = 0;
    State dfs(TreeNode* node) {
        if (!node) return COVERED;
        State l = dfs(node->left), r = dfs(node->right);
        if (l == NEEDS_COVER || r == NEEDS_COVER) { ++cameras_; return HAS_CAMERA; }
        if (l == HAS_CAMERA || r == HAS_CAMERA) return COVERED;
        return NEEDS_COVER;
    }
};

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

static TreeNode* leftChain(int n) {
    TreeNode* root = new TreeNode(0);
    TreeNode* cur = root;
    for (int i = 1; i < n; ++i) { cur->left = new TreeNode(0); cur = cur->left; }
    return root;
}

static void check(initializer_list<optional<int>> in, int want) {
    TreeNode* root = build(in);
    assert(Solution().minCameraCover(root) == want);
    assert(SolutionDP().minCameraCover(root) == want);
}

int main() {
    check({0, 0, null, 0, 0}, 1);                          // sample 1: one camera at the middle node
    check({0, 0, null, 0, null, 0, null, null, 0}, 2);     // sample 2: five-node bent chain
    check({0}, 1);                                         // single node: nobody else can cover it
    check({0, 0}, 1);                                      // parent + one leaf: camera on the parent
    check({0, 0, 0}, 1);                                   // parent + two leaves: still one camera
    check({0, 0, 0, 0, 0, 0, 0}, 2);                       // perfect 3 levels: cameras on both children
    check({0, 0, null, 0, null, 0}, 2);                    // chain of 4: the root-fixup case
    check({0, null, 0, null, 0, null, 0, null, 0}, 2);     // chain of 5 on the right spine

    // Both official examples fail to separate the missing root fixup, so state it and then separate
    // it by hand.
    {
        TreeNode* s1 = build({0, 0, null, 0, 0});
        TreeNode* s2 = build({0, 0, null, 0, null, 0, null, null, 0});
        assert(SolutionNoRootFixWRONG().minCameraCover(s1) == 1);   // sample 1 still right
        assert(SolutionNoRootFixWRONG().minCameraCover(s2) == 2);   // sample 2 still right
        TreeNode* one = build({0});
        assert(SolutionNoRootFixWRONG().minCameraCover(one) == 0);  // separator: needs 1
        assert(Solution().minCameraCover(one) == 1);
        TreeNode* four = leftChain(4);
        assert(SolutionNoRootFixWRONG().minCameraCover(four) == 1); // separator: needs 2
        assert(Solution().minCameraCover(four) == 2);
    }

    // Paths: domination number of a path on n vertices is ceil(n/3).
    for (int n = 1; n <= 60; ++n) {
        TreeNode* chain = leftChain(n);
        assert(Solution().minCameraCover(chain) == (n + 2) / 3);
        assert(SolutionDP().minCameraCover(chain) == (n + 2) / 3);
    }

    {   // randomized cross-check of greedy vs DP vs exhaustive search on small trees
        mt19937 rng(968);
        for (int trial = 0; trial < 800; ++trial) {
            int n = 1 + (int)(rng() % 12);
            vector<TreeNode*> nodes{new TreeNode(0)};
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode(0);
                while (true) {
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            int want = SolutionBrute().minCameraCover(nodes[0]);
            assert(Solution().minCameraCover(nodes[0]) == want);
            assert(SolutionDP().minCameraCover(nodes[0]) == want);
        }
    }

    {   // randomized greedy-vs-DP on larger trees, where brute force is out of reach
        mt19937 rng(20968);
        for (int trial = 0; trial < 200; ++trial) {
            int n = 1 + (int)(rng() % 300);
            vector<TreeNode*> nodes{new TreeNode(0)};
            for (int i = 1; i < n; ++i) {
                TreeNode* fresh = new TreeNode(0);
                while (true) {
                    TreeNode* p = nodes[rng() % nodes.size()];
                    if (rng() % 2) { if (!p->left)  { p->left  = fresh; break; } }
                    else           { if (!p->right) { p->right = fresh; break; } }
                }
                nodes.push_back(fresh);
            }
            assert(Solution().minCameraCover(nodes[0]) == SolutionDP().minCameraCover(nodes[0]));
        }
    }

    {   // n at the stated limit, 1000 nodes in a chain: 334 cameras, and recursion depth 1000 is fine
        TreeNode* chain = leftChain(1000);
        assert(Solution().minCameraCover(chain) == 334);
        assert(SolutionDP().minCameraCover(chain) == 334);
    }

    {   // perfect tree of 1023 nodes (10 levels), the other shape at the size limit
        function<TreeNode*(int)> make = [&](int levels) -> TreeNode* {
            if (levels == 0) return nullptr;
            return new TreeNode(0, make(levels - 1), make(levels - 1));
        };
        TreeNode* perfect = make(10);
        assert(Solution().minCameraCover(perfect) == SolutionDP().minCameraCover(perfect));
    }

    puts("binary-tree-cameras: ok");
}
#endif
