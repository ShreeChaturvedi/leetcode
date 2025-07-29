#include <cassert>
#include <vector>
#include <algorithm>

// sort by end, then keep greedily left to right; touching endpoints (start >= wall) do not overlap
int non_overlapping_intervals(std::vector<std::vector<int>>& intervals) {
    std::sort(intervals.begin(), intervals.end(),
        [](const std::vector<int>& a, const std::vector<int>& b) { return a[1] < b[1]; });
    std::size_t kept = 0;
    int wall = 0;                            // end of last kept; unread until kept > 0
    for (const std::vector<int>& iv : intervals) {
        if (kept == 0 || iv[0] >= wall) {    // first interval, or it clears the wall
            wall = iv[1];                    // keep it, push the wall right
            ++kept;
        }
    }
    return static_cast<int>(intervals.size() - kept);
}

int main() {
    std::vector<std::vector<int>> a = {{1, 2}, {2, 3}, {3, 4}, {1, 3}};
    assert(non_overlapping_intervals(a) == 1);

    std::vector<std::vector<int>> b = {{1, 2}, {1, 2}, {1, 2}};
    assert(non_overlapping_intervals(b) == 2);

    std::vector<std::vector<int>> c = {{1, 2}, {2, 3}};
    assert(non_overlapping_intervals(c) == 0);            // touching, keep both

    std::vector<std::vector<int>> d = {{1, 100}, {11, 22}, {1, 11}, {2, 12}};
    assert(non_overlapping_intervals(d) == 2);            // larger mixed case

    std::vector<std::vector<int>> single = {{5, 7}};
    assert(non_overlapping_intervals(single) == 0);       // one interval, nothing to remove

    std::vector<std::vector<int>> empty = {};
    assert(non_overlapping_intervals(empty) == 0);        // edge: empty input

    return 0;
}
