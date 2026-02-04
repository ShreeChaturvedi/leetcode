// minimum-cost-to-cut-a-stick | LC 1547 | Hard | https://leetcode.com/problems/minimum-cost-to-cut-a-stick/
// Approaches: 1) bottom-up interval DP over the sorted cut positions  <- primary
//             2) the same recurrence top-down with memo (how you actually derive it)
//             3) brute force over all orderings of the cuts, the test oracle
//
// n is up to 1e6 but cuts.length is at most 100, so the DP is indexed by CUT POSITIONS, never by
// stick coordinates. That is the whole trick: a state space of 1e6 x 1e6 is impossible, a state space
// of 102 x 102 is nothing. This is matrix-chain / burst-balloons in a different costume.
//
// Setup: sort the cuts and pad with the two ends, points = [0, c1, ..., cm, n]. A subproblem is
// "the piece running from points[i] to points[j], with every cut strictly between them still to be
// made". Whichever of those interior cuts you do FIRST is made on the whole piece, so it costs
// points[j] - points[i] no matter which one it is, and it splits the piece into two independent
// subproblems. Hence
//     dp[i][j] = (points[j] - points[i]) + min over i < k < j of dp[i][k] + dp[k][j]
// with dp[i][i+1] = 0 (no interior cuts left, nothing to pay). Answer is dp[0][m+1].
//
// Cost bound: every cut costs at most n = 1e6 and there are at most 100 cuts, so the total is under
// 1e8 and int is fine everywhere. No overflow here despite the size of n.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: bottom-up interval DP, filled by increasing gap. Time O(m^3), Space O(m^2). PRIMARY.
// m <= 102 after padding, so ~1e6 inner steps.
class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        vector<int> p = cuts;
        p.push_back(0);
        p.push_back(n);
        sort(p.begin(), p.end());
        int m = p.size();
        vector<vector<int>> dp(m, vector<int>(m, 0));       // dp[i][j] = cost to fully cut piece (p[i], p[j])
        for (int gap = 2; gap < m; ++gap) {                 // gap 1 means no interior cut: cost 0
            for (int i = 0; i + gap < m; ++i) {
                int j = i + gap, best = INT_MAX;
                for (int k = i + 1; k < j; ++k)
                    best = min(best, dp[i][k] + dp[k][j]);  // k is the cut performed first
                dp[i][j] = best + (p[j] - p[i]);            // that first cut always costs the full piece
            }
        }
        return dp[0][m - 1];
    }
};

// ===== Approach 2: top-down memo on the same recurrence. Time O(m^3), Space O(m^2).
// Kept because the recursion is where the insight lives: "pick the first cut, pay the whole piece,
// recurse on both halves". The bottom-up loop is that statement with the order of evaluation made
// explicit, and the only thing you must get right there is that shorter gaps are filled first.
class SolutionMemo {
public:
    int minCost(int n, vector<int>& cuts) {
        p_ = cuts;
        p_.push_back(0);
        p_.push_back(n);
        sort(p_.begin(), p_.end());
        int m = p_.size();
        memo_.assign(m, vector<int>(m, -1));
        return solve(0, m - 1);
    }
private:
    vector<int> p_;
    vector<vector<int>> memo_;
    int solve(int i, int j) {
        if (j - i < 2) return 0;                            // no cut strictly inside
        int& c = memo_[i][j];
        if (c >= 0) return c;
        int best = INT_MAX;
        for (int k = i + 1; k < j; ++k) best = min(best, solve(i, k) + solve(k, j));
        return c = best + (p_[j] - p_[i]);
    }
};

// ===== Approach 3: try every order the cuts could be performed in. Time O(m! * m), Space O(m).
// Literally the statement ("you can change the order of the cuts as you wish"). 100! orderings, so
// it is only an oracle, but it is the thing the DP has to agree with. It also kills the tempting
// greedies: neither "always cut nearest the middle" nor "always cut the current largest piece" is
// optimal, and the randomized test below would catch either.
class SolutionBrute {
public:
    int minCost(int n, vector<int>& cuts) {
        vector<int> order = cuts;
        sort(order.begin(), order.end());
        int best = INT_MAX;
        do {
            set<int> made{0, n};
            int total = 0;
            for (int c : order) {
                auto hi = made.upper_bound(c);              // first boundary strictly right of c
                auto lo = prev(hi);                         // boundary immediately left of c
                total += *hi - *lo;                         // cost is the length of the piece being cut
                made.insert(c);
            }
            best = min(best, total);
        } while (next_permutation(order.begin(), order.end()));
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, vector<int> cuts, int want) {
    vector<int> a = cuts, b = cuts, c = cuts;
    assert(Solution().minCost(n, a) == want);
    assert(SolutionMemo().minCost(n, b) == want);
    assert(SolutionBrute().minCost(n, c) == want);
}

int main() {
    check(7, {1,3,4,5}, 16);                 // sample 1: the in-order cost is 20, reordering gets 16
    check(9, {5,6,1,4,2}, 22);               // sample 2
    check(2, {1}, 2);                        // smallest legal input: one cut on a length-2 stick
    check(5, {2}, 5);                        // a single cut always costs exactly n, order is irrelevant
    check(10, {5}, 10);
    check(4, {1,2,3}, 8);                    // dense cuts: cut the middle first (4), then 2 + 2
    check(1000000, {1}, 1000000);            // n at its upper bound, one cut
    check(1000000, {1, 999999}, 1999999);    // both cuts near the ends: 1e6 then 999999

    {   // cuts given unsorted and clustered at one end: the DP must sort before indexing
        check(20, {17,3,19,1,18}, 45);
    }
    {   // randomized agreement with the exhaustive-ordering oracle. Up to 7 cuts = 5040 orderings.
        mt19937 rng(1547);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 2 + (int)(rng() % 40);
            int m = 1 + (int)(rng() % min(n - 1, 7));
            vector<int> pool(n - 1);
            iota(pool.begin(), pool.end(), 1);
            shuffle(pool.begin(), pool.end(), rng);
            vector<int> cuts(pool.begin(), pool.begin() + m);
            vector<int> a = cuts, b = cuts, c = cuts;
            int want = SolutionBrute().minCost(n, c);
            assert(Solution().minCost(n, a) == want);
            assert(SolutionMemo().minCost(n, b) == want);
        }
    }
    {   // stress at both stated limits: n = 1e6 with the maximum 100 cuts. O(102^3) must be instant,
        // and the answer must stay well inside int (upper bound 100 * 1e6 = 1e8).
        int n = 1000000;
        vector<int> cuts;
        for (int i = 1; i <= 100; ++i) cuts.push_back(i * 9901);   // spread across the stick, all distinct
        vector<int> a = cuts, b = cuts;
        int got = Solution().minCost(n, a);
        assert(got == SolutionMemo().minCost(n, b));
        assert(got > 0 && got < 100000000);
        // adjacent cuts at the far end, the case where a naive "cut in the middle" greedy is worst
        vector<int> tail;
        for (int i = 0; i < 100; ++i) tail.push_back(n - 1 - i);
        vector<int> t1 = tail, t2 = tail;
        assert(Solution().minCost(n, t1) == SolutionMemo().minCost(n, t2));
    }
    puts("minimum-cost-to-cut-a-stick: ok");
}
#endif
