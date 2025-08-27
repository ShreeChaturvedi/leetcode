// meeting-rooms-ii | LC 253 | Medium | https://leetcode.com/problems/meeting-rooms-ii/
// PREMIUM: the statement is not publicly readable. Reconstructed from the NeetCode version:
// given meeting intervals, return the minimum number of rooms needed to hold them all.
// NeetCode hands you a `struct Interval { int start, end; }`; LeetCode's premium C++ template uses
// vector<vector<int>>, which is what class Solution takes. A meeting ending at t frees the room for
// one starting at t. The answer is the maximum number of meetings live at any instant.
// Approaches: 1) min-heap of end times O(n log n)  <- primary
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

#ifndef LEETCODE_SUBMIT
using VV = vector<vector<int>>;
static void check(VV intervals, int want) {
    { VV a = intervals; assert(Solution().minMeetingRooms(a) == want); }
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
    }
    {                                                        // 10^5 back-to-back: one room the whole day
        VV a;
        for (int i = 0; i < 100000; ++i) a.push_back({i, i + 1});
        assert(Solution().minMeetingRooms(a) == 1);
    }
    puts("meeting-rooms-ii: ok");
}
#endif
