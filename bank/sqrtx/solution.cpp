// sqrtx | LC 69 | Easy | https://leetcode.com/problems/sqrtx/
// Approaches: 1) binary search on the answer O(log x)  <- primary  2) Newton's method
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search for the largest m with m*m <= x. Time O(log x), Space O(1). PRIMARY.
// mid*mid overflows int at x near 2^31-1 (mid reaches 46341, 46341^2 > INT_MAX), so widen to long long.
class Solution {
public:
    int mySqrt(int x) {
        long long lo = 0, hi = x, ans = 0;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            if (mid * mid <= x) { ans = mid; lo = mid + 1; }   // feasible, try bigger
            else hi = mid - 1;
        }
        return (int)ans;
    }
};

// ===== Approach 2: Newton's method on f(r) = r*r - x. Time O(log log x), Space O(1).
// r <- (r + x/r) / 2 converges quadratically from above, and integer division makes the iterate land
// on floor(sqrt(x)) and stop. Starting at r = x needs the x == 0 guard (division by zero).
// The floating-point shortcut (int)sqrt(x) is wrong near perfect squares at the top of the int range:
// double has 53 bits, so 2147395600 can round to 46339.999... and truncate to 46339.
class SolutionNewton {
public:
    int mySqrt(int x) {
        if (x == 0) return 0;
        long long r = x;
        while (r * r > x) r = (r + x / r) / 2;
        return (int)r;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().mySqrt(4) == 2);                     // sample: perfect square
    assert(Solution().mySqrt(8) == 2);                     // sample: truncates toward zero
    assert(Solution().mySqrt(0) == 0);                     // degenerate low end
    assert(Solution().mySqrt(1) == 1);
    assert(Solution().mySqrt(2) == 1);
    assert(Solution().mySqrt(2147395600) == 46340);        // 46340^2 exactly
    assert(Solution().mySqrt(2147395599) == 46339);        // one below it
    assert(Solution().mySqrt(2147483647) == 46340);        // INT_MAX, where mid*mid overflows int
    for (int x = 0; x <= 100000; ++x) {                    // exhaustive invariant check, both approaches
        long long r = Solution().mySqrt(x);
        assert(r * r <= x && (r + 1) * (r + 1) > x);
        assert(SolutionNewton().mySqrt(x) == (int)r);
    }
    for (int b = 1; b <= 46340; ++b) {                     // every perfect square and its neighbours
        int sq = b * b;
        assert(Solution().mySqrt(sq) == b && SolutionNewton().mySqrt(sq) == b);
        assert(Solution().mySqrt(sq - 1) == b - 1 && SolutionNewton().mySqrt(sq - 1) == b - 1);
    }
    assert(SolutionNewton().mySqrt(2147483647) == 46340);
    puts("sqrtx: ok");
}
#endif
