// sqrtx | LC 69 | Easy | https://leetcode.com/problems/sqrtx/
// Approaches: 1) binary search on the answer O(log x)  <- primary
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
    for (int x = 0; x <= 100000; ++x) {                    // exhaustive invariant check
        long long r = Solution().mySqrt(x);
        assert(r * r <= x && (r + 1) * (r + 1) > x);
    }
    puts("sqrtx: ok");
}
#endif
