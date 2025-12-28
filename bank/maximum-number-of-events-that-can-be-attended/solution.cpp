// maximum-number-of-events-that-can-be-attended | LC 1353 | Medium | https://leetcode.com/problems/maximum-number-of-events-that-can-be-attended/
// Approaches: 1) day sweep 1..maxEnd, min-heap of end days, each day take the soonest-expiring live event <- primary
//             2) sort by end day, give each event the earliest still-free day in its window via a DSU "next free day"
//             3) exact bipartite matching (events to days), reference only, used to stress-check 1 and 2
//
// This is an interval-scheduling problem where you occupy a single DAY, not the whole interval, so
// the usual "sort by end, take it if it starts after the last one finished" does not transfer.
// Two natural greedies are wrong, both checked in main() below:
//   - sort by start (ties by end) and take the first free day >= start:  [[1,2],[1,3],[2,2]] gives 2,
//     the answer is 3. [1,2] takes day 1, [1,3] takes day 2, and [2,2] is left with nothing.
//   - sort by end and track only the last day used, taking max(start, last+1):  [[1,3],[1,3],[2,2]]
//     gives 2, the answer is 3. After [2,2] takes day 2 the pointer says "day 3 next", so day 1,
//     which is still free, is never handed out.
// Sorting by end IS enough, but only if "earliest free day in [start, end]" is a real free-day
// query rather than a moving pointer, which is what approach 2 pays a DSU for. Approach 1 flips it
// around: walk days forward, and among everything currently attendable take the event that dies
// soonest. Exchange argument: an event with a later deadline can always be pushed to a later day.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: day sweep + min-heap on end day. Time O(D + n log n), D = 1e5. Space O(n). PRIMARY.
class Solution {
public:
    int maxEvents(vector<vector<int>>& events) {
        sort(events.begin(), events.end());                 // by start, then end
        priority_queue<int, vector<int>, greater<int>> live; // end days of events available today
        int maxDay = 0;
        for (const auto& e : events) maxDay = max(maxDay, e[1]);
        int i = 0, n = events.size(), attended = 0;
        for (int d = 1; d <= maxDay; ++d) {
            while (i < n && events[i][0] == d) live.push(events[i++][1]);
            while (!live.empty() && live.top() < d) live.pop();   // expired unattended, drop
            if (!live.empty()) { live.pop(); ++attended; }        // spend today on the soonest deadline
        }
        return attended;
    }
};

// ===== Approach 2: sort by end, DSU next-free-day. Time O(n log n + D a(D)), Space O(D).
// find(d) returns the smallest free day >= d, and taking a day points it at d+1. Same greedy, read
// from the events' side instead of the calendar's side. Slightly faster in practice when maxEnd is
// large and the events are sparse, since it never touches empty days.
class SolutionDSU {
public:
    int maxEvents(vector<vector<int>>& events) {
        int maxDay = 0;
        for (const auto& e : events) maxDay = max(maxDay, e[1]);
        parent.resize(maxDay + 2);
        iota(parent.begin(), parent.end(), 0);
        sort(events.begin(), events.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int attended = 0;
        for (const auto& e : events) {
            int d = find(e[0]);
            if (d <= e[1]) { ++attended; parent[d] = d + 1; }
        }
        return attended;
    }
private:
    vector<int> parent;
    int find(int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    }
};

// ===== Approach 3: maximum bipartite matching, events on one side, days on the other. NOT for submission.
// Time O(V * E). This is the definition of the answer with no greedy insight at all, which makes it
// the right ground truth to stress the two greedies against on small random inputs.
class SolutionMatch {
public:
    int maxEvents(vector<vector<int>>& events) {
        int maxDay = 0;
        for (const auto& e : events) maxDay = max(maxDay, e[1]);
        vector<int> owner(maxDay + 1, -1);
        int matched = 0;
        for (size_t u = 0; u < events.size(); ++u) {
            vector<char> seen(maxDay + 1, 0);
            if (augment((int)u, events, owner, seen)) ++matched;
        }
        return matched;
    }
private:
    bool augment(int u, const vector<vector<int>>& ev, vector<int>& owner, vector<char>& seen) {
        for (int d = ev[u][0]; d <= ev[u][1]; ++d) {
            if (seen[d]) continue;
            seen[d] = 1;
            if (owner[d] == -1 || augment(owner[d], ev, owner, seen)) { owner[d] = u; return true; }
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static int primary(vector<vector<int>> e) { return Solution().maxEvents(e); }
static int dsu(vector<vector<int>> e) { return SolutionDSU().maxEvents(e); }
static int exact(vector<vector<int>> e) { return SolutionMatch().maxEvents(e); }

int main() {
    assert(primary({{1, 2}, {2, 3}, {3, 4}}) == 3);              // sample 1
    assert(dsu({{1, 2}, {2, 3}, {3, 4}}) == 3);
    assert(primary({{1, 2}, {2, 3}, {3, 4}, {1, 2}}) == 4);      // sample 2
    assert(dsu({{1, 2}, {2, 3}, {3, 4}, {1, 2}}) == 4);

    assert(primary({{1, 1}}) == 1);                              // single one-day event
    assert(primary({{1, 1}, {1, 1}, {1, 1}}) == 1);              // three events, one usable day
    assert(primary({{1, 100000}}) == 1);                         // widest legal window, still one day

    // The two greedies this problem is designed to punish. Values verified against approach 3.
    assert(primary({{1, 2}, {1, 3}, {2, 2}}) == 3);              // start-order + first free day gives 2
    assert(dsu({{1, 2}, {1, 3}, {2, 2}}) == 3);
    assert(exact({{1, 2}, {1, 3}, {2, 2}}) == 3);
    assert(primary({{1, 3}, {1, 3}, {2, 2}}) == 3);              // end-order + last-day pointer gives 2
    assert(dsu({{1, 3}, {1, 3}, {2, 2}}) == 3);
    assert(exact({{1, 3}, {1, 3}, {2, 2}}) == 3);

    {   // days are the bottleneck, not the events: 10 events all confined to days 1..3
        vector<vector<int>> e(10, {1, 3});
        assert(primary(e) == 3 && dsu(e) == 3 && exact(e) == 3);
    }
    {   // disjoint far-apart windows, nothing competes
        vector<vector<int>> e{{1, 1}, {50000, 50000}, {100000, 100000}};
        assert(primary(e) == 3 && dsu(e) == 3);
    }
    {   // random stress against exact bipartite matching
        mt19937 rng(1353);
        for (int t = 0; t < 4000; ++t) {
            int n = 1 + rng() % 7, D = 1 + rng() % 7;
            vector<vector<int>> e(n);
            for (auto& x : e) {
                int s = 1 + rng() % D, en = s + rng() % (D - s + 1);
                x = {s, en};
            }
            int want = exact(e);
            assert(primary(e) == want);
            assert(dsu(e) == want);
        }
    }
    {   // n and day range at the stated limits: 1e5 events over 1e5 days
        mt19937 rng(9);
        vector<vector<int>> e(100000);
        for (auto& x : e) {
            int s = 1 + rng() % 100000, en = min(100000, s + (int)(rng() % 50));
            x = {s, en};
        }
        int a = primary(e), b = dsu(e);
        assert(a == b && a > 0 && a <= 100000);
    }
    {   // every event spans the whole calendar: the answer is capped by the number of days
        vector<vector<int>> e(100000, {1, 100000});
        assert(primary(e) == 100000);
        assert(dsu(e) == 100000);
    }
    puts("maximum-number-of-events-that-can-be-attended: ok");
}
#endif
