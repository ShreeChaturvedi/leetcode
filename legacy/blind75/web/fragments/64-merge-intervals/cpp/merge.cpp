#include <cassert>
#include <vector>
#include <algorithm>

// sort by start, then sweep. keep-or-extend the last kept interval.
// invariant: merged holds disjoint intervals covering everything seen so far.
std::vector<std::vector<int>> merge(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end());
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
    std::vector<std::vector<int>> a{{1, 3}, {2, 6}, {8, 10}, {15, 18}};
    assert((merge(a) == std::vector<std::vector<int>>{{1, 6}, {8, 10}, {15, 18}}));

    std::vector<std::vector<int>> b{{1, 4}, {4, 5}};                 // touching endpoints merge
    assert((merge(b) == std::vector<std::vector<int>>{{1, 5}}));

    std::vector<std::vector<int>> c{{8, 10}, {1, 3}, {2, 6}, {15, 18}};  // unsorted input
    assert((merge(c) == std::vector<std::vector<int>>{{1, 6}, {8, 10}, {15, 18}}));

    std::vector<std::vector<int>> d{{1, 5}, {2, 3}, {4, 8}};         // nested then chained
    assert((merge(d) == std::vector<std::vector<int>>{{1, 8}}));

    std::vector<std::vector<int>> e{{5, 7}};                         // single interval
    assert((merge(e) == std::vector<std::vector<int>>{{5, 7}}));

    return 0;
}
