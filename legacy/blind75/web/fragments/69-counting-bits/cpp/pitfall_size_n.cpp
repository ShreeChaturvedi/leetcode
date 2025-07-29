// PITFALL PROOF: sizes the table n instead of n + 1. Compiles clean, short array.
// The answer is inclusive of n, so bits[n] is never written and the result is one entry short.
#include <cassert>
#include <vector>
#include <cstddef>

std::vector<int> count_bits(int n) {
    std::vector<int> bits(n, 0);            // BUG: needs n + 1 buckets
    for (std::size_t i = 1; i < bits.size(); ++i) {
        bits[i] = bits[i >> 1] + (i & 1);
    }
    return bits;
}

int main() {
    // n = 5 should give 6 entries [0,1,1,2,1,2]; this drops bits[5] and returns only 5
    assert((count_bits(5) == std::vector<int>{0, 1, 1, 2, 1}));
    return 0;
}
