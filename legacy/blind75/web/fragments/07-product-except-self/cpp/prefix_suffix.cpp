#include <cassert>
#include <vector>
#include <cstddef>

// Prefix pass: out[i] = product of nums[0..i-1] (everything left of i).
// Suffix pass: multiply in a running product of nums[i+1..n-1] (everything right of i).
// O(n) time, O(1) extra space (output array plus one scalar, no division).
std::vector<int> product_except_self(const std::vector<int>& nums) {
    std::vector<int> out;
    out.reserve(nums.size());
    out.push_back(1);                                  // nothing left of index 0
    for (std::size_t i = 1; i < nums.size(); ++i)
        out.push_back(nums[i - 1] * out.back());       // extend the left product

    int right = 1;                                     // running product of the right side
    for (std::size_t i = nums.size(); i-- > 0; ) {     // n-1 .. 0, no size_t underflow
        out[i] *= right;                               // fold in everything right of i
        right *= nums[i];                              // extend right to include i
    }
    return out;
}

int main() {
    assert((product_except_self({1, 2, 3, 4}) == std::vector<int>{24, 12, 8, 6}));
    assert((product_except_self({2, 3, 4, 5}) == std::vector<int>{60, 40, 30, 24}));
    // one zero: only its own slot survives
    assert((product_except_self({1, 0, 3}) == std::vector<int>{0, 3, 0}));
    // two zeros: everything collapses to zero
    assert((product_except_self({0, 0, 5}) == std::vector<int>{0, 0, 0}));
    // negatives and a zero, the classic case division cannot handle
    assert((product_except_self({-1, 1, 0, -3, 3}) == std::vector<int>{0, 0, 9, 0, 0}));
    // two elements
    assert((product_except_self({7, 3}) == std::vector<int>{3, 7}));
    return 0;
}
