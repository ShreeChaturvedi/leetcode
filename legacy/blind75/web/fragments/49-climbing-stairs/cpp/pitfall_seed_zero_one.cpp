// PITFALL PROOF: seeds the pair like plain fibonacci (0, 1). Compiles clean, wrong result.
// The bug is off-by-one: prev = 0 makes the run 1, 1, 2, 3, 5 = fib(n), one slot short of
// ways(n). Seed both to 1 instead, since step 0 and step 1 each have exactly one way.
#include <cassert>

int climb_stairs(int n) {
    int prev = 0;                 // BUG: "fib starts at 0", shifts the whole sequence
    int cur = 1;
    for (int i = 2; i <= n; ++i) {
        int next = prev + cur;
        prev = cur;
        cur = next;
    }
    return cur;
}

int main() {
    assert(climb_stairs(1) == 1);   // correct only by luck: loop skipped, cur = 1
    assert(climb_stairs(2) == 1);   // wrong, the real answer is 2
    assert(climb_stairs(5) == 5);   // wrong, the real answer is 8
    return 0;
}
