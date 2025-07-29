// PITFALL PROOF: extends by assigning the new end instead of max, so a nested interval
// shrinks the run. Compiles clean, wrong result.
#include <cassert>
#include <vector>
#include <algorithm>

std::vector<std::vector<int>> merge_assign_end(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end());
    std::vector<std::vector<int>> merged;
    for (const auto& iv : intervals) {
        if (merged.empty() || merged.back()[1] < iv[0]) {
            merged.push_back(iv);
        } else {
            merged.back()[1] = iv[1];              // BUG: assign, not std::max
        }
    }
    return merged;
}

int main() {
    std::vector<std::vector<int>> d{{1, 5}, {2, 3}};
    // [2,3] is nested in [1,5]; assigning end = 3 shrinks the run to [1,3]
    assert((merge_assign_end(d) == std::vector<std::vector<int>>{{1, 3}}));
    return 0;
}
