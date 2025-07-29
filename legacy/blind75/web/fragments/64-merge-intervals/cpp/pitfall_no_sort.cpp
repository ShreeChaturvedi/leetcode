// PITFALL PROOF: sweeps without sorting. Compiles clean, wrong result on unsorted input.
#include <cassert>
#include <vector>
#include <algorithm>

// BUG: no std::sort, so the sweep's "starts only grow" invariant never holds
std::vector<std::vector<int>> merge_no_sort(std::vector<std::vector<int>>& intervals) {
    std::vector<std::vector<int>> merged;
    for (const auto& iv : intervals) {
        if (merged.empty() || merged.back()[1] < iv[0]) {
            merged.push_back(iv);
        } else {
            merged.back()[1] = std::max(merged.back()[1], iv[1]);
        }
    }
    return merged;
}

int main() {
    std::vector<std::vector<int>> c{{8, 10}, {1, 3}, {2, 6}, {15, 18}};
    // [8,10] swallows [1,3] and [2,6]; correct answer is {{1,6},{8,10},{15,18}}
    assert((merge_no_sort(c) == std::vector<std::vector<int>>{{8, 10}, {15, 18}}));
    return 0;
}
