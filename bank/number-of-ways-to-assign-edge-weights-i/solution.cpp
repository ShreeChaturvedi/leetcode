// number-of-ways-to-assign-edge-weights-i | LC 3558 | Medium | https://leetcode.com/problems/number-of-ways-to-assign-edge-weights-i/
// Root-to-deepest-node path, each edge weighted 1 or 2; count assignments with odd total, mod 1e9+7.
// Approaches: 1) BFS for the depth, then fast-power 2^(d-1)  <- primary
//             2) same depth, but the binomial sum sum_{k odd} C(d,k) summed explicitly, for the derivation
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: BFS depth + modular fast power. Time O(n log n) (the power), Space O(n). PRIMARY.
// Two independent halves, and the counting half collapses to one number.
//   Counting: weight 2 never changes parity, so the path sum is odd iff an odd number of its d edges
//   got weight 1. That is sum_{k odd} C(d,k) = 2^(d-1) for d >= 1. Which edges, and the tree's shape
//   below the root, are irrelevant.
//   Depth: d is the depth of the deepest node, i.e. the number of edges on the longest root-to-leaf
//   path. The statement says "select ANY one node x at the maximum depth" -- every such node gives
//   the same d, so there is nothing to choose and no need to count the deepest nodes.
// n >= 2, so d >= 1 and the exponent d-1 is never negative.
// BFS, not recursion: n = 1e5 in a straight chain would blow a recursive DFS stack.
class Solution {
public:
    int assignEdgeWeights(vector<vector<int>>& edges) {
        const long long MOD = 1'000'000'007;
        int n = (int)edges.size() + 1;
        vector<vector<int>> adj(n + 1);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }

        vector<int> depth(n + 1, -1);
        deque<int> q{1};
        depth[1] = 0;
        int maxDepth = 0;
        while (!q.empty()) {
            int v = q.front(); q.pop_front();
            maxDepth = max(maxDepth, depth[v]);
            for (int w : adj[v])
                if (depth[w] < 0) { depth[w] = depth[v] + 1; q.push_back(w); }
        }

        long long base = 2, e = maxDepth - 1, r = 1;   // 2^(maxDepth-1) mod MOD
        while (e > 0) {
            if (e & 1) r = r * base % MOD;
            base = base * base % MOD;
            e >>= 1;
        }
        return (int)r;
    }
};

// ===== Approach 2: same depth, binomial sum written out. Time O(n + d), Space O(n + d). Kept for the derivation.
// Adds C(d,1) + C(d,3) + ... directly with a Pascal row, showing where the 2^(d-1) came from.
class SolutionBinomial {
public:
    int assignEdgeWeights(vector<vector<int>>& edges) {
        const long long MOD = 1'000'000'007;
        int n = (int)edges.size() + 1;
        vector<vector<int>> adj(n + 1);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }

        vector<int> depth(n + 1, -1);
        deque<int> q{1};
        depth[1] = 0;
        int d = 0;
        while (!q.empty()) {
            int v = q.front(); q.pop_front();
            d = max(d, depth[v]);
            for (int w : adj[v])
                if (depth[w] < 0) { depth[w] = depth[v] + 1; q.push_back(w); }
        }

        vector<long long> row(d + 1, 0);               // Pascal row d, mod MOD
        row[0] = 1;
        for (int i = 1; i <= d; ++i)
            for (int j = i; j >= 1; --j) row[j] = (row[j] + row[j - 1]) % MOD;
        long long s = 0;
        for (int k = 1; k <= d; k += 2) s = (s + row[k]) % MOD;
        return (int)s;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: one edge, depth 1, 2^0 = 1
        vector<vector<int>> e{{1, 2}};
        assert(Solution().assignEdgeWeights(e) == 1);
        assert(SolutionBinomial().assignEdgeWeights(e) == 1);
    }
    {   // sample 2: depth 2 (nodes 4 and 5), 2^1 = 2
        vector<vector<int>> e{{1, 2}, {1, 3}, {3, 4}, {3, 5}};
        assert(Solution().assignEdgeWeights(e) == 2);
        assert(SolutionBinomial().assignEdgeWeights(e) == 2);
    }
    {   // edges arrive child-first and out of order; the tree is still rooted at 1, depth 3
        vector<vector<int>> e{{4, 3}, {2, 1}, {3, 2}};
        assert(Solution().assignEdgeWeights(e) == 4);      // 2^2
        assert(SolutionBinomial().assignEdgeWeights(e) == 4);
    }
    {   // star: every leaf is at depth 1, so d = 1 regardless of how wide the tree is
        vector<vector<int>> e{{1, 2}, {1, 3}, {1, 4}, {1, 5}, {1, 6}};
        assert(Solution().assignEdgeWeights(e) == 1);
        assert(SolutionBinomial().assignEdgeWeights(e) == 1);
    }
    {   // unbalanced: a long branch and a short one. Only the max depth counts, not the leaf count.
        vector<vector<int>> e{{1, 2}, {2, 3}, {3, 4}, {1, 5}};
        assert(Solution().assignEdgeWeights(e) == 4);      // d = 3
        assert(SolutionBinomial().assignEdgeWeights(e) == 4);
    }
    {   // stress: chain of 1e5 nodes. Depth 99999, so the answer is 2^99998 mod 1e9+7, and a
        // recursive DFS would overflow the stack here.
        int n = 100000;
        vector<vector<int>> e;
        e.reserve(n - 1);
        for (int i = 1; i < n; ++i) e.push_back({i, i + 1});
        long long expect = 1, b = 2, ex = n - 2;
        const long long MOD = 1'000'000'007;
        while (ex > 0) { if (ex & 1) expect = expect * b % MOD; b = b * b % MOD; ex >>= 1; }
        assert(Solution().assignEdgeWeights(e) == (int)expect);
        assert(SolutionBinomial().assignEdgeWeights(e) == (int)expect);
    }
    puts("number-of-ways-to-assign-edge-weights-i: ok");
}
#endif
