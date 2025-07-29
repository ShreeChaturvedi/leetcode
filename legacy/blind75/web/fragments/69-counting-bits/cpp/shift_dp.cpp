#include <cassert>
#include <vector>
#include <cstddef>

// bits[i] = number of 1-bits in i, built from the already-known half i >> 1.
std::vector<int> count_bits(int n) {
    std::vector<int> bits(n + 1, 0);
    for (std::size_t i = 1; i < bits.size(); ++i) {
        bits[i] = bits[i >> 1] + (i & 1);
    }
    return bits;
}

int main() {
    assert((count_bits(2) == std::vector<int>{0, 1, 1}));
    assert((count_bits(5) == std::vector<int>{0, 1, 1, 2, 1, 2}));
    assert((count_bits(8) == std::vector<int>{0, 1, 1, 2, 1, 2, 2, 3, 1}));
    assert((count_bits(0) == std::vector<int>{0}));   // edge: only bits[0]
    return 0;
}
