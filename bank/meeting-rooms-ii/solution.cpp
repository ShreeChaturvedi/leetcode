// meeting-rooms-ii | LC 253 | Medium | https://leetcode.com/problems/meeting-rooms-ii/
// PREMIUM: the statement is not publicly readable. Reconstructed from the NeetCode version:
// given meeting intervals, return the minimum number of rooms needed to hold them all.
// NeetCode hands you a `struct Interval { int start, end; }`; LeetCode's premium C++ template uses
// vector<vector<int>>, which is what class Solution takes. A meeting ending at t frees the room for
// one starting at t. The answer is the maximum number of meetings live at any instant.
// Approaches: 1) min-heap of end times O(n log n)  <- primary  2) two sorted endpoint arrays, no heap
// 3) sweep line over +1/-1 events
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: min-heap of end times. Time O(n log n), Space O(n). PRIMARY.
// Walk meetings in start order holding one end time per busy room. The room that frees up soonest is
// the only one worth checking, so a min-heap suffices; the heap size is the rooms in use.
class Solution {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());              // by start
        priority_queue<int, vector<int>, greater<int>> busy;   // end times of occupied rooms
        for (const auto& iv : intervals) {
            if (!busy.empty() && busy.top() <= iv[0]) busy.pop();   // reuse the earliest-freed room
            busy.push(iv[1]);
        }
        return (int)busy.size();
    }
};

// ===== Approach 2: sort starts and ends separately, two pointers. Time O(n log n), Space O(n).
// The heap only ever needed its minimum, and that minimum walks the end times in sorted order, so
// the heap can be replaced by a second sorted array. Detaching starts from ends is legal because the
// count of live meetings only depends on how many have started minus how many have finished.
class SolutionTwoPtr {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        int n = intervals.size();
        vector<int> starts(n), ends(n);
        for (int i = 0; i < n; ++i) { starts[i] = intervals[i][0]; ends[i] = intervals[i][1]; }
        sort(starts.begin(), starts.end());
        sort(ends.begin(), ends.end());
        int rooms = 0, best = 0;
        for (int i = 0, j = 0; i < n; ) {
            if (starts[i] < ends[j]) { ++rooms; ++i; best = max(best, rooms); }
            else { --rooms; ++j; }                             // a meeting ended at or before this start
        }
        return best;
    }
};

// ===== Approach 3: sweep line over the endpoints. Time O(n log n), Space O(n).
// +1 where a meeting starts, -1 where one ends; the answer is the running maximum. std::map keeps the
// events in time order and merges duplicates, and processing -1 before +1 at the same instant falls
// out for free because both land in the same bucket and sum there.
class SolutionSweep {
public:
    int minMeetingRooms(vector<vector<int>>& intervals) {
        map<int, int> delta;
        for (const auto& iv : intervals) { ++delta[iv[0]]; --delta[iv[1]]; }
        int cur = 0, best = 0;
        for (const auto& [t, d] : delta) { cur += d; best = max(best, cur); }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
using VV = vector<vector<int>>;
static void check(VV intervals, int want) {
    { VV a = intervals; assert(Solution().minMeetingRooms(a) == want); }
    { VV a = intervals; assert(SolutionTwoPtr().minMeetingRooms(a) == want); }
    { VV a = intervals; assert(SolutionSweep().minMeetingRooms(a) == want); }
}
int main() {
    check({{0, 30}, {5, 10}, {15, 20}}, 2);                  // sample 1
    check({{7, 10}, {2, 4}}, 1);                             // sample 2, disjoint and unsorted
    check({}, 0);                                            // no meetings
    check({{4, 9}}, 1);                                      // one meeting
    check({{0, 5}, {5, 10}, {10, 15}}, 1);                   // back-to-back reuses one room
    check({{1, 2}, {1, 2}, {1, 2}, {1, 2}}, 4);              // all identical, all concurrent
    check({{1, 10}, {2, 3}, {4, 5}, {6, 7}}, 2);             // one long meeting plus short disjoint ones
    check({{9, 10}, {4, 9}, {4, 17}}, 2);                    // a 9 ends as a 9 starts, only 2 needed
    {                                                        // 10^5 fully nested: every meeting is live at once
        VV a;
        for (int i = 0; i < 100000; ++i) a.push_back({i, 200000 - i});
        assert(Solution().minMeetingRooms(a) == 100000);
        assert(SolutionTwoPtr().minMeetingRooms(a) == 100000);
        assert(SolutionSweep().minMeetingRooms(a) == 100000);
    }
    {                                                        // 10^5 back-to-back: one room the whole day
        VV a;
        for (int i = 0; i < 100000; ++i) a.push_back({i, i + 1});
        assert(Solution().minMeetingRooms(a) == 1);
        assert(SolutionTwoPtr().minMeetingRooms(a) == 1);
        assert(SolutionSweep().minMeetingRooms(a) == 1);
    }
    puts("meeting-rooms-ii: ok");
}
#endif
