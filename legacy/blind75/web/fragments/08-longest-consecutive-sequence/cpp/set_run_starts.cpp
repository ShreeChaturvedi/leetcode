#include <cassert>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cstddef>

// Dump into a set, expand only from a run's START (predecessor absent). O(n) time, O(n) space.
// O(n) argument: the inner while runs only for run-starts and each value is visited once total,
// so all inner steps sum to <= n. The (n - 1) guard is what prevents O(n^2) re-walking.
std::size_t longest_consecutive(const std::vector<int>& nums) {
    std::unordered_set<int> set(nums.begin(), nums.end());   // dedup + O(1) membership
    std::size_t best = 0;
    for (int n : set) {
        if (set.contains(n - 1)) continue;                   // only expand from a run's START
        int length = 1;
        while (set.contains(n + length)) ++length;           // walk the run upward
        best = std::max(best, static_cast<std::size_t>(length));
    }
    return best;
}

int main() {
    assert(longest_consecutive({100, 4, 200, 1, 3, 2}) == 4u);
    assert(longest_consecutive({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}) == 9u);   // duplicate 0
    assert(longest_consecutive({}) == 0u);                                // empty edge
    assert(longest_consecutive({5}) == 1u);                               // single value
    assert(longest_consecutive({1, 2, 0, 1}) == 3u);                      // dup plus run 0,1,2
    assert(longest_consecutive({-3, -2, -1, 0}) == 4u);                   // negatives
    return 0;
}
