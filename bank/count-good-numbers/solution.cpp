// count-good-numbers | LC 1922 | Medium | https://leetcode.com/problems/count-good-numbers/
// Approaches: 1) closed form 5^ceil(n/2) * 4^floor(n/2) via binary exponentiation O(log n)  <- primary
//             2) exhaustive enumeration of every digit string, O(10^n), test reference only
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count the positions, then fast power. Time O(log n), Space O(1). PRIMARY.
// The positions are independent: an even index may hold any of {0,2,4,6,8} (5 choices) and an odd
// index any of {2,3,5,7} (4 choices). Leading zeros are allowed, so nothing couples the positions and
// the count is a plain product.
//
// Of the indices 0..n-1 there are ceil(n/2) even ones and floor(n/2) odd ones, so the answer is
// 5^ceil(n/2) * 4^floor(n/2) mod 1e9+7. n goes to 10^15, so both the exponent arithmetic and the
// loop counter must be 64-bit: (n+1)/2 written in int overflows, and the exponent itself reaches
// 5*10^14, which is why the power has to be binary rather than a loop.
//
// The modulus needs no Fermat trick here. Nothing is being inverted and the exponent is never reduced
// mod (p-1); it is only the multiplications that need care, and 10^9 * 10^9 < 9.2*10^18 fits in a
// signed 64-bit int, so plain long long is enough with no __int128.
class Solution {
public:
    int countGoodNumbers(long long n) {
        const long long MOD = 1'000'000'007LL;
        auto power = [MOD](long long base, long long exp) {
            long long result = 1;
            base %= MOD;
            while (exp > 0) {
                if (exp & 1) result = result * base % MOD;
                base = base * base % MOD;
                exp >>= 1;
            }
            return result;
        };
        long long evens = (n + 1) / 2, odds = n / 2;           // n+1 is safe: n <= 10^15
        return (int)(power(5, evens) * power(4, odds) % MOD);
    }
};

// ===== Approach 2: enumerate every digit string of length n and test it. Time O(n * 10^n).
// Only usable for n <= 6 or so. Kept because it is the thing the formula is claimed to equal, and
// it is what the tests below check the formula against for the small cases.
class SolutionBrute {
public:
    int countGoodNumbers(long long n) {
        assert(n <= 6);                                        // 10^6 strings is the practical ceiling
        long long total = 1;
        for (int i = 0; i < n; ++i) total *= 10;
        int good = 0;
        for (long long code = 0; code < total; ++code) {
            long long x = code;
            bool ok = true;
            for (int pos = (int)n - 1; pos >= 0 && ok; --pos) {  // low digit is the last index
                int d = (int)(x % 10);
                x /= 10;
                if (pos % 2 == 0) ok = (d % 2 == 0);
                else ok = (d == 2 || d == 3 || d == 5 || d == 7);
            }
            good += ok;
        }
        return good;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().countGoodNumbers(1) == 5);               // sample 1: "0","2","4","6","8"
    assert(Solution().countGoodNumbers(4) == 400);             // sample 2
    assert(Solution().countGoodNumbers(50) == 564908303);      // sample 3: first case that wraps the mod
    assert(Solution().countGoodNumbers(2) == 20);              // 5 * 4
    assert(Solution().countGoodNumbers(3) == 100);             // 5 * 4 * 5, odd n favours the evens

    for (long long n = 1; n <= 6; ++n)                         // formula against exhaustive enumeration
        assert(Solution().countGoodNumbers(n) == SolutionBrute().countGoodNumbers(n));

    {   // n at the stated limit, 10^15, and one below it. Values cross-checked against
        // Python's pow(5,(n+1)//2,M)*pow(4,n//2,M)%M.
        assert(Solution().countGoodNumbers(1'000'000'000'000'000LL) == 711414395);
        assert(Solution().countGoodNumbers(999'999'999'999'999LL) == 927853604);
        assert(Solution().countGoodNumbers(806) == 735641298);
    }
    {   // independent regrouping: 5^ceil(n/2) * 4^floor(n/2) == 20^(n/2) * 5^(n%2).
        // A different factoring of the same product, so it catches an off-by-one in the even/odd split.
        const long long MOD = 1'000'000'007LL;
        auto power = [MOD](long long b, long long e) {
            long long r = 1; b %= MOD;
            for (; e > 0; e >>= 1, b = b * b % MOD) if (e & 1) r = r * b % MOD;
            return r;
        };
        for (long long n : {1LL, 2LL, 3LL, 7LL, 50LL, 99LL, 100'000LL, 999'999'999'999'999LL,
                            1'000'000'000'000'000LL}) {
            long long want = power(20, n / 2) * (n % 2 ? 5 : 1) % MOD;
            assert(Solution().countGoodNumbers(n) == (int)want);
        }
    }
    puts("count-good-numbers: ok");
}
#endif
