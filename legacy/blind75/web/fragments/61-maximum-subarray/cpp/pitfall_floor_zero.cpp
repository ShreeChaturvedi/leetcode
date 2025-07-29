// PITFALL PROOF: floors the running sum at 0 instead of restarting at x. Compiles clean, wrong result.
// Flooring cur at 0 restarts the run with an empty prefix, but the subarray must be non-empty.
#include <vector>
#include <algorithm>
#include <cassert>

// BUG: max(0, cur + x) restarts at nothing, so cur can never go negative and best is dragged up to 0
int max_subarray(const std::vector<int>& nums) {
    int best = nums[0];
    int cur = 0;
    for (const int x : nums) {
        cur = std::max(0, cur + x);
        best = std::max(best, cur);
    }
    return best;
}

int main() {
    // answer is -1, but the empty-prefix floor lets best reach 0 on all-negative input
    assert(max_subarray({-3, -1, -2}) == 0);
    return 0;
}
