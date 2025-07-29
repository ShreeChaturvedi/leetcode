// PITFALL PROOF: signed input plus arithmetic >> spins forever on negatives.
// The buggy function is only called on a non-negative value (a negative one
// would hang). A bounded harness below proves the hang is real without hanging.
#include <cassert>

// BUG: signed n. On negative input the sign bit refills on every >>, so n
// never reaches 0 and the while loop never terminates. Take unsigned int.
int count_set_bits(int n) {          // signed
    int count = 0;
    while (n != 0) {
        count += n & 1;
        n >>= 1;                     // arithmetic shift refills the sign bit
    }
    return count;
}

int main() {
    assert(count_set_bits(0b1011) == 3);        // fine while the input stays non-negative

    // A negative input would spin forever. Show it without hanging: n stays nonzero.
    int n = -8;
    int guard = 0;
    while (n != 0 && guard < 1000) {
        n >>= 1;
        ++guard;
    }
    assert(guard == 1000);                       // never reached 0 -> the real loop spins
    return 0;
}
