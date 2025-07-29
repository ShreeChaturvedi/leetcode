#include <cassert>

// add a and b without + or -, run in unsigned so the left shift stays well defined
// a ^ b sums each column, (a & b) << 1 is the carry to fold in next
int get_sum(int a, int b) {
    unsigned int x = a;                     // unsigned int is 32-bit here
    unsigned int y = b;
    while (y != 0) {
        unsigned int carry = (x & y) << 1;  // shared bits, shifted up one
        x = x ^ y;                          // sum with no carries
        y = carry;                          // fold the carry in next pass
    }
    return static_cast<int>(x);             // two's complement wraps back
}

int main() {
    assert(get_sum(11, 5) == 16);
    assert(get_sum(2, 3) == 5);
    assert(get_sum(-2, 3) == 1);            // negatives just work in two's complement
    assert(get_sum(0, 0) == 0);             // edge: nothing to carry, loop body never runs
    assert(get_sum(-1, 1) == 0);
    assert(get_sum(-7, -8) == -15);         // both negative
    assert(get_sum(1000, -1000) == 0);
    return 0;
}
