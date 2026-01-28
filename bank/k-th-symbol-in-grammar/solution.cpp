// k-th-symbol-in-grammar | LC 779 | Medium | https://leetcode.com/problems/k-th-symbol-in-grammar/
// Approaches: 1) parity of popcount(k - 1), O(1)  <- primary
//             2) recursive halving down to row 1, O(n)
//             3) build the row string (only up to n ~ 20; row n has 2^(n-1) symbols)
//
// Row n has 2^(n-1) symbols, not 2^n. Building it is out of the question at the stated n = 30:
// that row is 2^29 = 536,870,912 characters. So the answer has to be computed positionally.
//
// Halving: symbol k of row n comes from symbol p = (k + 1) / 2 of row n-1. If k is odd it is the
// FIRST character of p's expansion, which equals p (0 -> "01", 1 -> "10"). If k is even it is the
// second, which is 1 - p. So each step down flips the bit exactly when k is even, and k -> (k+1)/2.
//
// Unrolling that: write k - 1 in binary. Each halving step consumes one low bit; k even means that
// bit is 1, and each such bit flips the answer. Row 1 is 0. So the answer is popcount(k-1) mod 2.
//
// Caveat on the constraints: LeetCode states 1 <= k <= 2^n - 1, but row n only holds 2^(n-1)
// symbols, so k > 2^(n-1) is not a real input (n = 2, k = 3 has no meaning). The judge only feeds
// k <= 2^(n-1). k there is at most 2^29, which fits in a signed 32-bit int.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: popcount parity. Time O(1), Space O(1). PRIMARY.
class Solution {
public:
    int kthGrammar(int n, int k) {
        (void)n;  // n only bounds k; it does not affect the value
        return __builtin_popcount((unsigned)(k - 1)) & 1;
    }
};

// ===== Approach 2: recursive halving, the derivation the O(1) form comes from.
// Time O(n), Space O(n) recursion (n <= 30).
class SolutionRecursive {
public:
    int kthGrammar(int n, int k) {
        if (n == 1) return 0;
        int parent = kthGrammar(n - 1, (k + 1) / 2);
        return (k & 1) ? parent : parent ^ 1;
    }
};

// ===== Approach 3: build row n literally by expanding 0 -> 01 and 1 -> 10.
// Time and Space O(2^(n-1)). Usable to about n = 20; hopeless at n = 30. Test oracle.
class SolutionBuild {
public:
    int kthGrammar(int n, int k) {
        string row = "0";
        for (int r = 2; r <= n; ++r) {
            string next;
            next.reserve(row.size() * 2);
            for (char c : row) {
                if (c == '0') next += "01";
                else next += "10";
            }
            row.swap(next);
        }
        return row[k - 1] - '0';
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // samples
    assert(Solution().kthGrammar(1, 1) == 0);
    assert(Solution().kthGrammar(2, 1) == 0);
    assert(Solution().kthGrammar(2, 2) == 1);
    assert(SolutionRecursive().kthGrammar(1, 1) == 0);
    assert(SolutionRecursive().kthGrammar(2, 1) == 0);
    assert(SolutionRecursive().kthGrammar(2, 2) == 1);

    // the row spelled out in the statement: row 3 is 0110
    {
        int want[4] = {0, 1, 1, 0};
        for (int k = 1; k <= 4; ++k) {
            assert(Solution().kthGrammar(3, k) == want[k - 1]);
            assert(SolutionRecursive().kthGrammar(3, k) == want[k - 1]);
            assert(SolutionBuild().kthGrammar(3, k) == want[k - 1]);
        }
    }

    // every position of every row up to 18, against the literally built row
    for (int n = 1; n <= 18; ++n) {
        int len = 1 << (n - 1);
        string row = "0";
        for (int r = 2; r <= n; ++r) {
            string next;
            next.reserve(row.size() * 2);
            for (char c : row) next += (c == '0' ? "01" : "10");
            row.swap(next);
        }
        for (int k = 1; k <= len; ++k) {
            assert(Solution().kthGrammar(n, k) == row[k - 1] - '0');
            assert(SolutionRecursive().kthGrammar(n, k) == row[k - 1] - '0');
        }
    }

    // n = 30, the stated upper bound: k = 1, k = 2^29 (last symbol of the row), and a few interior
    // positions. Row 30 has 2^29 symbols, so approach 3 cannot be used here at all.
    {
        assert(Solution().kthGrammar(30, 1) == 0);
        assert(Solution().kthGrammar(30, 1 << 29) == 1);  // popcount(2^29 - 1) = 29, odd
        for (int k : {2, 3, 4, 12345, 1 << 28, (1 << 29) - 1})
            assert(Solution().kthGrammar(30, k) == SolutionRecursive().kthGrammar(30, k));
    }

    // the first symbol of every row is 0; the last is popcount(2^(n-1) - 1) mod 2 = (n-1) mod 2,
    // so it alternates 1, 0, 1, 0 as n grows (row 2 = "01", row 3 = "0110")
    for (int n = 2; n <= 30; ++n) {
        assert(Solution().kthGrammar(n, 1) == 0);
        assert(Solution().kthGrammar(n, 1 << (n - 1)) == (n - 1) % 2);
    }

    puts("k-th-symbol-in-grammar: ok");
}
#endif
