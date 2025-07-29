// PITFALL PROOF: sorts starts but forgets to sort ends independently.
// Compiles clean, wrong result. ends[e] is no longer the soonest pending end.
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
    // BUG: ends never sorted, still in the meetings' original order
    int rooms = 0, peak = 0;
    std::size_t s = 0, e = 0;
    while (s < n) {
        if (starts[s] < ends[e]) {
            ++rooms;
            peak = std::max(peak, rooms);
            ++s;
        } else {
            --rooms;
            ++e;
        }
    }
    return peak;
}

int main() {
    std::vector<std::vector<int>> a = {{0, 30}, {5, 10}, {15, 20}};  // ends stay [30,10,20]
    assert(min_meeting_rooms_bug(a) == 3);   // WRONG: ends[0]=30 never frees, correct is 2
    return 0;
}
