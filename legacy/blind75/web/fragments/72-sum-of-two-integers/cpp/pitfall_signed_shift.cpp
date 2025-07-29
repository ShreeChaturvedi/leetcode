// PITFALL: loops on signed int. Compiles, but (a & b) << 1 is undefined behavior
// whenever a & b is negative (both operands share the sign bit). Isolated bug only.
#include <cassert>

int get_sum(int a, int b) {
    while (b != 0) {
        int carry = (a & b) << 1;   // UB when a & b is negative
        a = a ^ b;
        b = carry;
    }
    return a;
}

int main() {
    // non-negative operands never make a & b negative, so this path is fine:
    assert(get_sum(11, 5) == 16);
    // get_sum(-1, -1) would left-shift a negative int -> undefined behavior. Not exercised.
    return 0;
}
