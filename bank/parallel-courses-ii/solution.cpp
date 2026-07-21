// parallel-courses-ii | LC 1494 | Hard | https://leetcode.com/problems/parallel-courses-ii/
// Approaches: 1) bitmask DP over subsets O(3^n)  <- primary  2) top-down memo on the same states
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: bitmask DP over taken-course sets. Time O(3^n * n), Space O(2^n). PRIMARY.
// n <= 15 is the tell. Nothing else in the statement is small, and 2^15 = 32768 states with submask
// enumeration is 3^15 ~ 1.4e7 transitions, which is exactly the budget a bitmask DP wants.
//
// State: dp[mask] = fewest semesters to have completed exactly the set of courses in mask. A course is
// available in state mask iff it is not taken and pre[i] is a subset of mask, which is the single
// bit test (pre[i] & mask) == pre[i]. From mask you may take any subset of the available set of size
// up to k, so transition to dp[mask | sub] + 1.
//
// WHY GREEDY FAILS. The natural first answer is "each semester take k available courses" under some
// tie-break (lowest label, most dependents, longest remaining chain). All of them lose, because which
// k you take changes what unlocks NEXT, and no local score sees that. Both official samples happen to
// have fewer than k+1 choices at every branch, so they do not expose it; see the separators in main().
// When you cannot rank the choices, you enumerate them, and enumeration over 15 items is a bitmask.
//
// Taking fewer than the full available set can be optimal, so the enumeration must include all
// k-subsets; only when |available| <= k is "take everything" safe (a course taken earlier never hurts,
// since prerequisites are the only constraint and taking one can only add availability).
class Solution {
public:
    int minNumberOfSemesters(int n, vector<vector<int>>& relations, int k) {
        vector<int> pre(n, 0);
        for (const auto& r : relations) pre[r[1] - 1] |= 1 << (r[0] - 1);
        const int FULL = (1 << n) - 1;
        vector<int> dp(1 << n, INT_MAX);
        dp[0] = 0;
        for (int mask = 0; mask < FULL; ++mask) {
            if (dp[mask] == INT_MAX) continue;
            int avail = 0;
            for (int i = 0; i < n; ++i)
                if (!(mask >> i & 1) && (pre[i] & mask) == pre[i]) avail |= 1 << i;
            if (__builtin_popcount(avail) <= k) {
                dp[mask | avail] = min(dp[mask | avail], dp[mask] + 1);   // room for all of them
            } else {
                // Enumerate every submask of avail, keep the ones of size exactly k. Taking fewer
                // than k here is never better: any smaller choice is dominated by a k-sized superset.
                for (int sub = avail; sub; sub = (sub - 1) & avail)
                    if (__builtin_popcount(sub) == k)
                        dp[mask | sub] = min(dp[mask | sub], dp[mask] + 1);
            }
        }
        return dp[FULL];
    }
};

// ===== Approach 2: top-down memo on the same state. Time O(3^n * n), Space O(2^n).
// The shape LeetCode's own hint describes ("backtracking with states (bitmask, degrees)"), but with
// the memo table that turns the backtracking from exponential-with-repeats into 2^n distinct states.
// Note the hint's second half ("it is optimal at every step to take the maximum number of courses
// limited by k") is FALSE as a rule for choosing WHICH courses; it is only true about how many.
class SolutionMemo {
    int n, k, FULL;
    vector<int> pre, memo;
    int go(int mask) {
        if (mask == FULL) return 0;
        int &m = memo[mask];
        if (m != -1) return m;
        int avail = 0;
        for (int i = 0; i < n; ++i)
            if (!(mask >> i & 1) && (pre[i] & mask) == pre[i]) avail |= 1 << i;
        if (__builtin_popcount(avail) <= k) return m = 1 + go(mask | avail);
        int best = INT_MAX;
        for (int sub = avail; sub; sub = (sub - 1) & avail)
            if (__builtin_popcount(sub) == k)
                best = min(best, 1 + go(mask | sub));
        return m = best;
    }
public:
    int minNumberOfSemesters(int n_, vector<vector<int>>& relations, int k_) {
        n = n_; k = k_; FULL = (1 << n) - 1;
        pre.assign(n, 0);
        for (const auto& r : relations) pre[r[1] - 1] |= 1 << (r[0] - 1);
        memo.assign(1 << n, -1);
        return go(0);
    }
};

// ===== WRONG A: greedy, lowest course label first. Passes both official samples.
class SolutionWrongGreedyLabel {
public:
    int minNumberOfSemesters(int n, vector<vector<int>>& relations, int k) {
        vector<int> pre(n, 0);
        for (const auto& r : relations) pre[r[1] - 1] |= 1 << (r[0] - 1);
        const int FULL = (1 << n) - 1;
        int mask = 0, semesters = 0;
        while (mask != FULL) {
            int taken = 0, room = k;
            for (int i = 0; i < n && room; ++i)
                if (!(mask >> i & 1) && (pre[i] & mask) == pre[i]) { taken |= 1 << i; --room; }
            mask |= taken;
            ++semesters;
        }
        return semesters;
    }
};

// ===== WRONG B: greedy, most transitive dependents first. The "smarter" greedy, still wrong.
// Ranking by how many courses a choice eventually unblocks is the heuristic people reach for after the
// label-order one fails. It survives WRONG A's separator and both samples, and still loses.
class SolutionWrongGreedyDeps {
public:
    int minNumberOfSemesters(int n, vector<vector<int>>& relations, int k) {
        vector<int> pre(n, 0);
        vector<vector<int>> adj(n);
        for (const auto& r : relations) {
            pre[r[1] - 1] |= 1 << (r[0] - 1);
            adj[r[0] - 1].push_back(r[1] - 1);
        }
        vector<int> deps(n, 0);
        for (int s = 0; s < n; ++s) {                 // transitive descendant count
            vector<char> seen(n, 0);
            vector<int> st{s};
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                for (int v : adj[u]) if (!seen[v]) { seen[v] = 1; st.push_back(v); }
            }
            deps[s] = count(seen.begin(), seen.end(), 1);
        }
        const int FULL = (1 << n) - 1;
        int mask = 0, semesters = 0;
        while (mask != FULL) {
            vector<int> avail;
            for (int i = 0; i < n; ++i)
                if (!(mask >> i & 1) && (pre[i] & mask) == pre[i]) avail.push_back(i);
            sort(avail.begin(), avail.end(), [&](int a, int b) {
                if (deps[a] != deps[b]) return deps[a] > deps[b];
                return a < b;
            });
            for (int i = 0; i < (int)avail.size() && i < k; ++i) mask |= 1 << avail[i];
            ++semesters;
        }
        return semesters;
    }
};

#ifndef LEETCODE_SUBMIT
static int solve(int n, vector<vector<int>> rel, int k) {
    return Solution().minNumberOfSemesters(n, rel, k);
}

int main() {
    // Sample 1: {2,3} then {1} then {4}.
    assert(solve(4, {{2,1},{3,1},{1,4}}, 2) == 3);
    // Sample 2: {2,3} then {4} then {1} then {5}.
    assert(solve(5, {{2,1},{3,1},{4,1},{1,5}}, 2) == 4);

    // No relations at all: pure ceil(n/k).
    assert(solve(1, {}, 1) == 1);
    assert(solve(15, {}, 15) == 1);
    assert(solve(15, {}, 4) == 4);      // ceil(15/4)
    assert(solve(15, {}, 1) == 15);
    // A single chain: every course must be its own semester regardless of k.
    assert(solve(5, {{1,2},{2,3},{3,4},{4,5}}, 5) == 5);
    // A star: one root unlocking everything, k large enough to take the rest at once.
    assert(solve(5, {{1,2},{1,3},{1,4},{1,5}}, 4) == 2);
    assert(solve(5, {{1,2},{1,3},{1,4},{1,5}}, 2) == 3);   // root, then 2, then 2

    // Separator for WRONG A (lowest-label greedy), the smallest one by exhaustive search over all
    // DAGs on n <= 4. n = 4, k = 2, only relation 3 -> 4. The optimum pairs the bottleneck course 3
    // with any other in semester 1, then finishes: {1,3} then {2,4}, so 2 semesters. Label order takes
    // {1,2} first, leaving 3 alone in semester 2 and 4 alone in semester 3.
    {
        vector<vector<int>> rel{{3,4}};
        assert(Solution().minNumberOfSemesters(4, rel, 2) == 2);
        assert(SolutionMemo().minNumberOfSemesters(4, rel, 2) == 2);
        assert(SolutionWrongGreedyLabel().minNumberOfSemesters(4, rel, 2) == 3);
        // It really does pass both official samples.
        vector<vector<int>> s1{{2,1},{3,1},{1,4}}, s2{{2,1},{3,1},{4,1},{1,5}};
        assert(SolutionWrongGreedyLabel().minNumberOfSemesters(4, s1, 2) == 3);
        assert(SolutionWrongGreedyLabel().minNumberOfSemesters(5, s2, 2) == 4);
        // The dependents-ranked greedy survives this one, which is why it needs its own separator.
        assert(SolutionWrongGreedyDeps().minNumberOfSemesters(4, rel, 2) == 2);
    }

    // Separator for WRONG B (most-dependents greedy), smallest by exhaustive search over all DAGs on
    // n <= 6. n = 6, k = 2, relations 1->2, 1->6, 3->5, 4->5, 5->6.
    // Optimum, 3 semesters: {3,4} (both prerequisites of 5), then {1,5}, then {2,6}.
    // The greedy scores transitive dependents 1:2, 3:2, 4:2, 5:1, 2:0, 6:0, so it takes {1,3} first
    // (tie broken by label), then {4,2}, then 5 alone, then 6 alone: 4 semesters. Splitting the pair
    // 3 and 4 is what costs it, and no per-course score can see that they are only useful together.
    {
        vector<vector<int>> rel{{1,2},{1,6},{3,5},{4,5},{5,6}};
        assert(Solution().minNumberOfSemesters(6, rel, 2) == 3);
        assert(SolutionMemo().minNumberOfSemesters(6, rel, 2) == 3);
        assert(SolutionWrongGreedyDeps().minNumberOfSemesters(6, rel, 2) == 4);
        vector<vector<int>> s1{{2,1},{3,1},{1,4}}, s2{{2,1},{3,1},{4,1},{1,5}};
        assert(SolutionWrongGreedyDeps().minNumberOfSemesters(4, s1, 2) == 3);
        assert(SolutionWrongGreedyDeps().minNumberOfSemesters(5, s2, 2) == 4);
    }

    // Randomized agreement between the bottom-up table and the top-down memo, plus two invariants that
    // must hold for any valid answer: at least ceil(n/k) semesters, and at least the longest chain.
    {
        mt19937 rng(1494);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + rng() % 8;
            int k = 1 + rng() % n;
            vector<vector<int>> rel;
            for (int a = 1; a <= n; ++a)
                for (int b = a + 1; b <= n; ++b)          // a < b keeps the graph acyclic
                    if (rng() % 4 == 0) rel.push_back({a, b});
            int got = Solution().minNumberOfSemesters(n, rel, k);
            assert(got == SolutionMemo().minNumberOfSemesters(n, rel, k));
            assert(got >= (n + k - 1) / k);
            // longest path in the DAG, measured in nodes
            vector<int> depth(n + 1, 1);
            for (int b = 1; b <= n; ++b)
                for (const auto& r : rel)
                    if (r[1] == b) depth[b] = max(depth[b], depth[r[0]] + 1);
            assert(got >= *max_element(depth.begin() + 1, depth.end()));
            // A greedy answer can never beat the optimum, only tie or lose.
            assert(SolutionWrongGreedyLabel().minNumberOfSemesters(n, rel, k) >= got);
            assert(SolutionWrongGreedyDeps().minNumberOfSemesters(n, rel, k) >= got);
        }
    }

    // Stress at the stated limit: n = 15 with no relations, which is the worst case for the submask
    // enumeration (avail is the full complement of every mask, so the transition count is 3^15).
    {
        for (int k = 1; k <= 15; ++k)
            assert(solve(15, {}, k) == (15 + k - 1) / k);
    }
    // n = 15 with a dense random DAG at the relations limit shape, k = 3.
    {
        vector<vector<int>> rel;
        mt19937 rng(3);
        for (int a = 1; a <= 15; ++a)
            for (int b = a + 1; b <= 15; ++b)
                if (rng() % 3 == 0) rel.push_back({a, b});
        int got = solve(15, rel, 3);
        assert(got >= 5);                                  // ceil(15/3)
        assert(got == SolutionMemo().minNumberOfSemesters(15, rel, 3));
    }

    puts("parallel-courses-ii: ok");
}
#endif
