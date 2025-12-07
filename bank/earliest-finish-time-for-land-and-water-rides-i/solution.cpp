// earliest-finish-time-for-land-and-water-rides-i | LC 3633 | Easy
// https://leetcode.com/problems/earliest-finish-time-for-land-and-water-rides-i/
// Approaches: 1) all pairs, both orders O(n*m)  2) greedy on the earliest first finish O(n+m)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: greedy. Time O(n + m), Space O(1). PRIMARY.
// For a fixed order (say land then water) the finish is max(landFinish, waterStart[j]) + waterDur[j].
// That is non-decreasing in landFinish, so only the SMALLEST achievable land finish can matter;
// which land ride produced it is irrelevant. So: best land finish = min(landStart[i] + landDur[i]),
// then sweep the water rides once. Repeat with the roles swapped and take the min of the two orders.
// n, m <= 100 so O(n*m) also passes, but this is the argument worth remembering.
class Solution {
public:
    int earliestFinishTime(vector<int>& landStartTime, vector<int>& landDuration,
                           vector<int>& waterStartTime, vector<int>& waterDuration) {
        return min(best(landStartTime, landDuration, waterStartTime, waterDuration),
                   best(waterStartTime, waterDuration, landStartTime, landDuration));
    }
private:
    // first category ridden first, then the second
    static int best(const vector<int>& aStart, const vector<int>& aDur,
                    const vector<int>& bStart, const vector<int>& bDur) {
        int firstFinish = INT_MAX;
        for (size_t i = 0; i < aStart.size(); ++i) firstFinish = min(firstFinish, aStart[i] + aDur[i]);
        int ans = INT_MAX;
        for (size_t j = 0; j < bStart.size(); ++j)
            ans = min(ans, max(firstFinish, bStart[j]) + bDur[j]);
        return ans;
    }
};

// ===== Approach 1: every (land, water) pair in both orders. Time O(n*m), Space O(1).
// The hint literally says "use brute force"; it is fine at n, m <= 100.
class SolutionBrute {
public:
    int earliestFinishTime(vector<int>& landStartTime, vector<int>& landDuration,
                           vector<int>& waterStartTime, vector<int>& waterDuration) {
        int ans = INT_MAX;
        for (size_t i = 0; i < landStartTime.size(); ++i)
            for (size_t j = 0; j < waterStartTime.size(); ++j) {
                int lf = landStartTime[i] + landDuration[i];           // land first
                ans = min(ans, max(lf, waterStartTime[j]) + waterDuration[j]);
                int wf = waterStartTime[j] + waterDuration[j];         // water first
                ans = min(ans, max(wf, landStartTime[i]) + landDuration[i]);
            }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> ls, vector<int> ld, vector<int> ws, vector<int> wd, int want) {
    assert(Solution().earliestFinishTime(ls, ld, ws, wd) == want);
    assert(SolutionBrute().earliestFinishTime(ls, ld, ws, wd) == want);
}
int main() {
    check({2, 8}, {4, 1}, {6}, {3}, 9);        // sample 1: land 0 then water 0
    check({5}, {3}, {1}, {10}, 14);            // sample 2: water first wins
    check({1}, {1}, {1}, {1}, 3);              // n = m = 1 at the lower limit, no waiting
    check({1}, {1000}, {1}, {1000}, 2001);     // max durations, back to back
    check({1000}, {1}, {1000}, {1}, 1002);     // both open late, the second waits on nothing
    check({1, 1, 1}, {5, 5, 5}, {100}, {1}, 101);   // duplicate land rides, water gate dominates
    check({10}, {1}, {1, 2, 3}, {1, 1, 1}, 11);     // water first fills the wait for the late land ride

    mt19937 rng(5);                            // greedy must match brute across random inputs
    for (int t = 0; t < 5000; ++t) {
        int n = 1 + (int)(rng() % 5), m = 1 + (int)(rng() % 5);
        vector<int> ls(n), ld(n), ws(m), wd(m);
        for (int i = 0; i < n; ++i) { ls[i] = 1 + rng() % 20; ld[i] = 1 + rng() % 20; }
        for (int j = 0; j < m; ++j) { ws[j] = 1 + rng() % 20; wd[j] = 1 + rng() % 20; }
        assert(Solution().earliestFinishTime(ls, ld, ws, wd) ==
               SolutionBrute().earliestFinishTime(ls, ld, ws, wd));
    }

    {                                          // n = m = 100 at the stated limit, values at 1000
        vector<int> ls(100), ld(100), ws(100), wd(100);
        for (int i = 0; i < 100; ++i) { ls[i] = 1000 - i; ld[i] = 1000; ws[i] = 1 + i; wd[i] = 1000; }
        assert(Solution().earliestFinishTime(ls, ld, ws, wd) ==
               SolutionBrute().earliestFinishTime(ls, ld, ws, wd));
    }
    puts("earliest-finish-time-for-land-and-water-rides-i: ok");
}
#endif
