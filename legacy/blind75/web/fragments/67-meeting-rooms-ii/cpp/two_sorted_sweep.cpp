#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// min rooms = peak concurrent meetings. Sort starts and ends into their own
// arrays, then sweep: a start before the soonest end opens a room, else a room frees.
int min_meeting_rooms(std::vector<std::vector<int>>& intervals) {
    std::size_t n = intervals.size();
    std::vector<int> starts(n), ends(n);
    for (std::size_t i = 0; i < n; ++i) {
        starts[i] = intervals[i][0];
        ends[i] = intervals[i][1];
    }
    std::sort(starts.begin(), starts.end());
    std::sort(ends.begin(), ends.end());
    int rooms = 0, peak = 0;
    std::size_t s = 0, e = 0;
    while (s < n) {
        if (starts[s] < ends[e]) {
            ++rooms;                       // a meeting opens before the soonest end
            peak = std::max(peak, rooms);
            ++s;
        } else {
            --rooms;                       // the soonest end passed, free a room
            ++e;
        }
    }
    return peak;
}

int main() {
    std::vector<std::vector<int>> a = {{0, 30}, {5, 10}, {15, 20}};
    assert(min_meeting_rooms(a) == 2);

    std::vector<std::vector<int>> b = {{7, 10}, {2, 4}};        // disjoint
    assert(min_meeting_rooms(b) == 1);

    std::vector<std::vector<int>> c = {{1, 5}, {5, 10}};        // touch at 5 -> one room
    assert(min_meeting_rooms(c) == 1);

    std::vector<std::vector<int>> d = {};                       // edge: no meetings
    assert(min_meeting_rooms(d) == 0);

    std::vector<std::vector<int>> e = {{1, 5}};                 // edge: single meeting
    assert(min_meeting_rooms(e) == 1);

    std::vector<std::vector<int>> f = {{2, 7}, {3, 8}, {4, 9}}; // all overlap
    assert(min_meeting_rooms(f) == 3);

    std::vector<std::vector<int>> g = {{1, 4}, {2, 5}, {7, 8}}; // peak in the middle
    assert(min_meeting_rooms(g) == 2);

    return 0;
}
