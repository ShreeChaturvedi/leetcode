// PITFALL PROOF: returns the running room count at loop end, not the tracked peak.
// Compiles clean, wrong result. rooms unwinds as meetings end, peak is the answer.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

int min_meeting_rooms_bug(std::vector<std::vector<int>>& intervals) {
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
            ++rooms;
            peak = std::max(peak, rooms);  // peak tracked correctly...
            ++s;
        } else {
            --rooms;
            ++e;
        }
    }
    return rooms;                          // BUG: returns the running count, not peak
}

int main() {
    std::vector<std::vector<int>> g = {{1, 4}, {2, 5}, {7, 8}};
    assert(min_meeting_rooms_bug(g) == 1);   // WRONG: rooms unwound to 1, peak was 2
    return 0;
}
