// PITFALL PROOF: sorts by start instead of end. Compiles clean, wrong result.
// A wide early interval gets kept first and forces out everything it swallows.
#include <cassert>
#include <vector>
#include <algorithm>

// BUG: comparator sorts by start (a[0]), so the greedy exchange argument no longer holds
int non_overlapping_intervals(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end(),
        [](const std::vector<int>& a, const std::vector<int>& b) { return a[0] < b[0]; });
    std::size_t kept = 0;
    int wall = 0;
    for (const std::vector<int>& iv : intervals) {
        if (kept == 0 || iv[0] >= wall) {
            wall = iv[1];
            ++kept;
        }
    }
    return static_cast<int>(intervals.size() - kept);
}

int main() {
    std::vector<std::vector<int>> x = {{1, 9}, {2, 3}, {3, 4}};
    // sorted by start it keeps only [1,9] and removes 2; the correct answer is 1
    // (drop [1,9], leaving [2,3] and [3,4] disjoint).
    assert(non_overlapping_intervals(x) == 2);
    return 0;
}
