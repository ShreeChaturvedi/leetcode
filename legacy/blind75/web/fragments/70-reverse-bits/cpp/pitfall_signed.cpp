// PITFALL PROOF: signed int. The right shift is arithmetic (drags the sign bit),
// and a reversal with the top bit set comes back as a negative number.
#include <cassert>

// the correct unsigned reversal, for comparison
unsigned int ref(unsigned int n) {
    unsigned int r = 0;
    for (int i = 0; i < 32; ++i) { r <<= 1; r |= n & 1; n >>= 1; }
    return r;
}

// BUG: signed types, result comes back negative for any top-bit-set answer
int reverse_bits(int n) {
    int result = 0;
    for (int i = 0; i < 32; ++i) {
        result <<= 1;
        result |= n & 1;
        n >>= 1;                   // arithmetic shift copies the sign bit
    }
    return result;
}

int main() {
    assert(reverse_bits(3) == -1073741824);          // top bit set -> negative
    assert(reverse_bits(3) < 0);                      // wrong for an unsigned answer
    assert(ref(3u) == 3221225472u);                   // the real answer, same bits, positive
    return 0;
}
