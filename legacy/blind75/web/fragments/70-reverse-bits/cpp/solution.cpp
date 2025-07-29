#include <cassert>

// unsigned int is 32 bits wide on this platform; loop a fixed 32 times, low bit first
unsigned int reverse_bits(unsigned int n) {
    unsigned int result = 0;
    for (int i = 0; i < 32; ++i) {
        result <<= 1;              // open the low slot
        result |= n & 1;           // drop in n's low bit
        n >>= 1;                   // peel that bit off n
    }
    return result;
}

int main() {
    assert(reverse_bits(43261596u) == 964176192u);
    assert(reverse_bits(4294967293u) == 3221225471u);
    assert(reverse_bits(0u) == 0u);
    assert(reverse_bits(1u) == 2147483648u);              // low bit -> high bit
    assert(reverse_bits(4294967295u) == 4294967295u);     // all ones, a palindrome
    return 0;
}
