// fibonacci-number | LC 509 | Easy | https://leetcode.com/problems/fibonacci-number/
// Approaches: 1) naive recursion O(phi^n)  2) top-down memo O(n)  3) two rolling ints O(n) time O(1) space <- primary
// n <= 30, so every approach finishes here. The point is the derivation, not the wall clock.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: iterate bottom-up, keep only the last two values. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int fib(int n) {
        if (n < 2) return n;
        int prev = 0, cur = 1;                 // F(0), F(1)
        for (int i = 2; i <= n; ++i) {
            int next = prev + cur;             // F(30) = 832040, nowhere near int overflow
            prev = cur;
            cur = next;
        }
        return cur;
    }
};

// ===== Approach 2: top-down memo. Time O(n), Space O(n) for the table plus the call stack.
// The mechanical fix for approach 1: cache each subproblem the first time it is computed.
class SolutionMemo {
public:
    int fib(int n) {
        vector<int> memo(max(n + 1, 2), -1);
        return go(n, memo);
    }
private:
    int go(int n, vector<int>& memo) {
        if (n < 2) return n;
        if (memo[n] != -1) return memo[n];
        return memo[n] = go(n - 1, memo) + go(n - 2, memo);
    }
};

// ===== Approach 1: naive recursion. Time O(phi^n) ~ O(1.618^n), Space O(n) stack.
// Recomputes F(n-2) twice, F(n-3) three times, ... The call tree is the reason memoization exists.
class SolutionNaive {
public:
    int fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
};

#ifndef LEETCODE_SUBMIT
int main() {
    static const int want[] = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55};
    for (int n = 0; n <= 10; ++n) {                       // samples: fib(2)=1, fib(3)=2, fib(4)=3
        assert(Solution().fib(n) == want[n]);
        assert(SolutionMemo().fib(n) == want[n]);
        assert(SolutionNaive().fib(n) == want[n]);
    }
    assert(Solution().fib(0) == 0);                       // base cases, the usual off-by-one trap
    assert(Solution().fib(1) == 1);
    assert(Solution().fib(30) == 832040);                 // n at the stated upper bound
    assert(SolutionMemo().fib(30) == 832040);
    assert(SolutionNaive().fib(30) == 832040);            // ~2.7M calls, still under a second
    puts("fibonacci-number: ok");
}
#endif
