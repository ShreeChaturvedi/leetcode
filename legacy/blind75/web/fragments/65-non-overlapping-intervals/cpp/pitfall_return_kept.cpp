// PITFALL PROOF: returns the count kept instead of n - kept. Compiles clean, wrong result.
// kept is how many stay; the question asks how many to erase.
#include <cassert>
#include <vector>
#include <algorithm>

// BUG: returns kept, not intervals.size() - kept
int non_overlapping_intervals(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end(),
        [](const std::vector<int>& a, const std::vector<int>& b) { return a[1] < b[1]; });
    std::size_t kept = 0;
    int wall = 0;
    for (const std::vector<int>& iv : intervals) {
        if (kept == 0 || iv[0] >= wall) {
            wall = iv[1];
            ++kept;
        }
    }
    return static_cast<int>(kept);
}

int main() {
    std::vector<std::vector<int>> x = {{1, 2}, {2, 3}, {3, 4}, {1, 3}};
    // keeps 3 of 4; the answer is the removed count 4 - 3 = 1, but this returns 3.
    assert(non_overlapping_intervals(x) == 3);
    return 0;
}
