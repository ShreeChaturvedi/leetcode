// PITFALL PROOF: no start guard, so every member of a run re-walks the whole run. O(n^2).
// The RESULT stays correct (max over all starts), the COMPLEXITY is the bug.
#include <cassert>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cstddef>

std::size_t longest_consecutive(const std::vector<int>& nums) {
    std::unordered_set<int> set(nums.begin(), nums.end());
    std::size_t best = 0;
    for (int n : set) {
        // BUG: missing `if (set.contains(n - 1)) continue;`
        int length = 1;
        while (set.contains(n + length)) ++length;
        best = std::max(best, static_cast<std::size_t>(length));
    }
    return best;
}

int main() {
    // still correct, just quadratic: the run 1,2,3,4 is re-walked from 1, 2, 3, and 4.
    assert(longest_consecutive({100, 4, 200, 1, 3, 2}) == 4u);
    assert(longest_consecutive({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}) == 9u);
    return 0;
}
