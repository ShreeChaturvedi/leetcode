// PITFALL PROOF: the division shortcut. Compiles clean and even matches when
// there are no zeros, which is exactly the trap. A single zero destroys it,
// and the prompt bans division outright.
#include <cassert>
#include <vector>
#include <cstddef>

std::vector<int> product_by_division(const std::vector<int>& nums) {
    int total = 1;
    for (const int x : nums) total *= x;               // whole-array product
    std::vector<int> out(nums.size());
    for (std::size_t i = 0; i < nums.size(); ++i)
        out[i] = total / nums[i];                      // undefined when nums[i] == 0
    return out;
}

int main() {
    // no zeros: it happens to agree with the real answer, hiding the flaw
    assert((product_by_division({1, 2, 3, 4}) == std::vector<int>{24, 12, 8, 6}));

    // a single zero drives the whole-array product to 0, so total / nums[i] is 0
    // for every nonzero slot and 0 / 0 at the zero itself is undefined.
    int total = 1;
    for (const int x : std::vector<int>{1, 0, 3}) total *= x;
    assert(total == 0);   // the formula can no longer recover [0, 3, 0]
    return 0;
}
