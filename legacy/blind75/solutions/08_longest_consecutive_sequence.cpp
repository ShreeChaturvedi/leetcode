#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cstddef>

// Dump into a set, then only expand from a run's START (n-1 absent). O(n) time, O(n) space.
// O(n) argument: the inner while runs only for run-starts and visits each element once total,
// so all inner iterations sum to <= n. The (n-1) guard is what prevents O(n^2) re-walking.
std::size_t longest_consec_subseq(const std::vector<int>& nums) {
    std::unordered_set<int> set(nums.begin(), nums.end());   // dedup + O(1) membership
    std::size_t result = 0;

    for (int n : set) {
        if (set.contains(n - 1)) continue;                   // only start at a sequence START
        int length = 1;
        while (set.contains(n + length)) ++length;           // walk up the run
        result = std::max(result, static_cast<std::size_t>(length));
    }
    return result;
}
