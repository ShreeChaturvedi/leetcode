// PITFALL PROOF: recounts every number from scratch. Correct output, wrong complexity.
// This is the intended issue: O(n log n) instead of the O(n) the dp gives by reusing i >> 1.
#include <cassert>
#include <vector>
#include <cstddef>

std::vector<int> count_bits(int n) {
    std::vector<int> bits(n + 1, 0);
    for (std::size_t i = 0; i < bits.size(); ++i) {
        int x = static_cast<int>(i), c = 0;
        while (x) { c += x & 1; x >>= 1; }   // popcount of i, from zero every time
        bits[i] = c;
    }
    return bits;
}

int main() {
    // output is right, only the running time is worse (O(n log n))
    assert((count_bits(8) == std::vector<int>{0, 1, 1, 2, 1, 2, 2, 3, 1}));
    return 0;
}
