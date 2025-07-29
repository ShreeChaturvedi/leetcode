// PITFALL PROOF: sibling relation missing its + 1. Compiles clean, wrong result.
// i & (i - 1) clears the lowest set bit, so its count is one fewer. Without + 1 every
// entry collapses toward zero.
#include <cassert>
#include <vector>
#include <cstddef>

std::vector<int> count_bits(int n) {
    std::vector<int> bits(n + 1, 0);
    for (std::size_t i = 1; i < bits.size(); ++i) {
        bits[i] = bits[i & (i - 1)];        // BUG: dropped the + 1
    }
    return bits;
}

int main() {
    // every value stays 0: bits[1] = bits[0] = 0 (should be 1), and it cascades
    assert((count_bits(5) == std::vector<int>{0, 0, 0, 0, 0, 0}));
    return 0;
}
