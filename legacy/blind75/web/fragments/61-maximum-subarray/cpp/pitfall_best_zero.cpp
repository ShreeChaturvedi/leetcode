// PITFALL PROOF: seeds the answer at 0 instead of nums[0]. Compiles clean, wrong result.
// On an all-negative array every subarray sum is negative, so best never climbs above 0.
#include <vector>
#include <algorithm>
#include <cassert>

// BUG: best starts at 0, a sum no non-empty subarray can reach when all values are negative
int max_subarray(const std::vector<int>& nums) {
    int best = 0;
    int cur = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        int x = nums[i];
        cur = std::max(x, cur + x);
        best = std::max(best, cur);
    }
    return best;
}

int main() {
    // largest element is -1, but seeding best at 0 hands back a sum nothing achieves
    assert(max_subarray({-3, -1, -2}) == 0);
    return 0;
}
