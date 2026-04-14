// the-earliest-moment-when-everyone-become-friends | LC 1101 | Medium | https://leetcode.com/problems/the-earliest-moment-when-everyone-become-friends/
// Approaches: 1) sort logs by timestamp + union-find, stop at 1 component O(m log m) <- primary
// 2) binary search the answer + connectivity check O(m log m log m)  3) WRONG: union-find without sorting
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort by timestamp, union in order, return the timestamp that drops the component
// count to 1. Time O(m log m + m a(n)), Space O(n + m). PRIMARY.
//
// The set of friendships in effect is monotone in time: it only ever grows, so connectivity is
// monotone too. That is exactly the structure union-find wants, and it is why no rebuild is ever
// needed. Process events oldest first and the first moment the whole group is one component is the
// answer.
//
// `comps` starts at n and drops by exactly 1 on every unite that does real work. A log whose two
// people are already acquainted (sample 1's 20190224 event) leaves it alone. Return as soon as it
// hits 1: that log's timestamp is the earliest moment, since before this event there were >= 2
// components and the answer is defined on the state AFTER the event fires.
//
// SORTING IS NOT OPTIONAL, and it is the whole trap. The constraints say timestamps are unique but
// never say logs arrives sorted. Both official examples happen to be given in increasing timestamp
// order, so an unsorted solution passes both. See approach 3.
//
// The comparator sorts on logs[i][0] only. Sorting the whole vector<int> lexicographically also works
// here (timestamps are unique, so ties never reach the later fields) and is what most people write.
//
// Ranges: 0 <= timestamp <= 10^9 fits in int, and no arithmetic is done on it. n <= 100, m <= 10^4,
// so the sort dominates and there is no performance subtlety.
class Solution {
public:
    int earliestAcq(vector<vector<int>>& logs, int n) {
        sort(logs.begin(), logs.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });
        vector<int> par(n), sz(n, 1);
        iota(par.begin(), par.end(), 0);
        auto find = [&](int x) {
            while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }    // path halving
            return x;
        };
        int comps = n;
        for (const vector<int>& e : logs) {
            int a = find(e[1]), b = find(e[2]);
            if (a == b) continue;                           // already acquainted, nothing changes
            if (sz[a] < sz[b]) swap(a, b);                  // union by size
            par[b] = a;
            sz[a] += sz[b];
            if (--comps == 1) return e[0];                  // this event is the earliest moment
        }
        return -1;                                          // some person is never reachable
    }
};

// ===== Approach 2: binary search the cutoff time, rebuild connectivity from scratch each probe. Time
// O(m log m + m log m a(n)), Space O(n + m). Kept because it is the answer to "what if you also had
// to answer 'were they all friends at time T' for many T", and because it makes the monotonicity
// explicit: connected(T) is false then true, never the other way round.
class SolutionBinarySearch {
public:
    int earliestAcq(vector<vector<int>>& logs, int n) {
        vector<int> times;
        for (const vector<int>& e : logs) times.push_back(e[0]);
        sort(times.begin(), times.end());
        times.erase(unique(times.begin(), times.end()), times.end());

        auto connectedBy = [&](int T) {
            vector<int> par(n);
            iota(par.begin(), par.end(), 0);
            function<int(int)> find = [&](int x) {
                while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
                return x;
            };
            int comps = n;
            for (const vector<int>& e : logs) {
                if (e[0] > T) continue;                     // this friendship has not happened yet
                int a = find(e[1]), b = find(e[2]);
                if (a == b) continue;
                par[b] = a;
                --comps;
            }
            return comps == 1;
        };

        int lo = 0, hi = (int)times.size() - 1, ans = -1;
        while (lo <= hi) {                                  // smallest index with connectedBy(times[i])
            int mid = lo + (hi - lo) / 2;
            if (connectedBy(times[mid])) { ans = times[mid]; hi = mid - 1; }
            else lo = mid + 1;
        }
        return ans;
    }
};

// ===== Approach 3: WRONG. Identical union-find, no sort. Both official examples list their logs in
// increasing timestamp order, so this returns the right answer on both and looks correct.
// It breaks the instant the input is shuffled: logs = [[3,0,1],[1,1,2]], n = 3 is fully connected only
// after both events, i.e. at t = 3, but this returns 1 because it reads the events in array order.
class SolutionWrongUnsorted {
public:
    int earliestAcq(vector<vector<int>>& logs, int n) {
        vector<int> par(n);
        iota(par.begin(), par.end(), 0);
        function<int(int)> find = [&](int x) {
            while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
            return x;
        };
        int comps = n;
        for (const vector<int>& e : logs) {
            int a = find(e[1]), b = find(e[2]);
            if (a == b) continue;
            par[b] = a;
            if (--comps == 1) return e[0];
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: for each candidate timestamp in increasing order, rebuild the graph from scratch and BFS.
// O(m^2), independent of the union-find machinery.
static int refBrute(vector<vector<int>> logs, int n) {
    vector<int> times;
    for (const vector<int>& e : logs) times.push_back(e[0]);
    sort(times.begin(), times.end());
    for (int T : times) {
        vector<vector<int>> adj(n);
        for (const vector<int>& e : logs)
            if (e[0] <= T) { adj[e[1]].push_back(e[2]); adj[e[2]].push_back(e[1]); }
        vector<char> seen(n, 0);
        vector<int> stk{0};
        seen[0] = 1;
        int cnt = 1;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            for (int v : adj[u])
                if (!seen[v]) { seen[v] = 1; ++cnt; stk.push_back(v); }
        }
        if (cnt == n) return T;
    }
    return -1;
}
static void check(vector<vector<int>> logs, int n, int want) {
    vector<vector<int>> a = logs, b = logs;
    assert(Solution().earliestAcq(a, n) == want);
    assert(SolutionBinarySearch().earliestAcq(b, n) == want);
    assert(refBrute(logs, n) == want);
}
int main() {
    check({{20190101, 0, 1}, {20190104, 3, 4}, {20190107, 2, 3}, {20190211, 1, 5},
           {20190224, 2, 4}, {20190301, 0, 3}, {20190312, 1, 2}, {20190322, 4, 5}}, 6, 20190301);
    check({{0, 2, 0}, {1, 0, 1}, {3, 0, 3}, {4, 1, 2}, {7, 3, 1}}, 4, 3);   // sample 2
    check({{0, 0, 1}}, 2, 0);                               // n == 2, one log, timestamp 0
    check({{5, 0, 1}}, 3, -1);                              // person 2 is never connected
    check({{1, 0, 1}, {2, 0, 1}}, 3, -1);                   // duplicate-ish edges, still never covers 2
    check({{1, 0, 1}, {2, 2, 3}, {3, 1, 2}}, 4, 3);         // two pairs then the bridge
    check({{1, 0, 1}, {2, 1, 2}, {3, 0, 2}}, 3, 2);         // the third log is redundant
    check({{9, 0, 1}, {1, 1, 2}, {5, 2, 3}}, 4, 9);         // answer is the LAST log in array order

    // The separating case for approach 3. Both official samples are already in increasing timestamp
    // order, so neither exposes the missing sort. This one does.
    {
        vector<vector<int>> shuffled{{3, 0, 1}, {1, 1, 2}};
        vector<vector<int>> a = shuffled, b = shuffled;
        assert(Solution().earliestAcq(a, 3) == 3);
        assert(refBrute(shuffled, 3) == 3);
        assert(SolutionWrongUnsorted().earliestAcq(b, 3) == 1);         // documents the bug
        vector<vector<int>> s1{{20190101, 0, 1}, {20190104, 3, 4}, {20190107, 2, 3},
                               {20190211, 1, 5}, {20190224, 2, 4}, {20190301, 0, 3},
                               {20190312, 1, 2}, {20190322, 4, 5}};
        vector<vector<int>> s2{{0, 2, 0}, {1, 0, 1}, {3, 0, 3}, {4, 1, 2}, {7, 3, 1}};
        vector<vector<int>> c = s1, d = s2;
        assert(SolutionWrongUnsorted().earliestAcq(c, 6) == 20190301);   // samples do not catch it
        assert(SolutionWrongUnsorted().earliestAcq(d, 4) == 3);
    }

    for (int t = 0; t < 3000; ++t) {                        // randomised, deliberately shuffled input
        mt19937 rng(1101 + t);
        int n = 2 + (int)(rng() % 6);
        vector<pair<int, int>> allPairs;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j) allPairs.push_back({i, j});
        shuffle(allPairs.begin(), allPairs.end(), rng);
        int m = 1 + (int)(rng() % allPairs.size());         // each pair appears at most once, per constraints
        vector<int> stamps;
        for (int k = 0; k < m; ++k) stamps.push_back(k * 3 + (int)(rng() % 3));
        sort(stamps.begin(), stamps.end());
        stamps.erase(unique(stamps.begin(), stamps.end()), stamps.end());   // timestamps are unique
        m = stamps.size();
        shuffle(stamps.begin(), stamps.end(), rng);         // and NOT necessarily in order
        vector<vector<int>> logs;
        for (int k = 0; k < m; ++k) logs.push_back({stamps[k], allPairs[k].first, allPairs[k].second});
        int want = refBrute(logs, n);
        vector<vector<int>> a = logs, b = logs;
        assert(Solution().earliestAcq(a, n) == want);
        assert(SolutionBinarySearch().earliestAcq(b, n) == want);
    }
    {                                                       // n and m at the stated limits
        int n = 100, m = 10000;
        vector<vector<int>> logs;
        for (int i = 1; i < n; ++i) logs.push_back({1000000000 - i, 0, i});   // star, latest first
        mt19937 rng(4242);
        shuffle(logs.begin(), logs.end(), rng);
        vector<vector<int>> a = logs;
        assert(Solution().earliestAcq(a, n) == 1000000000 - 1);   // the 0-1 edge is the last one needed
        vector<vector<int>> never;                          // m at the limit, one person left out
        for (int k = 0; k < m; ++k) never.push_back({k, k % (n - 1), (k * 7 + 1) % (n - 1)});
        for (auto& e : never) if (e[1] == e[2]) e[2] = (e[1] + 1) % (n - 1);   // xi != yi
        for (int k = 0; k < m; ++k) never[k][0] = k;        // unique timestamps
        vector<vector<int>> b = never, c = never;
        assert(Solution().earliestAcq(b, n) == -1);         // person n-1 appears in no log
        assert(SolutionBinarySearch().earliestAcq(c, n) == -1);
        // refBrute is O(m^2) and would rebuild 10^4 graphs of 10^4 edges here, so it is skipped.
    }
    puts("the-earliest-moment-when-everyone-become-friends: ok");
}
#endif
