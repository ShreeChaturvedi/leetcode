// PITFALL PROOF: the running suffix seeded with 0 instead of 1. Compiles clean,
// wrong result. 0 is the additive identity, but a product's identity is 1.
#include <cassert>
#include <vector>
#include <cstddef>

std::vector<int> product_bad_seed(const std::vector<int>& nums) {
    std::vector<int> out;
    out.reserve(nums.size());
    out.push_back(1);
    for (std::size_t i = 1; i < nums.size(); ++i)
        out.push_back(nums[i - 1] * out.back());

    int right = 0;                                     // BUG: should seed at 1
    for (std::size_t i = nums.size(); i-- > 0; ) {
        out[i] *= right;
        right *= nums[i];
    }
    return out;
}

int main() {
    // right = 0 multiplies straight through every cell, zeroing the whole answer
    assert((product_bad_seed({1, 2, 3, 4}) == std::vector<int>{0, 0, 0, 0}));
    return 0;
}
