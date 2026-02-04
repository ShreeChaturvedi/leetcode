// ugly-number-ii | LC 264 | Medium | https://leetcode.com/problems/ugly-number-ii/
// Approaches: 1) three merge pointers, DP, O(n) time O(n) space  <- primary
//             2) min-heap + dedup, O(n log n)
//             3) brute: test every integer for 2/3/5-smoothness (astronomically slow, kept as the oracle)
// Every ugly number > 1 is 2x, 3x, or 5x a SMALLER ugly number. So the sorted list of ugly numbers is
// the sorted merge of three streams: 2*ugly[], 3*ugly[], 5*ugly[]. That is the whole problem.
//
// Bounds: n <= 1690. That cap exists because the return type is int and the 1692nd ugly number is
// exactly 2^31 = 2147483648. The 1690th is 2123366400 and the 1691st is 2125764000, so everything the
// judge can ask for fits in a signed 32-bit int. Inside approach 1 nothing overflows either: the three
// candidates are always <= the final answer. The heap version is different, see its comment.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: three pointers merging three multiplied copies of the list. Time O(n), Space O(n). PRIMARY.
// i2/i3/i5 index the oldest ugly number that has not yet been multiplied by 2/3/5 respectively.
// The advance is three independent `if`s, not `else if`. Getting that wrong is the classic bug: at
// dp = 6 both 2*3 and 3*2 produce 6, and advancing only one pointer emits 6 a second time.
class Solution {
public:
    int nthUglyNumber(int n) {
        vector<int> dp(n);
        dp[0] = 1;
        int i2 = 0, i3 = 0, i5 = 0;
        for (int i = 1; i < n; ++i) {
            int c2 = 2 * dp[i2], c3 = 3 * dp[i3], c5 = 5 * dp[i5];
            int nxt = min({c2, c3, c5});
            dp[i] = nxt;
            if (nxt == c2) ++i2;            // three separate ifs: dedups ties like 6 = 2*3 = 3*2
            if (nxt == c3) ++i3;
            if (nxt == c5) ++i5;
        }
        return dp[n - 1];
    }
};

// ===== Approach 2: min-heap, pop the smallest and push its three multiples. Time O(n log n), Space O(n).
// The natural first idea, and it needs a `seen` set because 6 gets pushed by both 2 and 3.
// long long is mandatory here, unlike approach 1: after popping the last answer (up to 2123366400)
// this pushes 5x that value, which is ~1.06e10 and would wrap an int. The pointer version never
// forms a product larger than the answer it is about to return, so it stays in range.
class SolutionHeap {
public:
    int nthUglyNumber(int n) {
        priority_queue<long long, vector<long long>, greater<long long>> pq;
        unordered_set<long long> seen;
        pq.push(1); seen.insert(1);
        long long cur = 1;
        for (int i = 0; i < n; ++i) {
            cur = pq.top(); pq.pop();
            for (long long f : {2LL, 3LL, 5LL}) {
                long long nxt = cur * f;
                if (seen.insert(nxt).second) pq.push(nxt);
            }
        }
        return (int)cur;
    }
};

// ===== Approach 3: divide out 2, 3, 5 and see if 1 remains; scan upward. Time ~O(answer * log), Space O(1).
// Useless at n = 1690 (it would walk 2.1e9 integers) but it is the definition, so it is the oracle
// the tests use for small n.
class SolutionBrute {
public:
    int nthUglyNumber(int n) {
        int count = 0;
        for (int x = 1; ; ++x) {
            int y = x;
            for (int p : {2, 3, 5}) while (y % p == 0) y /= p;
            if (y == 1 && ++count == n) return x;
        }
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().nthUglyNumber(10) == 12);          // sample 1: 1,2,3,4,5,6,8,9,10,12
    assert(Solution().nthUglyNumber(1) == 1);            // sample 2 / lower bound: 1 is ugly by convention
    assert(Solution().nthUglyNumber(7) == 8);            // 7 is skipped, the first non-ugly gap
    assert(Solution().nthUglyNumber(11) == 15);          // 14 skipped (factor 7)
    assert(Solution().nthUglyNumber(6) == 6);            // the tie: 6 = 2*3 = 3*2, must appear once

    // upper bound of the constraint, and the value that motivates it
    assert(Solution().nthUglyNumber(1690) == 2123366400);
    assert(SolutionHeap().nthUglyNumber(1690) == 2123366400);

    // agreement of all three on the range the brute force can actually reach
    for (int n = 1; n <= 300; ++n) {
        int want = SolutionBrute().nthUglyNumber(n);
        assert(Solution().nthUglyNumber(n) == want);
        assert(SolutionHeap().nthUglyNumber(n) == want);
    }
    // pointer vs heap over the full legal range
    for (int n = 1; n <= 1690; ++n) assert(Solution().nthUglyNumber(n) == SolutionHeap().nthUglyNumber(n));

    // the sequence is strictly increasing and every term is 2/3/5-smooth
    {
        int prev = 0;
        for (int n = 1; n <= 1690; ++n) {
            int v = Solution().nthUglyNumber(n);
            assert(v > prev);
            prev = v;
            long long y = v;
            for (int p : {2, 3, 5}) while (y % p == 0) y /= p;
            assert(y == 1);
        }
    }
    puts("ugly-number-ii: ok");
}
#endif
