// count-primes | LC 204 | Medium | https://leetcode.com/problems/count-primes/
// Approaches: 1) trial division per number O(n*sqrt(n))  2) sieve of Eratosthenes O(n log log n)  <- primary
//             3) odds-only sieve: half the memory, half the crossing-out
// C++ only: a Python sieve needs slice assignment on a bytearray to be competitive, same algorithm.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sieve of Eratosthenes. Time O(n log log n), Space O(n) bytes. PRIMARY.
// Two details do the work: only sieve i while i*i < n (a composite below i*i already has a smaller
// factor), and start crossing out AT i*i (every multiple below it was hit by a smaller prime).
class Solution {
public:
    int countPrimes(int n) {
        if (n < 3) return 0;                          // no primes strictly below 2
        vector<char> composite(n, 0);                 // char beats vector<bool>: no bit twiddling
        int count = 0;
        for (long long i = 2; i < n; ++i) {
            if (composite[i]) continue;
            ++count;
            if (i * i >= n) continue;
            for (long long j = i * i; j < n; j += i) composite[j] = 1;
        }
        return count;
    }
};

// ===== Approach 3: odds-only sieve. Same complexity, ~2x less memory and work.
// Index t represents the odd number 2t+3. Counts 2 separately, then only odd candidates.
class SolutionOddSieve {
public:
    int countPrimes(int n) {
        if (n < 3) return 0;
        int m = (n - 2) / 2;                          // how many odd numbers 3,5,7,... are below n
        vector<char> composite(m, 0);
        int count = 1;                                // 2
        for (int t = 0; t < m; ++t) {
            if (composite[t]) continue;
            long long p = 2LL * t + 3;
            ++count;
            // first multiple to cross is p*p, whose index is (p*p - 3) / 2
            for (long long j = (p * p - 3) / 2; j < m; j += p) composite[j] = 1;
        }
        return count;
    }
};

// ===== Approach 1: trial division. Time O(n*sqrt(n)), Space O(1). Dies at n = 5*10^6, kept for the derivation.
class SolutionBrute {
public:
    int countPrimes(int n) {
        int count = 0;
        for (int x = 2; x < n; ++x) {
            bool prime = true;
            for (int d = 2; (long long)d * d <= x; ++d)
                if (x % d == 0) { prime = false; break; }
            count += prime;
        }
        return count;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, int want) {
    assert(Solution().countPrimes(n) == want);
    assert(SolutionOddSieve().countPrimes(n) == want);
    assert(SolutionBrute().countPrimes(n) == want);
}
int main() {
    check(10, 4);                                     // sample 1: 2,3,5,7
    check(0, 0);                                      // sample 2
    check(1, 0);                                      // sample 3
    check(2, 0);                                      // 2 itself is excluded, the boundary people get wrong
    check(3, 1);                                      // now 2 counts
    check(4, 2);
    check(5, 2);                                      // 5 excluded again
    check(1000, 168);
    {                                                 // stress at the stated limit: trial division would crawl
        assert(Solution().countPrimes(5000000) == 348513);
        assert(SolutionOddSieve().countPrimes(5000000) == 348513);
        assert(Solution().countPrimes(1000000) == 78498);
        assert(SolutionOddSieve().countPrimes(1000000) == 78498);
    }
    puts("count-primes: ok");
}
#endif
