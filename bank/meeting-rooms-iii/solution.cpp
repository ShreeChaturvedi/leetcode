// meeting-rooms-iii | LC 2402 | Hard | https://leetcode.com/problems/meeting-rooms-iii/
// Approaches: 1) two heaps, free rooms by number + busy rooms by (free time, number)  <- primary
//             2) plain O(m*n) scan over an array of per-room free times, legal because n <= 100
// Straight simulation, and every difficulty is in the bookkeeping rather than the algorithm.
//
// Four rules from the statement, each one a place to go wrong:
//   1. Meetings are NOT given in start order. Sort first. Starts are unique, so the sort is total.
//   2. A meeting takes the free room with the LOWEST NUMBER, not the one that freed most recently.
//      So the free set is a min-heap on room number, not a queue.
//   3. With nothing free the meeting waits and keeps its original duration, so its new end is
//      (time the room frees) + (end - start), not end.
//   4. "meetings that have an earlier original start time should be given the room" is automatic
//      once you process in sorted start order, because each meeting is assigned the instant it is
//      reached, before any later-starting meeting is looked at.
// Intervals are half-open [start, end), so a room freeing at time t is usable by a meeting starting
// at exactly t. The pop condition is `<= start`, not `< start`.
//
// OVERFLOW, the one thing bounds actually force here: end times are at most 5e5 in the input, but a
// delayed meeting's end is a running sum. With n = 1 and 1e5 meetings of duration ~5e5, the clock
// reaches ~5e10, which is 20x past INT_MAX. Room free times must be long long. The tests below
// include a case whose answer flips from 1 to 0 if they are int.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two priority queues. Time O(m log m + m log n), Space O(m + n). PRIMARY.
// busy is ordered by (free time, room number), so the tie-break when several rooms free at the same
// instant falls out of pair's lexicographic comparison for free.
class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        sort(meetings.begin(), meetings.end());              // starts are unique, so this is a total order
        priority_queue<int, vector<int>, greater<int>> freeRooms;
        for (int r = 0; r < n; ++r) freeRooms.push(r);
        using Busy = pair<long long, int>;                   // (time the room frees, room number)
        priority_queue<Busy, vector<Busy>, greater<Busy>> busy;
        vector<int> held(n, 0);

        for (const auto& m : meetings) {
            long long s = m[0], e = m[1];
            while (!busy.empty() && busy.top().first <= s) { // <= : [a,b) means b is free at b
                freeRooms.push(busy.top().second);
                busy.pop();
            }
            if (!freeRooms.empty()) {
                int r = freeRooms.top(); freeRooms.pop();    // lowest-numbered free room
                ++held[r];
                busy.push({e, r});
            } else {
                auto [t, r] = busy.top(); busy.pop();        // earliest to free, lowest number on a tie
                ++held[r];
                busy.push({t + (e - s), r});                 // same duration, pushed back in time
            }
        }
        return max_element(held.begin(), held.end()) - held.begin();   // ties go to the lowest index
    }
};

// ===== Approach 2: no heaps, just scan the n rooms. Time O(m * n), Space O(n).
// n <= 100 and m <= 1e5, so 1e7 scans, which is fine and is what you would write under time pressure.
// It also makes the two selection rules explicit instead of hiding them in comparator semantics:
// "first room with freeAt <= start" and "room with the smallest freeAt, earliest index winning".
class SolutionScan {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        sort(meetings.begin(), meetings.end());
        vector<long long> freeAt(n, 0);
        vector<int> held(n, 0);
        for (const auto& m : meetings) {
            long long s = m[0], e = m[1];
            int chosen = -1;
            for (int r = 0; r < n; ++r) if (freeAt[r] <= s) { chosen = r; break; }   // lowest number wins
            if (chosen >= 0) {
                freeAt[chosen] = e;
            } else {
                chosen = 0;
                for (int r = 1; r < n; ++r) if (freeAt[r] < freeAt[chosen]) chosen = r;  // strict <: ties keep the lower index
                freeAt[chosen] += e - s;
            }
            ++held[chosen];
        }
        return max_element(held.begin(), held.end()) - held.begin();
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, vector<vector<int>> meetings, int want) {
    vector<vector<int>> a = meetings, b = meetings;
    assert(Solution().mostBooked(n, a) == want);
    assert(SolutionScan().mostBooked(n, b) == want);
}

int main() {
    check(2, {{0,10},{1,5},{2,7},{3,4}}, 0);                 // sample 1: both rooms hold 2, lowest wins
    check(3, {{1,20},{2,10},{3,5},{4,9},{6,8}}, 1);          // sample 2: rooms 1 and 2 hold 2, lowest wins
    check(2, {{3,4},{0,10},{2,7},{1,5}}, 0);                 // sample 1 shuffled: the input is not sorted
    check(1, {{0,10}}, 0);                                   // single room, single meeting
    check(4, {{0,10},{1,2}}, 0);                             // more rooms than meetings, tie at 1 each
    check(1, {{0,1},{1,2},{2,3}}, 0);                        // back to back, [a,b) means b is free at b
    check(2, {{0,1},{1,2}}, 0);                              // room 0 frees at 1 and must be reused, not room 1
    check(2, {{0,5},{1,2},{2,3}}, 1);                        // room 1 recycles twice while room 0 is held
    check(3, {{0,100},{1,2},{2,3},{3,4},{4,5}}, 1);          // room 1 keeps winning as the lowest free room

    {   // delay chain on one room: durations 3, 3, 3 with starts 0, 1, 2 all land in room 0 and each
        // keeps its own duration, so the clock runs 0->3->6->9 rather than following the input ends.
        check(1, {{0,3},{1,4},{2,5}}, 0);
    }
    {   // randomized agreement between the heap and the scan, small enough that both are exact
        mt19937 rng(2402);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 + (int)(rng() % 6);
            int m = 1 + (int)(rng() % 30);
            vector<int> starts(200);
            iota(starts.begin(), starts.end(), 0);
            shuffle(starts.begin(), starts.end(), rng);
            starts.resize(m);                                 // starts must be distinct
            vector<vector<int>> meetings;
            for (int s : starts) meetings.push_back({s, s + 1 + (int)(rng() % 40)});
            vector<vector<int>> a = meetings, b = meetings;
            assert(Solution().mostBooked(n, a) == SolutionScan().mostBooked(n, b));
        }
    }
    {   // THE OVERFLOW CASE. 20000 meetings [i, 500000) on 3 rooms: after the first three, everything
        // is delayed, so free times accumulate to 3,266,830,001 which is past INT_MAX (2,147,483,647).
        // Correct counts are 6666 / 6667 / 6667 and the answer is room 1. With int free times the
        // clock wraps negative, busy rooms look free, and the answer becomes room 0.
        int m = 20000;
        vector<vector<int>> meetings;
        for (int i = 0; i < m; ++i) meetings.push_back({i, 500000});
        vector<vector<int>> a = meetings, b = meetings;
        assert(Solution().mostBooked(3, a) == 1);
        assert(SolutionScan().mostBooked(3, b) == 1);
    }
    {   // stress at both stated limits: m = 1e5, n = 1, every meeting nearly the maximum duration.
        // The clock ends around 4.5e10. One room, so the answer is 0, but it must not hang or wrap.
        int m = 100000;
        vector<vector<int>> meetings;
        for (int i = 0; i < m; ++i) meetings.push_back({i, 500000});
        vector<vector<int>> a = meetings, b = meetings;
        assert(Solution().mostBooked(1, a) == 0);
        assert(SolutionScan().mostBooked(1, b) == 0);
        // same load on the maximum 100 rooms
        vector<vector<int>> c = meetings, d = meetings;
        assert(Solution().mostBooked(100, c) == SolutionScan().mostBooked(100, d));
    }
    puts("meeting-rooms-iii: ok");
}
#endif
