// path-existence-queries-in-a-graph-i | LC 3532 | Medium | https://leetcode.com/problems/path-existence-queries-in-a-graph-i/
// Approaches: 1) component id from one linear scan of the sorted array, O(n + q) <- primary
//             2) DSU over the n-1 adjacent pairs, O((n + q) a(n)), the same idea spelled out
//             3) O(n^2) edge enumeration + BFS, kept as the test oracle
// The graph has up to n^2/2 edges so it must never be built. `nums` is sorted, which collapses the
// whole thing to a scan.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: components are contiguous index ranges. Time O(n + q), Space O(n). PRIMARY.
// Claim: i and j (i < j) are connected iff every adjacent gap between them is <= maxDiff.
//   (<=) if nums[t+1] - nums[t] <= maxDiff for all t in [i, j), the chain i, i+1, ..., j is a path.
//   (=>) if some gap nums[t+1] - nums[t] > maxDiff, then no edge crosses the cut {0..t} | {t+1..n-1}:
//        any a <= t < t+1 <= b has nums[b] - nums[a] >= nums[t+1] - nums[t] > maxDiff because the
//        array is sorted. So the cut is a genuine separation.
// Therefore the components are exactly the maximal runs between big gaps. One pass assigns ids,
// each query is an id comparison. Note u == v is handled for free.
class Solution {
public:
    vector<bool> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        vector<int> comp(n, 0);
        for (int i = 1; i < n; ++i)
            comp[i] = comp[i - 1] + (nums[i] - nums[i - 1] > maxDiff ? 1 : 0);
        vector<bool> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) ans.push_back(comp[q[0]] == comp[q[1]]);
        return ans;
    }
};

// ===== Approach 2: DSU over adjacent pairs only. Time O((n + q) a(n)), Space O(n).
// Same observation, written the way the "Union-Find" tag suggests: unioning i with i+1 whenever the
// gap fits is enough, because every non-adjacent edge is implied by the adjacent ones it spans.
class SolutionDSU {
public:
    vector<bool> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        parent.assign(n, 0);
        iota(parent.begin(), parent.end(), 0);
        rnk.assign(n, 0);
        for (int i = 1; i < n; ++i)
            if (nums[i] - nums[i - 1] <= maxDiff) unite(i - 1, i);
        vector<bool> ans;
        ans.reserve(queries.size());
        for (const auto& q : queries) ans.push_back(find(q[0]) == find(q[1]));
        return ans;
    }
private:
    vector<int> parent, rnk;
    int find(int x) { while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) ++rnk[a];
    }
};

// ===== Approach 3: build every edge, BFS per component. Time O(n^2 + q), Space O(n^2). Oracle only.
// This is the definition transcribed literally, with no use of the sortedness. It is here to prove
// approach 1 on small inputs, including inputs that are NOT sorted, where the contiguity claim fails.
class SolutionBrute {
public:
    vector<bool> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        vector<vector<int>> adj(n);
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (abs(nums[i] - nums[j]) <= maxDiff) { adj[i].push_back(j); adj[j].push_back(i); }
        vector<int> comp(n, -1);
        int c = 0;
        for (int s = 0; s < n; ++s) {
            if (comp[s] != -1) continue;
            queue<int> q; q.push(s); comp[s] = c;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int v : adj[u]) if (comp[v] == -1) { comp[v] = c; q.push(v); }
            }
            ++c;
        }
        vector<bool> ans;
        for (const auto& q : queries) ans.push_back(comp[q[0]] == comp[q[1]]);
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   vector<int> nums{1, 3};
        vector<vector<int>> q{{0, 0}, {0, 1}};
        assert((Solution().pathExistenceQueries(2, nums, 1, q) == vector<bool>{true, false}));   // sample 1
    }
    {   vector<int> nums{2, 5, 6, 8};
        vector<vector<int>> q{{0, 1}, {0, 2}, {1, 3}, {2, 3}};
        assert((Solution().pathExistenceQueries(4, nums, 2, q) == vector<bool>{false, false, true, true}));   // sample 2
    }
    {   vector<int> nums{7};                       // n == 1, only the self query is possible
        vector<vector<int>> q{{0, 0}};
        assert((Solution().pathExistenceQueries(1, nums, 0, q) == vector<bool>{true}));
    }
    {   vector<int> nums{4, 4, 4, 4};              // all equal, maxDiff 0: one component
        vector<vector<int>> q{{0, 3}, {1, 2}};
        assert((Solution().pathExistenceQueries(4, nums, 0, q) == vector<bool>{true, true}));
    }
    {   vector<int> nums{0, 10, 20, 30};           // maxDiff 0 with distinct values: n singletons
        vector<vector<int>> q{{0, 1}, {2, 2}, {1, 3}};
        assert((Solution().pathExistenceQueries(4, nums, 0, q) == vector<bool>{false, true, false}));
    }
    {   // the transitivity trap: no edge 0-2, but 0-1-2 is a path
        vector<int> nums{1, 2, 3};
        vector<vector<int>> q{{0, 2}};
        assert((Solution().pathExistenceQueries(3, nums, 1, q) == vector<bool>{true}));
    }
    {   // random cross-check of both fast versions against the explicit-graph oracle
        mt19937 rng(3532);
        for (int trial = 0; trial < 500; ++trial) {
            int n = 1 + (int)(rng() % 12);
            vector<int> nums(n);
            for (int& x : nums) x = rng() % 20;
            sort(nums.begin(), nums.end());
            int maxDiff = rng() % 6;
            vector<vector<int>> qs;
            for (int i = 0; i < 10; ++i) qs.push_back({(int)(rng() % n), (int)(rng() % n)});
            vector<int> a = nums, b = nums, c = nums;
            auto want = SolutionBrute().pathExistenceQueries(n, c, maxDiff, qs);
            assert(Solution().pathExistenceQueries(n, a, maxDiff, qs) == want);
            assert(SolutionDSU().pathExistenceQueries(n, b, maxDiff, qs) == want);
        }
    }
    {   // n and q both at the stated limit: 1e5 nodes in alternating runs of 3
        const int n = 100000;
        vector<int> nums(n);
        for (int i = 0; i < n; ++i) nums[i] = (i / 3) * 10 + (i % 3);      // gap 8 between runs, 1 inside
        vector<vector<int>> qs;
        qs.reserve(100000);
        for (int i = 0; i < 100000; ++i) qs.push_back({i % n, (i + 1) % n});
        auto got = Solution().pathExistenceQueries(n, nums, 5, qs);
        assert(got.size() == 100000);
        assert(got[0] == true && got[1] == true && got[2] == false);       // 2 -> 3 crosses a run boundary
        vector<int> nums2 = nums;
        assert(SolutionDSU().pathExistenceQueries(n, nums2, 5, qs) == got);
    }
    puts("path-existence-queries-in-a-graph-i: ok");
}
#endif
