// PITFALL PROOF: <= treats a touching end/start as overlap, overcounting rooms.
// Compiles clean, wrong result. Correct comparison is strict <.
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
        if (starts[s] <= ends[e]) {        // BUG: <= opens a room on a touching tie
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
    std::vector<std::vector<int>> c = {{1, 5}, {5, 10}};   // touch at 5
    assert(min_meeting_rooms_bug(c) == 2);                 // WRONG: correct answer is 1
    return 0;
}
