// PITFALL PROOF: seeds missing with 0 instead of n, so index n is never folded.
// Compiles clean, returns a wrong value (the true answer xor n).
#include <cassert>
#include <vector>
#include <cstddef>

// BUG: missing seeded with 0. The loop folds indices 0..n-1 and every value,
// but index n itself is never xored in. The range is 0..n inclusive, so the
// missing index can be n. Seed with nums.size() instead.
int missing_number(const std::vector<int>& nums) {
    unsigned int missing = 0;                    // BUG: should seed with nums.size() (index n)
    for (std::size_t i = 0; i < nums.size(); ++i) {
        missing ^= static_cast<unsigned int>(i);
        missing ^= static_cast<unsigned int>(nums[i]);
    }
    return static_cast<int>(missing);
}

int main() {
    // true answer is 2; without folding index 3 the result is 2 xor 3 = 1
    assert(missing_number({3, 0, 1}) == 1);
    // when the missing value IS n the bug is loudest: true answer 2, result 2 xor 2 = 0
    assert(missing_number({0, 1}) == 0);
    return 0;
}
