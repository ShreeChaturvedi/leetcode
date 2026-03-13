// allocate-mailboxes | LC 1478 | Hard | https://leetcode.com/problems/allocate-mailboxes/
// Place k mailboxes on a line, minimize the total distance from each house to its nearest mailbox.
// Approaches: 1) enumerate every k-subset of house positions as mailbox sites, C(n,k), for the derivation
//             2) sort, precompute the 1-mailbox cost of every interval, partition-DP over it  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: interval cost table + partition DP. Time O(k*n^2), Space O(n^2). PRIMARY.
// Three separate claims stack up, and each one has to be argued or the DP is unjustified:
//
//  (a) The houses can be sorted. Nothing in the problem depends on input order.
//
//  (b) Each mailbox serves a CONTIGUOUS block of sorted houses. With mailbox positions
//      m_1 <= ... <= m_k, "nearest mailbox" partitions the line into intervals (the Voronoi cells of
//      points on a line ARE intervals), so the houses each mailbox serves are contiguous. This is what
//      turns the problem into "cut the sorted array into k pieces" and it is the step a greedy
//      solution silently assumes without earning.
//
//  (c) One mailbox for houses i..j costs sum |h[t] - median|, and that equals
//      (h[j]-h[i]) + (h[j-1]-h[i+1]) + ... -- pair the outermost two, then the next two in. Any
//      mailbox between a pair costs exactly their gap, so the sum of gaps is a lower bound and the
//      median achieves every pair simultaneously.
//      The MEAN is the classic wrong answer here; it minimizes squared distance, not distance.
//      houses = [1,2,100], k = 1: the median gives 99, the mean (34.33) gives 131.33.
//      Note that the sample's answer places mailboxes at 3 and 9, not on houses, which is fine --
//      the median is optimal but not uniquely so, and only the cost matters.
//
// Then dp[t][j] = cheapest way to cover the first j sorted houses with t mailboxes,
//     dp[t][j] = min over i < j of dp[t-1][i] + cost[i][j-1].
// n <= 100 and k <= n, so O(k*n^2) = 10^6.
class Solution {
public:
    int minDistance(vector<int>& houses, int k) {
        vector<int> h(houses);
        sort(h.begin(), h.end());
        int n = (int)h.size();

        // cost[i][j] = total distance for houses i..j served by one mailbox at their median
        vector<vector<int>> cost(n, vector<int>(n, 0));
        for (int len = 2; len <= n; ++len)
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;
                cost[i][j] = cost[i + 1][j - 1] + h[j] - h[i];   // peel the outermost pair
            }

        const int INF = INT_MAX / 2;
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, INF));
        dp[0][0] = 0;
        for (int t = 1; t <= k; ++t)
            for (int j = t; j <= n; ++j)                          // need >= t houses for t mailboxes
                for (int i = t - 1; i < j; ++i)
                    if (dp[t - 1][i] < INF)
                        dp[t][j] = min(dp[t][j], dp[t - 1][i] + cost[i][j - 1]);
        return dp[k][n];
    }
};

// ===== Approach 1: enumerate k-subsets of house positions. Time O(C(n,k)*n*k), Space O(n).
// Kept for the derivation, and it is genuinely independent of the DP: it assumes neither contiguity
// nor the median, only the (standard) fact that some optimum puts every mailbox on a house. Each
// house is assigned to its nearest chosen site by brute force. Exponential, so small inputs only.
class SolutionBrute {
public:
    int minDistance(vector<int>& houses, int k) {
        int n = (int)houses.size();
        int best = INT_MAX;
        vector<int> pick;
        function<void(int)> rec = [&](int start) {
            if ((int)pick.size() == k) {
                int total = 0;
                for (int hp : houses) {
                    int d = INT_MAX;
                    for (int idx : pick) d = min(d, abs(hp - houses[idx]));
                    total += d;
                }
                best = min(best, total);
                return;
            }
            for (int i = start; i < n; ++i) { pick.push_back(i); rec(i + 1); pick.pop_back(); }
        };
        rec(0);
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> h{1, 4, 8, 10, 20};
        assert(Solution().minDistance(h, 3) == 5);
        assert(SolutionBrute().minDistance(h, 3) == 5);
    }
    {   // sample 2
        vector<int> h{2, 3, 5, 12, 18};
        assert(Solution().minDistance(h, 2) == 9);
        assert(SolutionBrute().minDistance(h, 2) == 9);
    }
    {   // SEPARATING CASE, median vs mean. The mean of [1,2,100] is 34.33 and costs 131.33;
        // the median is 2 and costs 99.
        vector<int> h{1, 2, 100};
        assert(Solution().minDistance(h, 1) == 99);
        assert(SolutionBrute().minDistance(h, 1) == 99);
    }
    {   // even count, so the median is any point in the middle gap and the cost is the gap sum
        vector<int> h{1, 3, 6, 10};
        assert(Solution().minDistance(h, 1) == (10 - 1) + (6 - 3));   // 9 + 3 = 12
    }
    {   // k == n: one mailbox per house, zero cost. Also k == 1 with n == 1.
        vector<int> h{5, 1, 9, 3};
        assert(Solution().minDistance(h, 4) == 0);
        vector<int> one{7};
        assert(Solution().minDistance(one, 1) == 0);
    }
    {   // input arrives unsorted; the answer must not depend on order
        vector<int> a{20, 1, 10, 4, 8};
        assert(Solution().minDistance(a, 3) == 5);
    }
    {   // clustered: two tight clusters far apart, k = 2 should cost only the within-cluster spread
        vector<int> h{1, 2, 3, 9000, 9001, 9002};
        assert(Solution().minDistance(h, 2) == 2 + 2);
        // and a greedy that puts both mailboxes in the same cluster would be far worse
        assert(Solution().minDistance(h, 1) == (9002 - 1) + (9001 - 2) + (9000 - 3));
    }
    {   // randomized agreement with the subset brute force on small inputs
        mt19937 rng(11);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 9);
            set<int> s;
            while ((int)s.size() < n) s.insert(1 + (int)(rng() % 60));   // houses are unique
            vector<int> h(s.begin(), s.end());
            shuffle(h.begin(), h.end(), rng);
            int k = 1 + (int)(rng() % n);
            vector<int> a = h, b = h;
            assert(Solution().minDistance(a, k) == SolutionBrute().minDistance(b, k));
        }
    }
    {   // stress at the stated limits: n = 100 houses, k = 1 and k = 50, positions up to 10^4.
        // O(k*n^2) is 5*10^5 here; anything exponential would not return.
        vector<int> h;
        for (int i = 0; i < 100; ++i) h.push_back(1 + i * 100);        // 1, 101, ..., 9901
        long long expect1 = 0;                                          // k = 1, sum of paired gaps
        for (int i = 0, j = 99; i < j; ++i, --j) expect1 += h[j] - h[i];
        assert(Solution().minDistance(h, 1) == (int)expect1);
        assert(Solution().minDistance(h, 100) == 0);
        // k = 50 on 100 evenly spaced houses: pair them up, each pair costs one gap of 100
        assert(Solution().minDistance(h, 50) == 50 * 100);
    }
    puts("allocate-mailboxes: ok");
}
#endif
