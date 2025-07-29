// PITFALL PROOF: unsigned reverse loop with i >= 0. This is the intended bug and
// it does NOT compile clean under -Wextra -Werror: -Wtype-limits flags the
// comparison of an unsigned value >= 0 as always true. Drop -Werror and it
// loops forever instead, since i wraps to SIZE_MAX after 0 and reads out of bounds.
// Fix: count down with i-- > 0, or walk a signed int.
#include <vector>
#include <cstddef>

std::vector<int> product_unsigned_loop(std::vector<int> out, const std::vector<int>& nums) {
    int right = 1;
    for (std::size_t i = nums.size() - 1; i >= 0; --i) {   // never terminates
        out[i] *= right;
        right *= nums[i];
    }
    return out;
}

int main() {
    return 0;   // never runs the loop above: it cannot terminate
}
