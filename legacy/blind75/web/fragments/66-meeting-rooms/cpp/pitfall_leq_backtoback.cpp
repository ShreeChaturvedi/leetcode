// PITFALL PROOF: uses <= instead of <. Compiles clean, wrong result on back-to-back meetings.
// The bug is purely logical: touching endpoints do not overlap, but <= rejects them.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// BUG: <= flags back-to-back meetings as a conflict
bool can_attend_all(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end());
    for (std::size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i][0] <= intervals[i - 1][1]) {   // <= not <
            return false;
        }
    }
    return true;
}

int main() {
    std::vector<std::vector<int>> back_to_back{{0, 5}, {5, 10}};
    // [0,5] ends at 5, [5,10] starts at 5: no overlap, the true answer is attendable.
    // <= sees 5 <= 5 and wrongly reports a conflict.
    assert(can_attend_all(back_to_back) == false);
    return 0;
}
