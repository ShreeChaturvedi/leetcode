// PITFALL PROOF: restarts on a negative element instead of a net-negative prefix. Compiles clean, wrong result.
// The restart must key off the accumulated prefix cur, not the current element.
#include <vector>
#include <algorithm>
#include <cassert>

// BUG: a lone negative inside a strong positive run should be absorbed, this throws the run away
int max_subarray(const std::vector<int>& nums) {
    int cur = nums[0];
    int best = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        if (nums[i] < 0) {
            cur = nums[i];              // restart on a negative element
        } else {
            cur = cur + nums[i];
        }
        best = std::max(best, cur);
    }
    return best;
}

int main() {
    // [4,-1,2,1] sums to 6, but dumping the run at the -1 leaves only 4
    assert(max_subarray({4, -1, 2, 1}) == 4);
    return 0;
}
