// PITFALL PROOF: loops until n == 0, so leading zero bits never get their shifts.
// Compiles clean, wrong result whenever n has any high zero bits.
#include <cassert>

// the correct fixed-32 reversal, for comparison
unsigned int ref(unsigned int n) {
    unsigned int r = 0;
    for (int i = 0; i < 32; ++i) { r <<= 1; r |= n & 1; n >>= 1; }
    return r;
}

// BUG: stops the moment n hits 0, short of 32 shifts
unsigned int reverse_bits(unsigned int n) {
    unsigned int result = 0;
    while (n != 0) {               // stops at the first all-zero tail
        result <<= 1;
        result |= n & 1;
        n >>= 1;
    }
    return result;
}

int main() {
    assert(reverse_bits(1u) == 1u);            // one shift only, stays in the low slot
    assert(ref(1u) == 2147483648u);            // the real answer
    assert(reverse_bits(1u) != ref(1u));
    return 0;
}
