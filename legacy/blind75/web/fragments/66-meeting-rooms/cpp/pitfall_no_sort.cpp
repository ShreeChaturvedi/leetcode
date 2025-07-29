// PITFALL PROOF: scans neighbors without sorting first. Compiles clean, wrong result.
// Adjacent checks are only valid once meetings are ordered by start.
#include <cassert>
#include <vector>
#include <cstddef>

// BUG: no std::sort, so neighbors in the given order are meaningless
bool can_attend_all(std::vector<std::vector<int>>& intervals) {
    for (std::size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i][0] < intervals[i - 1][1]) {
            return false;
        }
    }
    return true;
}

int main() {
    std::vector<std::vector<int>> reversed{{10, 20}, {0, 5}};
    // [10,20] and [0,5] do not overlap, the true answer is attendable.
    // Unsorted, the scan sees intervals[1][0]=0 < intervals[0][1]=20 and reports a false conflict.
    assert(can_attend_all(reversed) == false);
    return 0;
}
