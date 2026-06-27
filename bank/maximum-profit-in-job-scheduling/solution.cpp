// maximum-profit-in-job-scheduling | LC 1235 | Hard | https://leetcode.com/problems/maximum-profit-in-job-scheduling/
// Approaches: 1) weighted interval scheduling: sort by end, binary search the last compatible job O(n log n) <- primary
// Constraints: n <= 5e4, 1 <= start < end <= 1e9, 1 <= profit <= 1e4. A job ending at X and one starting
// at X do NOT overlap. Max total profit 5e4 * 1e4 = 5e8, which still fits in int.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: weighted interval scheduling. Time O(n log n), Space O(n). PRIMARY.
// This is not activity selection: with profits attached, no greedy on count, profit, or length works
// (sample 2 kills greedy-by-profit). The DP is the classic one:
//   sort jobs by end time, then dp[i] = best profit using only the first i jobs
//   dp[i] = max( dp[i-1],                       skip job i-1
//                dp[j] + profit[i-1] )          take it, where j = number of jobs ending at or before its start
// Sorting by END is what makes dp monotone non-decreasing, so "the best over all earlier jobs" is a
// single cell dp[j] rather than a max over a prefix. j comes from upper_bound over the end times:
// upper_bound(start) counts ends <= start, and <= is right because ending exactly at start is legal.
// (lower_bound here would demand end < start and already breaks on sample 1, which answers 70 not 120.)
class Solution {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return endTime[a] < endTime[b]; });

        vector<int> ends(n);
        for (int i = 0; i < n; ++i) ends[i] = endTime[idx[i]];

        vector<int> dp(n + 1, 0);                      // dp[0] = 0, take nothing
        for (int i = 1; i <= n; ++i) {
            int job = idx[i - 1];
            // last position whose end <= this job's start; ends is sorted, so this is a plain upper_bound
            int j = upper_bound(ends.begin(), ends.begin() + (i - 1), startTime[job]) - ends.begin();
            dp[i] = max(dp[i - 1], dp[j] + profit[job]);
        }
        return dp[n];
    }
};

// ===== Approach 2: sweep by start time with a heap of finished jobs. Time O(n log n), Space O(n).
// Same recurrence read the other way. Process jobs in start order and keep a min-heap of
// (endTime, profitThroughThatJob). Before handling a job starting at s, pop everything that has already
// finished (end <= s) into a running `best`, which is the max profit achievable using only jobs that
// end by s. Then this job is worth best + profit. `cur` tracks the global answer. No binary search and
// no separate dp array, and it is the version to write when the ends are streamed rather than known.
class SolutionHeap {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return startTime[a] < startTime[b]; });

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> done;  // (end, profit up to it)
        int best = 0, cur = 0;
        for (int k = 0; k < n; ++k) {
            int job = idx[k];
            while (!done.empty() && done.top().first <= startTime[job]) {
                best = max(best, done.top().second);
                done.pop();
            }
            cur = max(cur, best + profit[job]);
            done.push({endTime[job], best + profit[job]});
        }
        return cur;
    }
};

// ===== Approach 3: O(n^2) DP over sorted jobs. Time O(n^2), Space O(n). The oracle.
// Identical recurrence with the binary search replaced by a linear scan, so it shares no index
// arithmetic with approach 1 and is a real cross-check on the random tests below.
class SolutionBrute {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();
        vector<array<int, 3>> jobs(n);
        for (int i = 0; i < n; ++i) jobs[i] = {endTime[i], startTime[i], profit[i]};
        sort(jobs.begin(), jobs.end());
        vector<int> dp(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int take = jobs[i - 1][2];
            for (int j = i - 1; j >= 1; --j)
                if (jobs[j - 1][0] <= jobs[i - 1][1]) { take += dp[j]; break; }
            dp[i] = max(dp[i - 1], take);
        }
        return dp[n];
    }
};

// ===== WRONG on purpose: greedy by profit, take a job if it fits.
// The instinct from "maximum profit" plus the fact that it is right for a few small cases. It is right
// on sample 1 (70 then 50 = 120) and wrong on sample 2, where taking the fat [3,10] job for 100 blocks
// the [4,6] + [6,9] pair worth 130. So the official samples already separate it, no extra case needed.
class SolutionGreedyWRONG {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return profit[a] > profit[b]; });
        vector<pair<int, int>> taken;
        int total = 0;
        for (int i : idx) {
            bool ok = true;
            for (auto& [s, e] : taken)
                if (startTime[i] < e && s < endTime[i]) { ok = false; break; }
            if (ok) { taken.push_back({startTime[i], endTime[i]}); total += profit[i]; }
        }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> s, vector<int> e, vector<int> p, int want) {
    assert(Solution().jobScheduling(s, e, p) == want);
    assert(SolutionHeap().jobScheduling(s, e, p) == want);
    assert(SolutionBrute().jobScheduling(s, e, p) == want);
}
int main() {
    check({1, 2, 3, 3}, {3, 4, 5, 6}, {50, 10, 40, 70}, 120);          // sample 1
    check({1, 2, 3, 4, 6}, {3, 5, 10, 6, 9}, {20, 20, 100, 70, 60}, 150);  // sample 2
    check({1, 1, 1}, {2, 3, 4}, {5, 6, 4}, 6);                         // sample 3, all overlap
    check({1}, {2}, {7}, 7);                                           // n = 1
    check({1, 3}, {3, 5}, {5, 5}, 10);                                 // touching at 3 is allowed, not an overlap
    check({1, 2}, {3, 4}, {5, 5}, 5);                                  // real overlap, only one survives
    check({1, 1, 1}, {5, 5, 5}, {1, 2, 3}, 3);                         // identical spans, pick the best profit
    check({1, 2, 3, 4}, {2, 3, 4, 5}, {1, 1, 1, 1}, 4);                // a chain, everything fits

    // greedy-by-profit: right on sample 1, wrong on sample 2. The samples separate it themselves.
    {
        vector<int> s{1, 2, 3, 3}, e{3, 4, 5, 6}, p{50, 10, 40, 70};
        assert(SolutionGreedyWRONG().jobScheduling(s, e, p) == 120);
    }
    {
        vector<int> s{1, 2, 3, 4, 6}, e{3, 5, 10, 6, 9}, p{20, 20, 100, 70, 60};
        assert(SolutionGreedyWRONG().jobScheduling(s, e, p) == 120);   // wrong, the answer is 150
    }

    {   // randomized agreement, with many ties on the end times to stress the upper_bound boundary
        mt19937 rng(20260727);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + (int)(rng() % 12);
            vector<int> s(n), e(n), p(n);
            for (int i = 0; i < n; ++i) {
                s[i] = 1 + (int)(rng() % 8);
                e[i] = s[i] + 1 + (int)(rng() % 5);
                p[i] = 1 + (int)(rng() % 20);
            }
            check(s, e, p, SolutionBrute().jobScheduling(s, e, p));
        }
    }
    {   // 5e4 jobs at the profit ceiling, all disjoint: answer 5e8, the largest value the judge can ask
        // for, and it still fits in a signed int. O(n^2) would be 2.5e9 steps, so only the fast two run.
        int n = 50000;
        vector<int> s(n), e(n), p(n, 10000);
        for (int i = 0; i < n; ++i) { s[i] = 2 * i + 1; e[i] = 2 * i + 2; }
        assert(Solution().jobScheduling(s, e, p) == 500000000);
        assert(SolutionHeap().jobScheduling(s, e, p) == 500000000);
    }
    {   // 5e4 jobs all covering [1, 1e9]: only one can be taken, and the heap must not degrade
        int n = 50000;
        vector<int> s(n, 1), e(n, 1000000000), p(n);
        for (int i = 0; i < n; ++i) p[i] = i + 1;
        assert(Solution().jobScheduling(s, e, p) == n);
        assert(SolutionHeap().jobScheduling(s, e, p) == n);
    }
    puts("maximum-profit-in-job-scheduling: ok");
}
#endif
