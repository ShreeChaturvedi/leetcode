// PITFALL PROOF: O(n^2) inner loop missing the nums[j] < nums[i] guard. Compiles, wrong.
// Without the guard every earlier element extends the chain regardless of order, so dp[i]
// becomes i + 1 and the answer collapses to n.
#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

int length_of_lis(const std::vector<int>& nums) {
    std::size_t n = nums.size();
    std::vector<int> dp(n, 1);
    int best = n == 0 ? 0 : 1;
    for (std::size_t i = 1; i < n; ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            dp[i] = std::max(dp[i], dp[j] + 1);   // BUG: no nums[j] < nums[i] guard
        }
        best = std::max(best, dp[i]);
    }
    return best;
}

int main() {
    // the real LIS length is 4, but with no guard every element chains and the answer is n = 8.
    assert(length_of_lis({10, 9, 2, 5, 3, 7, 101, 18}) == 8);
    assert(length_of_lis({10, 9, 2, 5, 3, 7, 101, 18}) != 4);
    return 0;
}
