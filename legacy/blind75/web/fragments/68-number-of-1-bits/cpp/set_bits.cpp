#include <cassert>

// count set bits, n unsigned so the shifts and loop stay well defined
// n & (n - 1) clears the lowest set bit, one loop pass per set bit
int count_set_bits(unsigned int n) {        // unsigned int is 32-bit here
    int count = 0;
    while (n != 0) {
        n &= n - 1;    // drop the lowest set bit
        ++count;       // one more set bit tallied
    }
    return count;
}

int main() {
    assert(count_set_bits(0u) == 0);                 // edge: no bits set
    assert(count_set_bits(0b1011u) == 3);            // example
    assert(count_set_bits(0b10000000u) == 1);        // example
    assert(count_set_bits(0b10110100u) == 4);        // the animated value, 180
    assert(count_set_bits(4294967295u) == 32);       // all 32 bits set
    assert(count_set_bits(4294967293u) == 31);       // 0xFFFFFFFD, one bit clear
    return 0;
}
