// PITFALL PROOF: top-down recursion with no cache. Compiles clean and returns the CORRECT
// answer, but every call re-solves the same subtrees, so the work branches to O(2^n) and
// times out near n = 45. The point: same answer, exponential cost. Memoize each n, or carry
// the two rolling values bottom up, to collapse it to O(n).
#include <cassert>

int climb_stairs(int n) {
    if (n <= 2) {
        return n;                                        // 1 way for step 1, 2 for step 2
    }
    return climb_stairs(n - 1) + climb_stairs(n - 2);    // re-solves from scratch, no cache
}

int main() {
    assert(climb_stairs(1) == 1);        // correct, just slow
    assert(climb_stairs(2) == 2);
    assert(climb_stairs(3) == 3);
    assert(climb_stairs(5) == 8);
    assert(climb_stairs(20) == 10946);   // still fast here, but the tree is already huge
    return 0;
}
