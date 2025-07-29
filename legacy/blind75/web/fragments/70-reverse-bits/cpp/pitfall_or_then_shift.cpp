// PITFALL PROOF: ors the bit in before shifting, so every placed bit is shifted
// one extra time. The whole answer comes out shifted left by one, top bit lost.
#include <cassert>

// the correct fixed-32 reversal, for comparison
unsigned int ref(unsigned int n) {
    unsigned int r = 0;
    for (int i = 0; i < 32; ++i) { r <<= 1; r |= n & 1; n >>= 1; }
    return r;
}

// BUG: or first, then shift
unsigned int reverse_bits(unsigned int n) {
    unsigned int result = 0;
    for (int i = 0; i < 32; ++i) {
        result |= n & 1;          // or first...
        result <<= 1;             // ...then shift
        n >>= 1;
    }
    return result;
}

int main() {
    assert(reverse_bits(1u) == 0u);            // the lone bit is shifted 32 times, off the top
    assert(ref(1u) == 2147483648u);
    assert(reverse_bits(1u) != ref(1u));
    return 0;
}
