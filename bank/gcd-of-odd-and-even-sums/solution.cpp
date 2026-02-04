// gcd-of-odd-and-even-sums | LC 3658 | Easy | https://leetcode.com/problems/gcd-of-odd-and-even-sums/
// Approaches: 1) closed form, the answer is n  <- primary  2) sum both series and take gcd, O(n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: closed form. Time O(1), Space O(1). PRIMARY.
//
// The first n odd numbers sum to n^2: 1 + 3 + ... + (2n-1) = 2*(n(n+1)/2) - n = n^2.
// The first n even numbers sum to n(n+1): 2 + 4 + ... + 2n = 2*(n(n+1)/2) = n(n+1).
// So gcd(n^2, n(n+1)) = n * gcd(n, n+1) = n, because consecutive integers are coprime.
//
// No overflow anywhere: n <= 1000, so the larger of the two sums is 1000 * 1001 = 1,001,000, three
// orders of magnitude below INT_MAX. Nothing here needs a 64-bit intermediate, and the primary
// does not even form the sums.
class Solution {
public:
    int gcdOfOddEvenSums(int n) {
        return n;
    }
};

// ===== Approach 2: actually build both sums and run Euclid. Time O(n) for the loops (O(1) if you
// use the closed forms), Space O(1). Kept as the derivation and as the oracle: it is what you
// write before noticing the identity, and it is what the test below checks the one-liner against
// across the entire input range.
class SolutionDirect {
public:
    int gcdOfOddEvenSums(int n) {
        int sumOdd = 0, sumEven = 0;
        for (int k = 1; k <= n; ++k) {
            sumOdd += 2 * k - 1;
            sumEven += 2 * k;
        }
        return gcd(sumOdd, sumEven);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // the two examples from the statement, with the sums spelled out
    assert(1 + 3 + 5 + 7 == 16 && 2 + 4 + 6 + 8 == 20 && gcd(16, 20) == 4);
    assert(Solution().gcdOfOddEvenSums(4) == 4);
    assert(1 + 3 + 5 + 7 + 9 == 25 && 2 + 4 + 6 + 8 + 10 == 30 && gcd(25, 30) == 5);
    assert(Solution().gcdOfOddEvenSums(5) == 5);

    // n = 1, the smallest legal input: gcd(1, 2) = 1
    assert(SolutionDirect().gcdOfOddEvenSums(1) == 1);
    assert(Solution().gcdOfOddEvenSums(1) == 1);

    // n = 1000, the stated upper bound. Also pins the sums so the "this could overflow" worry is
    // settled in the file rather than argued about: 10^6 and 1,001,000 both fit an int easily.
    assert(Solution().gcdOfOddEvenSums(1000) == 1000);
    assert(SolutionDirect().gcdOfOddEvenSums(1000) == 1000);

    // the closed form against the direct computation across the whole legal range, plus the two
    // series identities the derivation rests on
    for (int n = 1; n <= 1000; ++n) {
        assert(Solution().gcdOfOddEvenSums(n) == n);
        assert(SolutionDirect().gcdOfOddEvenSums(n) == n);
        long long sumOdd = 0, sumEven = 0;
        for (int k = 1; k <= n; ++k) { sumOdd += 2 * k - 1; sumEven += 2 * k; }
        assert(sumOdd == 1LL * n * n);
        assert(sumEven == 1LL * n * (n + 1));
        assert(sumEven <= 1001000LL && sumOdd <= 1000000LL);   // both well inside int
        assert(gcd(sumOdd, sumEven) == n);
    }

    puts("gcd-of-odd-and-even-sums: ok");
}
#endif
