// number-of-digit-one | LC 233 | Hard | https://leetcode.com/problems/number-of-digit-one/
// Approaches: 1) per-place closed form, one loop over the 10 decimal places  <- primary
//             2) memoized digit DP over the decimal string (the technique that generalizes)
//             3) brute: count '1's in every integer 1..n, the test oracle
//
// Count occurrences of the digit 1 across ALL of 1..n, not the numbers containing a 1. 11 contributes
// two. n <= 1e9, so the answer is at most countDigitOne(1e9) = 900000001, comfortably inside the int
// return type. What does NOT fit is the loop variable: the primary walks place values 1, 10, ...,
// 1e9 and divides by place*10, which reaches 1e10. `p` must be long long or the loop wraps and either
// never terminates or produces nonsense. That is the one real overflow here.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count 1s per decimal place independently. Time O(log n), Space O(1). PRIMARY.
// Fix a place with value p (p = 1 is the units place). Split n as  n = high * (10p) + cur * p + low,
// where cur is the digit at that place and low < p. The digit at this place is 1 exactly on the
// numbers of the form  h * (10p) + 1 * p + l. Count them by cases on cur:
//   cur == 0 : the place only hit 1 in the completed high blocks              -> high * p
//   cur == 1 : the completed blocks, plus the partial block 1*p .. n          -> high * p + low + 1
//   cur >= 2 : the completed blocks, plus one full extra block of p values    -> (high + 1) * p
// The three cases collapse into one expression: high * p + clamp(n % (10p) - p + 1, 0, p), because
// n % (10p) == cur * p + low, so that middle term is <= 0 when cur == 0, is low + 1 when cur == 1,
// and exceeds p when cur >= 2.
class Solution {
public:
    int countDigitOne(int n) {
        if (n <= 0) return 0;                        // n == 0 is legal input
        long long total = 0, N = n;
        for (long long p = 1; p <= N; p *= 10) {     // p reaches 1e9; p * 10 reaches 1e10, hence long long
            long long high = N / (p * 10);
            long long partial = min(max(N % (p * 10) - p + 1, 0LL), p);
            total += high * p + partial;
        }
        return (int)total;
    }
};

// ===== Approach 2: memoized digit DP over the decimal digits. Time O(L * 10), Space O(L). L = 10.
// Overkill here, but this is the shape that survives every variation of the question: count digit d
// instead of 1, count over [L, R] by subtracting f(L-1), forbid some digit, require divisibility.
// Two mutually recursive quantities, and mixing them up is the usual bug:
//   ways(i, tight) = how many completions of positions i..L-1 exist
//   ones(i, tight) = total number of 1s appearing in positions i..L-1 over all those completions
// Placing digit d at position i adds (d == 1) * ways(i+1, next) ones, plus ones(i+1, next).
// Only the tight == false states are memoized; there are at most L tight states and each is visited
// once, so caching them buys nothing. Leading zeros are harmless: a zero contributes no 1s.
class SolutionDigitDP {
public:
    int countDigitOne(int n) {
        if (n <= 0) return 0;
        digits_.clear();
        for (int x = n; x > 0; x /= 10) digits_.push_back(x % 10);
        reverse(digits_.begin(), digits_.end());
        L_ = digits_.size();
        pow10_.assign(L_ + 1, 1);
        for (int i = 1; i <= L_; ++i) pow10_[i] = pow10_[i - 1] * 10;
        suffix_.assign(L_ + 1, 0);                   // suffix_[i] = the number formed by digits i..L-1
        for (int i = L_ - 1; i >= 0; --i) suffix_[i] = suffix_[i + 1] + 1LL * digits_[i] * pow10_[L_ - 1 - i];
        memo_.assign(L_ + 1, -1);
        return (int)ones(0, true);
    }
private:
    vector<int> digits_;
    vector<long long> pow10_, suffix_, memo_;
    int L_ = 0;

    long long ways(int i, bool tight) const {        // completions of positions i..L-1
        if (i == L_) return 1;
        return tight ? suffix_[i] + 1 : pow10_[L_ - i];
    }
    long long ones(int i, bool tight) {
        if (i == L_) return 0;
        if (!tight && memo_[i] >= 0) return memo_[i];
        int limit = tight ? digits_[i] : 9;
        long long total = 0;
        for (int d = 0; d <= limit; ++d) {
            bool nt = tight && (d == limit);
            if (d == 1) total += ways(i + 1, nt);    // this position is a 1 in every completion
            total += ones(i + 1, nt);                // 1s further right
        }
        if (!tight) memo_[i] = total;
        return total;
    }
};

// ===== Approach 3: count the '1' digits of every integer 1..n. Time O(n log n), Space O(1).
// Dies instantly at n = 1e9. It is the definition, so the tests use it as the oracle for small n.
class SolutionBrute {
public:
    int countDigitOne(int n) {
        int total = 0;
        for (int i = 1; i <= n; ++i)
            for (int x = i; x > 0; x /= 10) total += (x % 10 == 1);
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().countDigitOne(13) == 6);           // sample 1: 1,10,11(x2),12,13
    assert(Solution().countDigitOne(0) == 0);            // sample 2 and the lower bound of the constraint
    assert(Solution().countDigitOne(1) == 1);
    assert(Solution().countDigitOne(9) == 1);            // no place beyond the units exists yet
    assert(Solution().countDigitOne(10) == 2);
    assert(Solution().countDigitOne(11) == 4);           // 11 itself contributes two
    assert(Solution().countDigitOne(99) == 20);
    assert(Solution().countDigitOne(100) == 21);

    // upper bound of the constraint. 1e9 has one '1' of its own plus 9e8 from 1..999999999.
    assert(Solution().countDigitOne(1000000000) == 900000001);
    assert(SolutionDigitDP().countDigitOne(1000000000) == 900000001);
    assert(Solution().countDigitOne(999999999) == 900000000);

    // all three agree on the range the brute force can reach
    for (int n = 0; n <= 20000; ++n) {
        int want = SolutionBrute().countDigitOne(n);
        assert(Solution().countDigitOne(n) == want);
        assert(SolutionDigitDP().countDigitOne(n) == want);
    }
    // formula vs digit DP across the whole legal range, including every power of 10 and its neighbours
    {
        mt19937 rng(233);
        for (int trial = 0; trial < 5000; ++trial) {
            int n = (int)(rng() % 1000000001u);
            assert(Solution().countDigitOne(n) == SolutionDigitDP().countDigitOne(n));
        }
        for (long long p = 1; p <= 1000000000LL; p *= 10)
            for (long long d : {-1LL, 0LL, 1LL})
                if (p + d >= 0 && p + d <= 1000000000LL)
                    assert(Solution().countDigitOne((int)(p + d)) == SolutionDigitDP().countDigitOne((int)(p + d)));
    }
    // the answer is monotone non-decreasing and grows by exactly the digit-1 count of each step
    for (int n = 1; n <= 5000; ++n) {
        int step = 0;
        for (int x = n; x > 0; x /= 10) step += (x % 10 == 1);
        assert(Solution().countDigitOne(n) - Solution().countDigitOne(n - 1) == step);
    }
    puts("number-of-digit-one: ok");
}
#endif
