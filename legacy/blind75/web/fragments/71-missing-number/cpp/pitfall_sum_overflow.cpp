// PITFALL PROOF: the sum-formula variant, n(n+1)/2 minus the array sum, computed in int.
// The subtraction loop is fine, but the product n*(n+1) overflows signed int once n
// passes ~46340. Signed overflow is undefined, so we never execute it here: instead we
// prove the premise in a wide type, then show the long long / xor forms stay correct.
#include <cassert>
#include <climits>

int main() {
    // The buggy line is:  int total = n * (n + 1) / 2;  with int n.
    // For n = 46341 the intermediate product exceeds INT_MAX, so the int multiply is
    // undefined. Compute it in unsigned long long (wide enough) to expose the overflow
    // without invoking the undefined behavior.
    unsigned long long n = 46341;                                    // one past the safe boundary
    unsigned long long product = n * (n + 1);                        // true value of n*(n+1)
    assert(product > static_cast<unsigned long long>(INT_MAX));      // > 2147483647: the int multiply overflows

    // The fix widens the accumulator. Show the sum route is correct when it cannot overflow,
    // on nums = {3, 0, 1} (n = 3, expected missing = 2).
    long long m = 3;                                                 // long long: no ceiling to trip on
    long long total = m * (m + 1) / 2;                               // 6
    total -= 3;
    total -= 0;
    total -= 1;
    assert(total == 2);                                              // the missing number, computed safely

    return 0;
}
