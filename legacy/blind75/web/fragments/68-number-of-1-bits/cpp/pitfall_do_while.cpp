// PITFALL PROOF: do-while runs one drop before checking, so n = 0 returns 1.
#include <cassert>

// BUG: the do-while body executes before testing n, overcounting the zero input.
int count_set_bits(unsigned int n) {
    int count = 0;
    do {
        n &= n - 1;
        ++count;
    } while (n != 0);
    return count;
}

int main() {
    assert(count_set_bits(0u) == 1);             // WRONG: the answer for 0 is 0
    assert(count_set_bits(0b1011u) == 3);        // nonzero inputs happen to be fine
    return 0;
}
