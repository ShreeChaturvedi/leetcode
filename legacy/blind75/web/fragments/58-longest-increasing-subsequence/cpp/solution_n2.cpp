#include <cassert>
#include <vector>
#include <algorithm>
#include <cstddef>

// dp[i] = length of the longest increasing subsequence ending at i
int length_of_lis(const std::vector<int>& nums) {
    std::size_t n = nums.size();
    std::vector<int> dp(n, 1);
    int best = n == 0 ? 0 : 1;
    for (std::size_t i = 1; i < n; ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            if (nums[j] < nums[i]) {
                dp[i] = std::max(dp[i], dp[j] + 1);
            }
        }
        best = std::max(best, dp[i]);
    }
    return best;
}

int main() {
    assert(length_of_lis({10, 9, 2, 5, 3, 7, 101, 18}) == 4);   // e.g. 2,5,7,18
    assert(length_of_lis({0, 1, 0, 3, 2, 3}) == 4);             // 0,1,2,3
    assert(length_of_lis({7, 7, 7, 7}) == 1);                   // strictly increasing
    assert(length_of_lis({}) == 0);                             // empty
    assert(length_of_lis({5}) == 1);                            // single element
    assert(length_of_lis({4, 3, 2, 1}) == 1);                   // strictly decreasing
    return 0;
}
