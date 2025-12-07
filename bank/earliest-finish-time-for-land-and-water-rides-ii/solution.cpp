// earliest-finish-time-for-land-and-water-rides-ii | LC 3635 | Medium | https://leetcode.com/problems/earliest-finish-time-for-land-and-water-rides-ii/
// Approaches: 1) O(n*m) all pairs (version I, too slow here)
//             2) sort + prefix/suffix minima + binary search, O((n+m) log)
//             3) only the earliest first-ride finish matters, O(n+m)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: pick the earliest possible first finish, then scan. Time O(n+m), Space O(1). PRIMARY.
// Fix the order, say land then water. If the land ride finishes at t, the best total is
//     g(t) = min_j ( max(t, waterStart[j]) + waterDuration[j] ).
// g is non-decreasing in t (every term is), so the only land ride worth taking first is the
// one with the smallest finish time, t = min_i (landStart[i] + landDuration[i]). No pairing,
// no sorting, no binary search: one min, one scan, then the same thing with the roles swapped.
class Solution {
    // best finish if the first ride ends at t and the second comes from (start, dur)
    static int best(int t, const vector<int>& start, const vector<int>& dur) {
        int res = INT_MAX;
        for (size_t j = 0; j < start.size(); ++j)
            res = min(res, max(t, start[j]) + dur[j]);
        return res;
    }
public:
    int earliestFinishTime(vector<int>& landStartTime, vector<int>& landDuration,
                           vector<int>& waterStartTime, vector<int>& waterDuration) {
        int landFirst = INT_MAX, waterFirst = INT_MAX;
        for (size_t i = 0; i < landStartTime.size(); ++i)
            landFirst = min(landFirst, landStartTime[i] + landDuration[i]);
        for (size_t j = 0; j < waterStartTime.size(); ++j)
            waterFirst = min(waterFirst, waterStartTime[j] + waterDuration[j]);
        return min(best(landFirst, waterStartTime, waterDuration),
                   best(waterFirst, landStartTime, landDuration));
    }
};

// ===== Approach 2: sort the second category, prefix/suffix minima, binary search. O((n+m) log(n+m)).
// The editorial route, and the one to reach for if g were not monotone. For a first finish t,
// split the second category at t: rides already open (start <= t) contribute t + min duration
// among them (prefix min over the sorted-by-start order), rides not yet open contribute
// min(start + duration) among them (suffix min). Kept because it is the general technique.
class SolutionBinarySearch {
    static int best(int t, vector<pair<int,int>>& rides, vector<int>& prefMinDur, vector<int>& sufMinFinish) {
        // rides sorted by start; prefMinDur[i] = min duration over rides[0..i-1];
        // sufMinFinish[i] = min(start+dur) over rides[i..end]
        int m = rides.size();
        int lo = 0, hi = m;                       // first index with start > t
        while (lo < hi) { int mid = (lo + hi) / 2; if (rides[mid].first <= t) lo = mid + 1; else hi = mid; }
        int res = INT_MAX;
        if (lo > 0 && prefMinDur[lo] != INT_MAX)  res = min(res, t + prefMinDur[lo]);
        if (lo < m)                               res = min(res, sufMinFinish[lo]);
        return res;
    }
    static void build(const vector<int>& start, const vector<int>& dur,
                      vector<pair<int,int>>& rides, vector<int>& prefMinDur, vector<int>& sufMinFinish) {
        int m = start.size();
        rides.resize(m);
        for (int i = 0; i < m; ++i) rides[i] = {start[i], dur[i]};
        sort(rides.begin(), rides.end());
        prefMinDur.assign(m + 1, INT_MAX);
        for (int i = 0; i < m; ++i) prefMinDur[i + 1] = min(prefMinDur[i], rides[i].second);
        sufMinFinish.assign(m + 1, INT_MAX);
        for (int i = m - 1; i >= 0; --i) sufMinFinish[i] = min(sufMinFinish[i + 1], rides[i].first + rides[i].second);
    }
public:
    int earliestFinishTime(vector<int>& landStartTime, vector<int>& landDuration,
                           vector<int>& waterStartTime, vector<int>& waterDuration) {
        vector<pair<int,int>> land, water;
        vector<int> lPre, lSuf, wPre, wSuf;
        build(landStartTime, landDuration, land, lPre, lSuf);
        build(waterStartTime, waterDuration, water, wPre, wSuf);
        int ans = INT_MAX;
        for (size_t i = 0; i < landStartTime.size(); ++i)
            ans = min(ans, best(landStartTime[i] + landDuration[i], water, wPre, wSuf));
        for (size_t j = 0; j < waterStartTime.size(); ++j)
            ans = min(ans, best(waterStartTime[j] + waterDuration[j], land, lPre, lSuf));
        return ans;
    }
};

// ===== Approach 1: every ordered pair. Time O(n*m), Space O(1). This is version I of the problem.
class SolutionBrute {
public:
    int earliestFinishTime(vector<int>& landStartTime, vector<int>& landDuration,
                           vector<int>& waterStartTime, vector<int>& waterDuration) {
        int ans = INT_MAX;
        for (size_t i = 0; i < landStartTime.size(); ++i)
            for (size_t j = 0; j < waterStartTime.size(); ++j) {
                int t1 = landStartTime[i] + landDuration[i];
                ans = min(ans, max(t1, waterStartTime[j]) + waterDuration[j]);
                int t2 = waterStartTime[j] + waterDuration[j];
                ans = min(ans, max(t2, landStartTime[i]) + landDuration[i]);
            }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> ls, vector<int> ld, vector<int> ws, vector<int> wd, int want) {
    assert(Solution().earliestFinishTime(ls, ld, ws, wd) == want);
    assert(SolutionBinarySearch().earliestFinishTime(ls, ld, ws, wd) == want);
    assert(SolutionBrute().earliestFinishTime(ls, ld, ws, wd) == want);
}

int main() {
    check({2,8}, {4,1}, {6}, {3}, 9);            // sample 1
    check({5}, {3}, {1}, {10}, 14);              // sample 2
    // n == m == 1, second ride already open: no waiting in either order
    check({1}, {1}, {1}, {1}, 3);
    // the second ride opens long after the first finishes, so the wait dominates
    check({1}, {1}, {100000}, {1}, 100001);
    // the cheapest land ride to do first is not the one that opens first
    check({1, 50}, {100, 1}, {40}, {2}, 51);     // land 1 ends at 51, water opened at 40 -> 53;
                                                 // land 1 first then water: 51+2 = 53; water first
                                                 // ends 42, then land 1 opens at 50 -> 51. answer 51
    // ties everywhere
    check({7,7,7}, {2,2,2}, {7,7}, {2,2}, 11);
    // both at the value limit
    check({100000}, {100000}, {100000}, {100000}, 300000);
    // randomized cross-check of all three against each other
    { mt19937 rng(3635);
      for (int trial = 0; trial < 400; ++trial) {
          int n = 1 + rng() % 6, m = 1 + rng() % 6;
          vector<int> ls(n), ld(n), ws(m), wd(m);
          for (int i = 0; i < n; ++i) { ls[i] = 1 + rng() % 20; ld[i] = 1 + rng() % 20; }
          for (int j = 0; j < m; ++j) { ws[j] = 1 + rng() % 20; wd[j] = 1 + rng() % 20; }
          int a = Solution().earliestFinishTime(ls, ld, ws, wd);
          int b = SolutionBinarySearch().earliestFinishTime(ls, ld, ws, wd);
          int c = SolutionBrute().earliestFinishTime(ls, ld, ws, wd);
          assert(a == c && b == c);
      } }
    // n and m at the stated limit: the O(n*m) version would be 2.5e9 pairs, so only the
    // two fast ones run here.
    { int n = 50000, m = 50000;
      vector<int> ls(n), ld(n), ws(m), wd(m);
      mt19937 rng(1);
      for (int i = 0; i < n; ++i) { ls[i] = 1 + rng() % 100000; ld[i] = 1 + rng() % 100000; }
      for (int j = 0; j < m; ++j) { ws[j] = 1 + rng() % 100000; wd[j] = 1 + rng() % 100000; }
      assert(Solution().earliestFinishTime(ls, ld, ws, wd)
             == SolutionBinarySearch().earliestFinishTime(ls, ld, ws, wd)); }
    puts("earliest-finish-time-for-land-and-water-rides-ii: ok");
}
#endif
