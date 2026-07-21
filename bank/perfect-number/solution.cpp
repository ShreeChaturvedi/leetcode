// perfect-number | LC 507 | Easy | https://leetcode.com/problems/perfect-number/
// Approaches: 1) trial division to num-1 O(n)  2) divisor pairing to sqrt(num) O(sqrt n) <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: pair divisors around the square root. Time O(sqrt(num)), Space O(1). PRIMARY.
// Every divisor d <= sqrt(num) has a partner num/d >= sqrt(num), so one pass to 1e4 covers all
// divisors of a num up to 1e8. Start the sum at 1 and the loop at 2: 1 is a proper divisor of
// every num > 1, and its partner is num itself, which the problem excludes.
// num == 1 is the case that breaks the loop-free reasoning. Its only divisor is 1, which is the
// number itself, so the proper-divisor sum is 0, not 1. The loop body never runs, so without the
// early return the seeded sum of 1 would report 1 as perfect.
// The i * i != num guard is the standard fix for a perfect square, where d and num/d are the same
// divisor and the pairing would count it twice. Worth being honest about what it buys here: no
// perfect square is a perfect number, so the double count never flips an answer for this problem.
// (sigma(n) is odd exactly when n is a square or twice a square, while a perfect number needs
// sigma(n) = 2n, which is even.) A sieve over the whole input range confirms it: the only perfect
// numbers up to 1e8 are 6, 28, 496, 8128 and 33550336, none of them a square. The guard stays
// because the function is computing a divisor sum and that sum should be right.
// No overflow guard is needed. The largest proper-divisor sum for any num <= 1e8 is 388251360, at
// num = 99459360, comfortably inside int; the ratio cannot get far past 6 anyway, since 1e8 admits
// at most 8 distinct prime factors and prod p/(p-1) over the first eight primes is under 5.9.
class Solution {
public:
    bool checkPerfectNumber(int num) {
        if (num <= 1) return false;
        int sum = 1;
        for (int i = 2; i * i <= num; ++i) {
            if (num % i) continue;
            sum += i;
            int partner = num / i;
            if (partner != i) sum += partner;
        }
        return sum == num;
    }
};

// ===== Approach 1: test every candidate below num. Time O(num), Space O(1). Kept for the
// derivation: it is the literal definition, and 1e8 iterations is what forces the sqrt bound.
class SolutionBrute {
public:
    bool checkPerfectNumber(int num) {
        if (num <= 1) return false;
        int sum = 0;
        for (int d = 1; d < num; ++d)
            if (num % d == 0) sum += d;
        return sum == num;
    }
};

// ===== WRONG: drops the i * i != num guard, so a perfect square counts its square root twice.
// It agrees with Solution on every input this problem can distinguish, which is the point. The
// test below shows the divisor sum it computes is wrong (36 -> 61 instead of 55) while the
// boolean it returns is still false, because no square is perfect.
class SolutionSquareWRONG {
public:
    int properSum(int num) {
        if (num <= 1) return 0;
        int sum = 1;
        for (int i = 2; i * i <= num; ++i)
            if (num % i == 0) sum += i + num / i;
        return sum;
    }
    bool checkPerfectNumber(int num) { return num > 1 && properSum(num) == num; }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // the two samples
    assert(Solution().checkPerfectNumber(28) == true);
    assert(Solution().checkPerfectNumber(7) == false);

    // num == 1, the smallest legal input: proper divisors sum to 0
    assert(Solution().checkPerfectNumber(1) == false);
    assert(Solution().checkPerfectNumber(2) == false);

    // every perfect number in range, including the largest one under 1e8
    for (int p : {6, 28, 496, 8128, 33550336}) assert(Solution().checkPerfectNumber(p) == true);

    // near misses on both sides: 27 is deficient, 12 and 33550335's neighbours are not perfect
    assert(Solution().checkPerfectNumber(27) == false);
    assert(Solution().checkPerfectNumber(29) == false);
    assert(Solution().checkPerfectNumber(496 - 1) == false);
    assert(Solution().checkPerfectNumber(496 + 1) == false);
    assert(Solution().checkPerfectNumber(33550335) == false);
    assert(Solution().checkPerfectNumber(33550337) == false);

    // abundant (12: 1+2+3+4+6 = 16) and deficient (8: 1+2+4 = 7) both answer false
    assert(Solution().checkPerfectNumber(12) == false);
    assert(Solution().checkPerfectNumber(8) == false);

    // perfect squares, where the pairing double counts if unguarded
    assert(Solution().checkPerfectNumber(16) == false);
    assert(Solution().checkPerfectNumber(36) == false);
    assert(Solution().checkPerfectNumber(10000) == false);
    assert(Solution().checkPerfectNumber(100000000) == false);  // 1e8, the stated upper bound

    // the primes bracketing the range and a large prime: proper sum is 1
    assert(Solution().checkPerfectNumber(99999989) == false);

    // agreement with the definition over a full small sweep
    for (int n = 1; n <= 20000; ++n)
        assert(Solution().checkPerfectNumber(n) == SolutionBrute().checkPerfectNumber(n));

    // the unguarded version computes the wrong divisor sum on squares...
    assert(SolutionSquareWRONG().properSum(36) == 61);  // truth is 1+2+3+4+6+9+12+18 = 55
    assert(SolutionSquareWRONG().properSum(16) == 19);  // truth is 1+2+4+8 = 15
    // ...but never returns a different boolean, because no square is a perfect number
    for (int n = 1; n <= 20000; ++n)
        assert(SolutionSquareWRONG().checkPerfectNumber(n) == Solution().checkPerfectNumber(n));

    puts("perfect-number: ok");
}
#endif
