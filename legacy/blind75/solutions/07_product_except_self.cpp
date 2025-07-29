#include <vector>
#include <cstddef>

// Prefix pass: result[i] = product of nums[0..i-1].
// Suffix pass: multiply in a running product of nums[i+1..n-1].
// O(n) time, O(1) extra space (output array + one scalar; no division).
std::vector<int> product_except_self(const std::vector<int>& nums) {
    std::vector<int> result;
    result.reserve(nums.size());

    result.push_back(1);
    for (std::size_t i = 1; i < nums.size(); ++i)
        result.push_back(nums[i - 1] * result.back());

    int right = 1;
    for (std::size_t i = nums.size(); i-- > 0; ) {   // n-1 .. 0, no size_t underflow
        result[i] *= right;
        right *= nums[i];
    }

    return result;
}
