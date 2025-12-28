// jump-game-ix | LC 3660 | Medium | https://leetcode.com/problems/jump-game-ix/
// Approaches: 1) split into maximal blocks with a prefix max vs suffix min sweep, answer is the
//                block max O(n)  <- primary
//             2) literal directed reachability, BFS from every index O(n^3), the test oracle
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// The move rules look directed but are not. For a pair of indices a < b:
//   - the forward move a -> b is allowed iff nums[b] < nums[a];
//   - the backward move b -> a is allowed iff nums[a] > nums[b].
// Those are the same condition, so every edge is two-way and the reachable set from i is just i's
// connected component in the undirected graph "a < b and nums[a] > nums[b]", i.e. the inversions.
// Two consequences:
//   - Components are contiguous index intervals. If a < c < b and nums[a] > nums[b], then either
//     nums[c] < nums[a] (edge a-c) or nums[c] >= nums[a] > nums[b] (edge c-b), so every index
//     spanned by an edge is in the same component as its endpoints.
//   - A cut between i and i+1 exists exactly when no inversion crosses it, that is when
//     max(nums[0..i]) <= min(nums[i+1..n-1]).
// So one left-to-right sweep with a running max against a precomputed suffix min finds every block,
// and every index in a block answers that block's maximum. ans[i] >= nums[i] always, since i can
// stay put.

// ===== Approach 1: prefix max vs suffix min block split. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    vector<int> maxValue(vector<int>& nums) {
        int n = nums.size();
        vector<int> sufMin(n + 1, INT_MAX);
        for (int i = n - 1; i >= 0; --i) sufMin[i] = min(sufMin[i + 1], nums[i]);
        vector<int> ans(n);
        int runMax = INT_MIN, start = 0;
        for (int i = 0; i < n; ++i) {
            runMax = max(runMax, nums[i]);
            if (runMax <= sufMin[i + 1]) {               // nothing to the right is smaller: cut here
                for (int k = start; k <= i; ++k) ans[k] = runMax;
                start = i + 1;
                runMax = INT_MIN;
            }
        }
        return ans;                                      // sufMin[n] is INT_MAX, so i = n-1 always cuts
    }
};

// ===== Approach 2: literal reachability. Time O(n^3) worst case, Space O(n^2). Test oracle only.
// Builds the directed graph exactly as the statement words it, one edge per allowed jump in each
// direction separately, and BFS from every start index. Way too slow for n = 1e5, but it assumes
// nothing about symmetry or about components being intervals, which is precisely what makes it a
// real check on approach 1.
class SolutionBrute {
public:
    vector<int> maxValue(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> adj(n);
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) if (nums[j] < nums[i]) adj[i].push_back(j);   // forward
            for (int j = 0; j < i; ++j)     if (nums[j] > nums[i]) adj[i].push_back(j);   // backward
        }
        vector<int> ans(n);
        for (int s = 0; s < n; ++s) {
            vector<char> seen(n, 0);
            queue<int> q;
            q.push(s);
            seen[s] = 1;
            int best = nums[s];
            while (!q.empty()) {
                int cur = q.front(); q.pop();
                best = max(best, nums[cur]);
                for (int nxt : adj[cur]) if (!seen[nxt]) { seen[nxt] = 1; q.push(nxt); }
            }
            ans[s] = best;
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    assert(Solution().maxValue(nums) == want);
    assert(SolutionBrute().maxValue(nums) == want);
}

int main() {
    check({2, 1, 3}, {2, 2, 3});                         // sample 1: index 2 is isolated on its own
    check({2, 3, 1}, {3, 3, 3});                         // sample 2: forward then backward reaches 3
    check({5}, {5});                                     // n = 1, the answer is the element itself
    check({1, 2, 3, 4}, {1, 2, 3, 4});                   // strictly increasing: no inversion at all
    check({4, 3, 2, 1}, {4, 4, 4, 4});                   // strictly decreasing: one block
    check({7, 7, 7}, {7, 7, 7});                         // ties are not inversions, but the value
                                                         // is the same anyway
    check({1, 1, 2, 2}, {1, 1, 2, 2});                   // non-decreasing with ties: every index cuts
    check({3, 1, 2, 5, 4}, {3, 3, 3, 5, 5});             // two blocks, [0..2] and [3..4]
    check({1, 3, 2, 4}, {1, 3, 3, 4});                   // one inversion in the middle
    check({1000000000, 1}, {1000000000, 1000000000});    // the stated value ceiling
    check({1, 1000000000}, {1, 1000000000});
    {   // randomized cross-check against literal directed reachability, small values so blocks form
        mt19937 rng(3660);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 + (int)(rng() % 40);
            vector<int> a(n);
            int cap = trial % 2 ? 6 : 1000;              // ties common in one half, rare in the other
            for (int& x : a) x = 1 + (int)(rng() % cap);
            assert(Solution().maxValue(a) == SolutionBrute().maxValue(a));
        }
    }
    {   // 1e5 elements at the stated limit, built as 100 blocks of 1000. Each block is strictly
        // decreasing (so it is one component) and every block's values sit strictly above the
        // previous block's, so the cuts land exactly on the block boundaries and the answer for an
        // index is its own block's largest value.
        const int B = 100, W = 1000;
        vector<int> a;
        a.reserve(B * W);
        vector<int> want;
        want.reserve(B * W);
        for (int b = 0; b < B; ++b) {
            int base = b * W;
            for (int k = 0; k < W; ++k) a.push_back(base + W - k);   // base+W down to base+1
            for (int k = 0; k < W; ++k) want.push_back(base + W);
        }
        assert((int)a.size() == 100000);
        assert(Solution().maxValue(a) == want);
    }
    {   // 1e5 strictly increasing: every index is its own block, so the answer is the input
        vector<int> a(100000);
        for (int i = 0; i < 100000; ++i) a[i] = i + 1;
        assert(Solution().maxValue(a) == a);
    }
    {   // 1e5 strictly decreasing: a single block, everything answers the maximum
        vector<int> a(100000);
        for (int i = 0; i < 100000; ++i) a[i] = 100000 - i;
        assert(Solution().maxValue(a) == vector<int>(100000, 100000));
    }
    puts("jump-game-ix: ok");
}
#endif
