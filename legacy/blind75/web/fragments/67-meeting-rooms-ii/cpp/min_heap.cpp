#include <cassert>
#include <vector>
#include <algorithm>
#include <queue>
#include <functional>

// min-heap of end times: the heap top is the room freeing soonest. Reuse it when it
// frees before the next meeting starts, else add a room. The size only ever grows, so
// the final size is the peak concurrency.
int min_meeting_rooms(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end());      // by start time
    std::priority_queue<int, std::vector<int>, std::greater<int>> ends;
    for (const auto& iv : intervals) {
        if (!ends.empty() && ends.top() <= iv[0]) {
            ends.pop();               // soonest-freeing room is done, reuse it
        }
        ends.push(iv[1]);             // occupy a room until this meeting ends
    }
    return static_cast<int>(ends.size());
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

    std::vector<std::vector<int>> g = {{1, 4}, {2, 5}, {7, 8}}; // two free before [7,8]
    assert(min_meeting_rooms(g) == 2);

    return 0;
}
