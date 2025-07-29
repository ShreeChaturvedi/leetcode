#include <cassert>
#include <vector>
#include <cstddef>

// nums holds n distinct numbers from 0..n, one is missing
// xor all indices 0..n and all values, equal pairs cancel to 0
int missing_number(const std::vector<int>& nums) {
    unsigned int missing = static_cast<unsigned int>(nums.size());   // unsigned int is 32-bit here, seed = index n
    for (std::size_t i = 0; i < nums.size(); ++i) {
        missing ^= static_cast<unsigned int>(i);                     // fold in index i
        missing ^= static_cast<unsigned int>(nums[i]);               // fold in value nums[i]
    }
    return static_cast<int>(missing);                                // the lone unpaired survivor
}

int main() {
    assert(missing_number({3, 0, 1}) == 2);                          // example
    assert(missing_number({0, 1}) == 2);                             // example, missing is n
    assert(missing_number({9, 6, 4, 2, 3, 5, 7, 0, 1}) == 8);        // example
    assert(missing_number({0}) == 1);                                // edge: single slot, missing is n
    assert(missing_number({1}) == 0);                                // edge: single slot, missing is 0
    return 0;
}
