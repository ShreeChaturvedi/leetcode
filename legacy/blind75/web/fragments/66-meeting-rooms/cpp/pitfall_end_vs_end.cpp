// PITFALL PROOF: compares end times instead of current start vs previous end.
// Compiles clean, silently passes real overlaps.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// BUG: compares intervals[i][1] (this end) against the previous end, not this start
bool can_attend_all(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end());
    for (std::size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i][1] < intervals[i - 1][1]) {   // compares ends
            return false;
        }
    }
    return true;
}

int main() {
    std::vector<std::vector<int>> overlap{{0, 5}, {3, 10}};
    // [0,5] and [3,10] overlap (3 < 5), the true answer is NOT attendable.
    // Comparing ends: 10 < 5 is false, so the overlap slips through and it wrongly returns true.
    assert(can_attend_all(overlap) == true);
    return 0;
}
