// employee-free-time | LC 759 | Hard | PREMIUM | https://leetcode.com/problems/employee-free-time/
// Approaches: 1) flatten every interval, sort by start, sweep with a running max end  <- primary
//             2) k-way merge with a min-heap, which uses the fact that each employee is presorted
//             3) the same sweep tracking the previous end instead of the max end: WRONG
//
// Free time for the group = the gaps left after merging ALL busy intervals from ALL employees.
// Once flattened, this is exactly merge-intervals with the gaps reported instead of the merges.
//
// The one real trap: the sweep must carry max(end so far), not the previous interval's end. Sorted
// by start, an interval can be entirely contained in an earlier, longer one -- [1,10] then [2,3].
// Carrying the previous end drops the busy window back to 3 and invents free time that does not
// exist. Both official samples are immune to this (checked in main), so the bug ships.
//
// Boundaries: only positive-length gaps count, so busy [1,2] and [2,3] leave nothing. The infinite
// gaps before the first interval and after the last are not finite, so they are never reported.
#include <bits/stdc++.h>
using namespace std;

#ifndef LEETCODE_SUBMIT
// ===== Local stand-in for LeetCode's Interval, which only exists inside their editor. Same public
// interface as the definition commented at the top of their C++ template. Not part of the
// submission: paste only `class Solution`.
class Interval {
public:
    int start;
    int end;

    Interval() {}

    Interval(int _start, int _end) {
        start = _start;
        end = _end;
    }
};
#endif

// ===== Approach 1: flatten + sort + sweep. Time O(N log N) for N total intervals, Space O(N).
// PRIMARY.
class Solution {
public:
    vector<Interval> employeeFreeTime(vector<vector<Interval>> schedule) {
        vector<Interval> all;
        for (const auto& employee : schedule)
            for (const auto& iv : employee) all.push_back(iv);
        sort(all.begin(), all.end(),
             [](const Interval& a, const Interval& b) { return a.start < b.start; });

        vector<Interval> free;
        if (all.empty()) return free;
        int busyUntil = all[0].end;                  // furthest right edge seen so far
        for (size_t i = 1; i < all.size(); ++i) {
            if (all[i].start > busyUntil) free.push_back(Interval(busyUntil, all[i].start));
            busyUntil = max(busyUntil, all[i].end);  // the max, not all[i].end
        }
        return free;
    }
};

// ===== Approach 2: k-way merge with a min-heap. Time O(N log k), Space O(k).
// Each employee's list is already sorted, so the global sort is redundant work. Pull the earliest
// remaining interval across employees and sweep the same way. This is the version that survives if
// the schedules are streams too long to flatten.
class SolutionHeap {
public:
    vector<Interval> employeeFreeTime(vector<vector<Interval>> schedule) {
        // (start, employee, index within that employee)
        using Item = tuple<int, int, int>;
        priority_queue<Item, vector<Item>, greater<>> pq;
        for (int e = 0; e < (int)schedule.size(); ++e)
            if (!schedule[e].empty()) pq.push({schedule[e][0].start, e, 0});

        vector<Interval> free;
        if (pq.empty()) return free;
        int busyUntil = INT_MIN;
        bool first = true;
        while (!pq.empty()) {
            auto [s, e, i] = pq.top();
            pq.pop();
            const Interval& iv = schedule[e][i];
            if (first) { busyUntil = iv.end; first = false; }
            else {
                if (iv.start > busyUntil) free.push_back(Interval(busyUntil, iv.start));
                busyUntil = max(busyUntil, iv.end);
            }
            if (i + 1 < (int)schedule[e].size()) pq.push({schedule[e][i + 1].start, e, i + 1});
        }
        return free;
    }
};

// ===== Approach 3: the containment bug. WRONG ON PURPOSE.
// Identical to approach 1 except the sweep assigns busyUntil = all[i].end unconditionally. Passes
// both official samples; see the separating schedule in main().
class SolutionPrevEndWRONG {
public:
    vector<Interval> employeeFreeTime(vector<vector<Interval>> schedule) {
        vector<Interval> all;
        for (const auto& employee : schedule)
            for (const auto& iv : employee) all.push_back(iv);
        sort(all.begin(), all.end(),
             [](const Interval& a, const Interval& b) { return a.start < b.start; });

        vector<Interval> free;
        if (all.empty()) return free;
        int busyUntil = all[0].end;
        for (size_t i = 1; i < all.size(); ++i) {
            if (all[i].start > busyUntil) free.push_back(Interval(busyUntil, all[i].start));
            busyUntil = all[i].end;                  // <-- forgets the longer interval it is inside
        }
        return free;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<Interval>> build(const vector<vector<pair<int, int>>>& raw) {
    vector<vector<Interval>> schedule;
    for (const auto& employee : raw) {
        vector<Interval> row;
        for (auto [s, e] : employee) row.push_back(Interval(s, e));
        schedule.push_back(row);
    }
    return schedule;
}

static vector<pair<int, int>> flat(const vector<Interval>& v) {
    vector<pair<int, int>> out;
    for (const auto& iv : v) out.push_back({iv.start, iv.end});
    return out;
}

// Reference over a small coordinate range: mark every unit slot busy, then read off the gaps
// strictly between the first and last busy slot.
static vector<pair<int, int>> bruteByStamping(const vector<vector<pair<int, int>>>& raw, int limit) {
    vector<char> busy(limit, 0);
    int lo = limit, hi = -1;
    for (const auto& employee : raw)
        for (auto [s, e] : employee) {
            for (int t = s; t < e; ++t) busy[t] = 1;
            lo = min(lo, s); hi = max(hi, e);
        }
    vector<pair<int, int>> out;
    if (hi < 0) return out;
    for (int t = lo; t < hi; ) {
        if (busy[t]) { ++t; continue; }
        int start = t;
        while (t < hi && !busy[t]) ++t;
        out.push_back({start, t});
    }
    return out;
}

int main() {
    // Sample 1.
    { auto sched = build({{{1,2},{5,6}}, {{1,3}}, {{4,10}}});
      vector<pair<int, int>> want{{3,4}};
      assert(flat(Solution().employeeFreeTime(sched)) == want);
      assert(flat(SolutionHeap().employeeFreeTime(sched)) == want);
      assert(flat(SolutionPrevEndWRONG().employeeFreeTime(sched)) == want); }  // not exposed here

    // Sample 2.
    { auto sched = build({{{1,3},{6,7}}, {{2,4}}, {{2,5},{9,12}}});
      vector<pair<int, int>> want{{5,6},{7,9}};
      assert(flat(Solution().employeeFreeTime(sched)) == want);
      assert(flat(SolutionHeap().employeeFreeTime(sched)) == want);
      assert(flat(SolutionPrevEndWRONG().employeeFreeTime(sched)) == want); }  // nor here

    // The separator: employee B's [2,3] sits entirely inside employee A's [1,10].
    { vector<vector<pair<int, int>>> raw{{{1,10},{12,13}}, {{2,3}}};
      auto sched = build(raw);
      vector<pair<int, int>> want{{10,12}};
      assert(bruteByStamping(raw, 40) == want);
      assert(flat(Solution().employeeFreeTime(sched)) == want);
      assert(flat(SolutionHeap().employeeFreeTime(sched)) == want);
      vector<pair<int, int>> wrong{{3,12}};
      assert(flat(SolutionPrevEndWRONG().employeeFreeTime(sched)) == wrong); }

    // One employee, one interval: no finite free time at all.
    { auto sched = build({{{5,9}}});
      assert(Solution().employeeFreeTime(sched).empty());
      assert(SolutionHeap().employeeFreeTime(sched).empty()); }

    // Touching intervals: [1,2] then [2,3] leaves a zero-length gap, which is not reported.
    { auto sched = build({{{1,2}}, {{2,3}}});
      assert(Solution().employeeFreeTime(sched).empty());
      assert(SolutionHeap().employeeFreeTime(sched).empty()); }

    // One employee busy all day, everyone else fragmented: still no free time.
    { auto sched = build({{{0,100}}, {{1,2},{5,6}}, {{20,30}}});
      assert(Solution().employeeFreeTime(sched).empty());
      assert(SolutionHeap().employeeFreeTime(sched).empty()); }

    // Every employee identical: the gaps are that employee's own gaps.
    { auto sched = build({{{1,2},{7,8}}, {{1,2},{7,8}}, {{1,2},{7,8}}});
      vector<pair<int, int>> want{{2,7}};
      assert(flat(Solution().employeeFreeTime(sched)) == want);
      assert(flat(SolutionHeap().employeeFreeTime(sched)) == want); }

    // Value range: starts and ends up to 1e8, far apart, so no int arithmetic is involved anyway.
    { auto sched = build({{{0,1}}, {{100000000 - 1, 100000000}}});
      vector<pair<int, int>> want{{1, 99999999}};
      assert(flat(Solution().employeeFreeTime(sched)) == want); }

    // Randomised cross-check against the stamping reference, including heavy containment.
    { mt19937 rng(20260727);
      for (int trial = 0; trial < 3000; ++trial) {
          int employees = 1 + (int)(rng() % 4);
          vector<vector<pair<int, int>>> raw;
          for (int e = 0; e < employees; ++e) {
              vector<pair<int, int>> row;
              int t = (int)(rng() % 4);
              int count = 1 + (int)(rng() % 3);
              for (int c = 0; c < count && t < 28; ++c) {
                  int s = t + (int)(rng() % 4);
                  int len = 1 + (int)(rng() % 6);
                  if (s + len > 30) break;
                  row.push_back({s, s + len});
                  t = s + len + (int)(rng() % 3);
              }
              if (!row.empty()) raw.push_back(row);
          }
          if (raw.empty()) continue;
          auto sched = build(raw);
          auto want = bruteByStamping(raw, 40);
          assert(flat(Solution().employeeFreeTime(sched)) == want);
          assert(flat(SolutionHeap().employeeFreeTime(sched)) == want);
      } }

    // Full stated size: 50 employees x 50 intervals.
    { vector<vector<pair<int, int>>> raw;
      for (int e = 0; e < 50; ++e) {
          vector<pair<int, int>> row;
          for (int i = 0; i < 50; ++i) row.push_back({e + i * 200, e + i * 200 + 100});
          raw.push_back(row);
      }
      auto sched = build(raw);
      auto want = bruteByStamping(raw, 20000);
      assert(flat(Solution().employeeFreeTime(sched)) == want);
      assert(flat(SolutionHeap().employeeFreeTime(sched)) == want); }

    puts("employee-free-time: ok");
}
#endif
