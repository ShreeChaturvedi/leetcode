// defuse-the-bomb | LC 1652 | Easy | https://leetcode.com/problems/defuse-the-bomb/
// Approaches: 1) one sliding window over the circle O(n)  <- primary  2) brute force O(n*|k|)
// Constraints: 1 <= n <= 100, 1 <= code[i] <= 100, -(n-1) <= k <= n-1. |k| < n always, so a
// window never wraps onto itself and never covers an element twice. Max answer 99*100 = 9900:
// no overflow anywhere, int is fine.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: single sliding window. Time O(n), Space O(1) beyond the output. PRIMARY.
// The three cases in the statement are really one case plus a starting offset. For index i the
// window is
//     k > 0:  [i+1, i+k]        the next k
//     k < 0:  [i+k, i-1]        the previous |k|
// Both windows have length |k| and both shift by exactly +1 when i shifts by +1, so one window
// slides through the whole answer. Only the window's start for i = 0 differs: 1 when k > 0,
// n+k when k < 0 (which is n-|k|, i.e. |k| elements ending at n-1). k == 0 is all zeros.
class Solution {
public:
    vector<int> decrypt(vector<int>& code, int k) {
        int n = code.size();
        vector<int> res(n, 0);
        if (k == 0) return res;                       // not "sum of zero numbers" by accident: stated
        int len = abs(k);
        int start = k > 0 ? 1 : n + k;                // first index of the window for i = 0
        int sum = 0;
        for (int j = 0; j < len; ++j) sum += code[(start + j) % n];
        for (int i = 0; i < n; ++i) {
            res[i] = sum;
            sum -= code[(start + i) % n];             // drop the element leaving the window
            sum += code[(start + i + len) % n];       // take the one entering it
        }
        return res;
    }
};

// ===== Approach 2: brute force, re-sum each window. Time O(n*|k|) = O(n^2), Space O(1).
// n <= 100 so 10^4 adds, well inside the limit; the hints say as much. Kept for the one thing
// it teaches: C++ `%` truncates toward zero, so for i < j the index (i - j) % n is NEGATIVE and
// indexes out of bounds. ((i - j) % n + n) % n is the fix. Python's % would not need it.
class SolutionBrute {
public:
    vector<int> decrypt(vector<int>& code, int k) {
        int n = code.size();
        vector<int> res(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 1; j <= abs(k); ++j)
                res[i] += k > 0 ? code[(i + j) % n] : code[((i - j) % n + n) % n];
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> code, int k, vector<int> want) {
    vector<int> a = code, b = code;
    assert(Solution().decrypt(a, k) == want);
    assert(SolutionBrute().decrypt(b, k) == want);
}

int main() {
    check({5, 7, 1, 4}, 3, {12, 10, 16, 13});          // sample 1: k > 0, wraps
    check({1, 2, 3, 4}, 0, {0, 0, 0, 0});              // sample 2: k == 0 is zeros, not the identity
    check({2, 4, 9, 3}, -2, {12, 5, 6, 13});           // sample 3: k < 0 reads backwards
    check({7}, 0, {0});                                // n = 1, and k = 0 is the only legal k there
    check({1, 2, 3, 4}, 3, {9, 8, 7, 6});              // k = n-1: window is everything but code[i]
    check({1, 2, 3, 4}, -3, {9, 8, 7, 6});             // k = -(n-1): same window, other direction
    check({1, 2}, 1, {2, 1});                          // n = 2, forward
    check({1, 2}, -1, {2, 1});                         // n = 2, backward
    check({100, 100, 100}, 2, {200, 200, 200});        // all values at the max, largest sums
    check({5, 7, 1, 4}, 1, {7, 1, 4, 5});              // |k| = 1 is a pure rotation
    check({5, 7, 1, 4}, -1, {4, 5, 7, 1});

    // Cross-check the sliding window against the brute force on every legal (n, k) pair for
    // small n, with values chosen so a wrong window offset or a wrong direction cannot coincide.
    for (int n = 1; n <= 12; ++n) {
        vector<int> c(n);
        for (int i = 0; i < n; ++i) c[i] = (i * i * 7 + 3) % 100 + 1;   // 1..100, no pattern
        for (int k = -(n - 1); k <= n - 1; ++k) {
            vector<int> a = c, b = c;
            assert(Solution().decrypt(a, k) == SolutionBrute().decrypt(b, k));
        }
    }
    // n at the stated limit, |k| at its limit.
    {
        vector<int> c(100);
        for (int i = 0; i < 100; ++i) c[i] = i % 100 + 1;
        for (int k : {99, -99, 50, -50}) {
            vector<int> a = c, b = c;
            assert(Solution().decrypt(a, k) == SolutionBrute().decrypt(b, k));
        }
    }
    puts("defuse-the-bomb: ok");
}
#endif
