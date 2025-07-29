// PITFALL: runs x = x ^ y before computing the carry, so the carry reads the
// already-overwritten x. Compiles clean, returns the wrong sum. Isolated bug only.
#include <cassert>

int get_sum(int a, int b) {
    unsigned int x = a;
    unsigned int y = b;
    while (y != 0) {
        x = x ^ y;                          // sum first, x is now clobbered
        unsigned int carry = (x & y) << 1;  // carry reads the new x, wrong operand
        y = carry;
    }
    return static_cast<int>(x);
}

int main() {
    // correct answer is 16; reading the stale x makes it return 6
    assert(get_sum(11, 5) == 6);
    return 0;
}
