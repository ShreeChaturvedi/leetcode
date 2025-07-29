// PITFALL PROOF: compares against the previous RAW interval, not the merged run's end.
// Compiles clean, wrong result when a merged run reaches past its own last input interval.
#include <cassert>
#include <vector>
#include <algorithm>

std::vector<std::vector<int>> merge_prev_raw(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end());
    std::vector<std::vector<int>> merged{intervals[0]};
    for (std::size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i][0] <= intervals[i - 1][1]) {           // BUG: raw previous end, not merged.back()
            merged.back()[1] = std::max(merged.back()[1], intervals[i][1]);
        } else {
            merged.push_back(intervals[i]);
        }
    }
    return merged;
}

int main() {
    std::vector<std::vector<int>> d{{1, 5}, {2, 3}, {4, 8}};
    // [1,5] absorbs [2,3]; [4,8] is compared to raw [2,3] end 3, 4<=3 false -> spurious new run
    assert((merge_prev_raw(d) == std::vector<std::vector<int>>{{1, 5}, {4, 8}}));
    return 0;
}
