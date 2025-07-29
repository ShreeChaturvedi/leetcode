// PITFALL PROOF: the inner membership test scans the vector with std::find, not the set.
// RESULT correct, but each probe is O(n), so the whole thing degrades to O(n^2).
#include <cassert>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cstddef>

std::size_t longest_consecutive(const std::vector<int>& nums) {
    std::unordered_set<int> set(nums.begin(), nums.end());
    std::size_t best = 0;
    for (int n : set) {
        if (set.contains(n - 1)) continue;
        int length = 1;
        // BUG: linear scan of nums instead of set.contains(n + length)
        while (std::find(nums.begin(), nums.end(), n + length) != nums.end()) ++length;
        best = std::max(best, static_cast<std::size_t>(length));
    }
    return best;
}

int main() {
    assert(longest_consecutive({100, 4, 200, 1, 3, 2}) == 4u);
    assert(longest_consecutive({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}) == 9u);
    return 0;
}
