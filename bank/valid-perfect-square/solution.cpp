// valid-perfect-square | LC 367 | Easy | https://leetcode.com/problems/valid-perfect-square/
// Approaches: 1) sum of consecutive odd numbers O(sqrt n)  2) Newton's method O(log n)
//             3) binary search with a capped range, O(log n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: binary search on the root. Time O(log n), Space O(1). PRIMARY.
// The bound that matters: num <= 2^31 - 1 and 46340^2 = 2147395600 <= 2^31 - 1 < 46341^2, so the
// root is at most 46340. Searching [1, 46340] instead of [1, num] keeps mid*mid inside int range
// on its own; the long long is belt and braces so the code stays correct if the cap is dropped.
// Search [1, num] with an int product and you get a real wrong answer, not a theoretical one:
// mid*mid wraps negative, the comparison sends the search upward, and 93025 = 305^2 reports false.
// See SolutionWrongInt below.
class Solution {
public:
    bool isPerfectSquare(int num) {
        int lo = 1, hi = 46340;                    // floor(sqrt(2^31 - 1))
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            long long sq = 1LL * mid * mid;
            if (sq == num) return true;
            if (sq < num) lo = mid + 1;
            else hi = mid - 1;
        }
        return false;
    }
};

// ===== Approach 2: Newton's method on f(r) = r^2 - num. Time O(log log n) iterations, Space O(1).
// r <- (r + num/r) / 2 with integer division converges down to floor(sqrt(num)) and stops there.
// The loop condition r*r > num is the standard termination: integer Newton from above never
// undershoots past the floor, so the first r with r*r <= num is the answer candidate.
class SolutionNewton {
public:
    bool isPerfectSquare(int num) {
        long long r = num;
        while (r * r > num) r = (r + num / r) / 2;
        return r * r == num;
    }
};

// ===== Approach 1: 1 + 3 + 5 + ... + (2k-1) = k^2. Time O(sqrt n), Space O(1). Kept because it is
// the derivation the binary search is an optimization of, and it uses no multiplication at all.
// 46340 subtractions worst case, which is still instant, but it is the wrong shape for larger types.
class SolutionOdds {
public:
    bool isPerfectSquare(int num) {
        for (int odd = 1; num > 0; odd += 2) num -= odd;
        return num == 0;
    }
};

#ifndef LEETCODE_SUBMIT
// ===== WRONG on purpose: binary search over [1, num] holding the product in an int.
// It passes both official samples (16 -> true, 14 -> false) because small squares never overflow.
// It breaks as soon as mid^2 leaves int range: the wrapped product compares as negative, the
// search moves up instead of down, and it walks off the true root. Smallest failure: 93025.
// The cast is a well-defined modular conversion in C++20, so this reproduces the bug without UB.
class SolutionWrongInt {
public:
    bool isPerfectSquare(int num) {
        int lo = 1, hi = num;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            int sq = static_cast<int>(1LL * mid * mid);   // the bug: truncated to 32 bits
            if (sq == num) return true;
            if (sq < num) lo = mid + 1;
            else hi = mid - 1;
        }
        return false;
    }
};

int main() {
    auto all = [](int num) {
        bool a = Solution().isPerfectSquare(num);
        bool b = SolutionNewton().isPerfectSquare(num);
        bool c = SolutionOdds().isPerfectSquare(num);
        assert(a == b && b == c);
        return a;
    };
    assert(all(16) == true);                 // sample 1
    assert(all(14) == false);                // sample 2
    assert(all(1) == true);                  // low bound of num, root 1
    assert(all(2) == false);
    assert(all(2147395600) == true);         // 46340^2, the largest perfect square that fits in int
    assert(all(2147483647) == false);        // num at its upper bound, INT_MAX
    assert(all(2147483646) == false);
    assert(all(808201) == true);             // 899^2
    assert(all(2147395599) == false);        // one below the largest square
    assert(all(2147395601) == false);        // one above it
    {   // every square and its two neighbours across the whole legal range, coarsely sampled
        for (long long r = 1; r <= 46340; r += 97) {
            long long s = r * r;
            assert(all(int(s)) == true);
            if (s + 1 <= INT_MAX) assert(all(int(s + 1)) == false);
            if (s - 1 >= 1) assert(all(int(s - 1)) == false);
        }
    }
    {   // the separating inputs for the int-overflow version: it agrees on the samples and lies here
        assert(SolutionWrongInt().isPerfectSquare(16) == true);
        assert(SolutionWrongInt().isPerfectSquare(14) == false);
        assert(SolutionWrongInt().isPerfectSquare(93025) == false && all(93025) == true);
        assert(SolutionWrongInt().isPerfectSquare(2147395600) == false && all(2147395600) == true);
    }
    puts("valid-perfect-square: ok");
}
#endif
