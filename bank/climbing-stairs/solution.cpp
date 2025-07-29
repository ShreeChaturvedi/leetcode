// climbing-stairs | LC 70 | Easy | https://leetcode.com/problems/climbing-stairs/
// Approaches: 1) top-down memo O(n)  2) rolling two vars O(n) time O(1) space  <- primary
// C++ only: the recurrence is the whole lesson and it is identical in every language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: bottom-up, two rolling vars. Time O(n), Space O(1). PRIMARY.
// ways(n) = ways(n-1) + ways(n-2): the last move was either a 1-step or a 2-step.
// That is Fibonacci shifted by one: ways(n) = Fib(n+1). n <= 45, so Fib(46) = 1836311903
// still fits in int; Fib(47) would not.
class Solution {
public:
    int climbStairs(int n) {
        int prev2 = 1, prev1 = 1;                 // ways(0) = 1 (do nothing), ways(1) = 1
        for (int i = 2; i <= n; ++i) {
            int cur = prev1 + prev2;
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;
    }
};

// ===== Approach 1: top-down recursion + memo. Time O(n), Space O(n). The derivation.
// Plain recursion without the memo is O(2^n) and dies around n = 40.
class SolutionMemo {
public:
    int climbStairs(int n) {
        vector<int> memo(n + 1, 0);
        return go(n, memo);
    }
private:
    int go(int n, vector<int>& memo) {
        if (n <= 1) return 1;
        if (memo[n]) return memo[n];
        return memo[n] = go(n - 1, memo) + go(n - 2, memo);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, int want) {
    assert(Solution().climbStairs(n) == want);
    assert(SolutionMemo().climbStairs(n) == want);
}
int main() {
    check(1, 1);                                  // sample 1
    check(2, 2);                                  // sample 2: 1+1, 2
    check(3, 3);
    check(4, 5);
    check(5, 8);
    check(45, 1836311903);                        // n at the stated limit, largest int answer
    {                                             // cross-check the whole range against a table
        vector<long long> f(46);
        f[0] = f[1] = 1;
        for (int i = 2; i <= 45; ++i) f[i] = f[i - 1] + f[i - 2];
        for (int i = 1; i <= 45; ++i) assert(Solution().climbStairs(i) == (int)f[i]);
    }
    puts("climbing-stairs: ok");
}
#endif
