// find-the-prefix-common-array-of-two-arrays | LC 2657 | Medium | https://leetcode.com/problems/find-the-prefix-common-array-of-two-arrays/
// Approaches: 1) two bitmasks + popcount O(n)  <- primary  2) frequency count, "seen twice" O(n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one 64-bit mask per array. Time O(n), Space O(1). PRIMARY.
// n <= 50 and the values are exactly 1..n, so each prefix is a subset of a 50-element universe and
// fits in a single unsigned long long. The intersection of the two prefixes is a bitwise AND and its
// size is a popcount, so each step is O(1) with no auxiliary array at all.
class Solution {
public:
    vector<int> findThePrefixCommonArray(vector<int>& A, vector<int>& B) {
        unsigned long long maskA = 0, maskB = 0;
        vector<int> out(A.size());
        for (size_t i = 0; i < A.size(); ++i) {
            maskA |= 1ULL << (A[i] - 1);                       // values are 1..n, so shift by val-1
            maskB |= 1ULL << (B[i] - 1);
            out[i] = __builtin_popcountll(maskA & maskB);
        }
        return out;
    }
};

// ===== Approach 2: frequency array. Time O(n), Space O(n). Kept because it is the one that
// generalizes: it does not care that n <= 50, and it is the trick behind the bitmask.
// Both inputs are permutations, so a value can appear at most once in each. Counting how many times
// a value has been seen across both prefixes, a count of 2 means "in both", and a running total of
// such values is the answer. Each step bumps at most two counters, so the total only ever grows.
class SolutionCount {
public:
    vector<int> findThePrefixCommonArray(vector<int>& A, vector<int>& B) {
        int n = A.size();
        vector<int> seen(n + 1, 0), out(n);
        int common = 0;
        for (int i = 0; i < n; ++i) {
            if (++seen[A[i]] == 2) ++common;
            if (++seen[B[i]] == 2) ++common;                   // A[i] == B[i] is handled: same counter
            out[i] = common;
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> A, vector<int> B, vector<int> want) {
    assert(Solution().findThePrefixCommonArray(A, B) == want);
    assert(SolutionCount().findThePrefixCommonArray(A, B) == want);
}
int main() {
    check({1, 3, 2, 4}, {3, 1, 2, 4}, {0, 2, 3, 4});           // sample 1
    check({2, 3, 1}, {3, 1, 2}, {0, 1, 3});                    // sample 2
    check({1}, {1}, {1});                                      // n = 1: the only permutation
    check({1, 2, 3}, {1, 2, 3}, {1, 2, 3});                    // identical: C[i] == i+1
    check({1, 2, 3, 4}, {4, 3, 2, 1}, {0, 0, 2, 4});           // reversed: nothing matches until halfway
    check({2, 1}, {1, 2}, {0, 2});                             // swap: last step jumps by 2
    {                                                          // n = 50, the stated limit
        int n = 50;
        vector<int> A(n), B(n);
        for (int i = 0; i < n; ++i) { A[i] = i + 1; B[i] = n - i; }
        vector<int> got = Solution().findThePrefixCommonArray(A, B);
        assert(got == SolutionCount().findThePrefixCommonArray(A, B));
        assert(got[n - 1] == n);                               // full prefixes always match completely
        assert(got[n / 2 - 1] == 0);                           // 1..25 vs 50..26 share nothing
        assert(got[n - 2] == n - 2);                           // bit 50 (the top bit used) still works
    }
    puts("find-the-prefix-common-array-of-two-arrays: ok");
}
#endif
