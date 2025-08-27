// meeting-rooms | LC 252 | Easy | https://leetcode.com/problems/meeting-rooms/
// PREMIUM: the statement is not publicly readable. Reconstructed from the NeetCode version:
// given meeting intervals, return true iff one person can attend all of them (no two overlap).
// NeetCode hands you a `struct Interval { int start, end; }`; LeetCode's premium C++ template uses
// vector<vector<int>>. Primary uses vector<vector<int>>; SolutionInterval below is the struct form.
// Endpoints touch is allowed: [0,5] and [5,10] are attendable. Intervals are NOT given sorted.
// Approaches: 1) sort by start, compare neighbours O(n log n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort by start, one neighbour scan. Time O(n log n), Space O(1). PRIMARY.
// After sorting, any conflict shows up between ADJACENT meetings: if i and j (i < j) overlap then
// every meeting between them starts before i ends too, so the adjacent pair already catches it.
class Solution {
public:
    bool canAttendMeetings(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());
        for (size_t i = 1; i < intervals.size(); ++i)
            if (intervals[i][0] < intervals[i - 1][1]) return false;   // strict: shared endpoint is fine
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
using VV = vector<vector<int>>;
static void check(VV intervals, bool want) {
    { VV a = intervals; assert(Solution().canAttendMeetings(a) == want); }
}
int main() {
    check({{0, 30}, {5, 10}, {15, 20}}, false);          // sample 1
    check({{7, 10}, {2, 4}}, true);                      // sample 2, unsorted input
    check({}, true);                                     // no meetings
    check({{9, 10}}, true);                              // one meeting
    check({{5, 8}, {6, 8}}, false);                      // same end, overlapping starts
    check({{0, 5}, {5, 10}, {10, 15}}, true);            // back-to-back, endpoints touch
    check({{13, 15}, {1, 13}, {6, 9}}, false);           // conflict is not between adjacent INPUT pairs
    {                                                    // 10^5 back-to-back plus one late conflict
        VV a;
        for (int i = 0; i < 100000; ++i) a.push_back({i, i + 1});
        assert(Solution().canAttendMeetings(a) == true);
        a.push_back({99998, 100000});
        assert(Solution().canAttendMeetings(a) == false);
    }
    puts("meeting-rooms: ok");
}
#endif
