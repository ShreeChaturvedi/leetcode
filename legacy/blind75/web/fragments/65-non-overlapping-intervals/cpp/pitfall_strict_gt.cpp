// PITFALL PROOF: strict > treats a shared endpoint as an overlap. Compiles clean, wrong result.
// Here touching intervals like [1,2] and [2,3] are disjoint, so the guard must be >=.
#include <cassert>
#include <vector>
#include <algorithm>

// BUG: iv[0] > wall drops intervals that only touch the wall
int non_overlapping_intervals(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end(),
        [](const std::vector<int>& a, const std::vector<int>& b) { return a[1] < b[1]; });
    std::size_t kept = 0;
    int wall = 0;
    for (const std::vector<int>& iv : intervals) {
        if (kept == 0 || iv[0] > wall) {     // strict > misreads a touch as overlap
            wall = iv[1];
            ++kept;
        }
    }
    return static_cast<int>(intervals.size() - kept);
}

int main() {
    std::vector<std::vector<int>> x = {{1, 2}, {2, 3}, {3, 4}};
    // these only touch and are already disjoint, so the correct answer is 0;
    // strict > drops [2,3] (2 > 2 is false) and reports 1.
    assert(non_overlapping_intervals(x) == 1);
    return 0;
}
