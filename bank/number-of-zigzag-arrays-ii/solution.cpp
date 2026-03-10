// number-of-zigzag-arrays-ii | LC 3700 | Hard | https://leetcode.com/problems/number-of-zigzag-arrays-ii/
// Same count as number-of-zigzag-arrays-i, but n <= 10^9 with r - l + 1 <= 75. n is now the exponent,
// not a loop bound: the per-length DP of part I is a fixed linear map, so raise it to a power.
// Approaches: 1) O(n*m) per-length DP (part I's answer, dies at n = 10^9)  2) matrix power of the
//             2m x 2m up/down transition  3) same after folding the up/down symmetry into m x m
//             <- primary
#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1'000'000'007;

using Mat = vector<vector<long long>>;
static Mat matMul(const Mat& a, const Mat& b) {
    int n = (int)a.size();
    Mat c(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k) {
            long long aik = a[i][k];
            if (!aik) continue;
            const vector<long long>& bk = b[k];
            vector<long long>& ci = c[i];
            for (int j = 0; j < n; ++j) ci[j] += aik * bk[j] % MOD;   // < 2^30 each, n <= 150 terms
        }
    for (auto& row : c) for (long long& x : row) x %= MOD;            // so one reduction at the end
    return c;
}
static Mat matPow(Mat base, long long e) {
    int n = (int)base.size();
    Mat res(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) res[i][i] = 1;
    while (e) {
        if (e & 1) res = matMul(res, base);
        base = matMul(base, base);
        e >>= 1;
    }
    return res;
}

// ===== Approach 3: symmetry-folded m x m matrix power. Time O(m^3 log n), Space O(m^2). PRIMARY.
// Shift values to 0..m-1 (m = r-l+1); only the relative order matters. With
//   up_k[i]   = arrays of length k ending at i whose last step went up,
//   down_k[i] = ... whose last step went down,
// part I's recurrence is up_{k+1}[i] = sum_{j<i} down_k[j] and down_{k+1}[i] = sum_{j>i} up_k[j].
// Reflecting values (i -> m-1-i) swaps up and down, so down_k[i] == up_k[m-1-i] at every length.
// Proof: it holds at k = 2 (up_2[i] = i values below, down_2[i] = m-1-i above), and substituting the
// identity into the recurrence reproduces it at k+1. Half the state is therefore redundant:
//     up_{k+1}[i] = sum_{j<i} up_k[m-1-j] = sum_{t >= m-i} up_k[t]
// which is a single m x m matrix A with A[i][t] = 1 iff t >= m-i. Start from length 2 (up_2[i] = i)
// and the answer is 2 * sum(up_n) because every array's last step is up or down, never both, and the
// two halves are mirror images of each other.
// 75^3 * 2*log2(10^9) is about 2.5*10^7 multiply-adds, versus 8x that for the unfolded 150 x 150.
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {
        int m = r - l + 1;                            // l < r is guaranteed, so m >= 2
        Mat A(m, vector<long long>(m, 0));
        for (int i = 0; i < m; ++i)
            for (int t = m - i; t < m; ++t) A[i][t] = 1;
        Mat P = matPow(A, n - 2);                     // n >= 3, so the exponent is >= 1
        long long total = 0;
        for (int i = 0; i < m; ++i) {
            long long up = 0;
            for (int t = 0; t < m; ++t) up += P[i][t] * t % MOD;      // up_2[t] = t
            total = (total + up) % MOD;
        }
        return (int)(total * 2 % MOD);
    }
};

// ===== Approach 2: the unfolded 2m x 2m transition. Time O((2m)^3 log n), Space O(m^2).
// State vector is up[0..m-1] then down[0..m-1], started at length 1 with all ones (no direction
// chosen yet, which is exactly part I's base case), and stepped n-1 times. This is the version the
// hints describe; it passes too, it just does eight times the work of the folded one. Keeping it
// pins down that the folding is a symmetry, not a different recurrence.
class SolutionFullMatrix {
public:
    int zigZagArrays(int n, int l, int r) {
        int m = r - l + 1;
        Mat T(2 * m, vector<long long>(2 * m, 0));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < i; ++j) T[i][m + j] = 1;              // up'[i]   = sum_{j<i} down[j]
            for (int j = i + 1; j < m; ++j) T[m + i][j] = 1;          // down'[i] = sum_{j>i} up[j]
        }
        Mat P = matPow(T, n - 1);
        long long total = 0;
        for (int i = 0; i < 2 * m; ++i)
            for (int t = 0; t < 2 * m; ++t) total = (total + P[i][t]) % MOD;   // start vector is all 1s
        return (int)total;
    }
};

// ===== Approach 1: part I's O(n*m) prefix-sum DP. Correct, and hopeless at n = 10^9.
// The reference the matrix versions are checked against for small n.
class SolutionLinearDP {
public:
    int zigZagArrays(int n, int l, int r) {
        int m = r - l + 1;
        vector<long long> up(m, 1), down(m, 1), nu(m), nd(m);
        for (int len = 2; len <= n; ++len) {
            long long pre = 0;
            for (int v = 0; v < m; ++v) { nu[v] = pre; pre = (pre + down[v]) % MOD; }
            long long suf = 0;
            for (int v = m - 1; v >= 0; --v) { nd[v] = suf; suf = (suf + up[v]) % MOD; }
            up.swap(nu);
            down.swap(nd);
        }
        long long total = 0;
        for (int v = 0; v < m; ++v) total = (total + up[v] + down[v]) % MOD;
        return (int)total;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, int l, int r, int want) {
    assert(Solution().zigZagArrays(n, l, r) == want);
    assert(SolutionFullMatrix().zigZagArrays(n, l, r) == want);
    assert(SolutionLinearDP().zigZagArrays(n, l, r) == want);
}
int main() {
    check(3, 4, 5, 2);                                // sample 1: [4,5,4] and [5,4,5]
    check(3, 1, 3, 10);                               // sample 2
    check(3, 1, 2, 2);                                // smallest range
    check(4, 1, 3, 16);
    check(5, 1, 4, 140);
    check(6, 2, 5, 314);                              // only r - l matters, not l
    check(3, 1, 75, 275650);                          // n minimal, m maximal: closed form 2*sum k^2
    for (int n = 3; n <= 14; ++n)                     // all three agree over a block of small inputs
        for (int r = 2; r <= 8; ++r)
            check(n, 1, r, SolutionLinearDP().zigZagArrays(n, 1, r));
    for (int l = 1; l <= 4; ++l)                      // shifting the window must not change anything
        check(9, l, l + 3, SolutionLinearDP().zigZagArrays(9, 1, 4));
    {                                                 // with two values only the alternating pair works,
        assert(Solution().zigZagArrays(1000000000, 1, 2) == 2);       // for any n
        assert(Solution().zigZagArrays(999999999, 40, 41) == 2);
    }
    {                                                 // matrix vs linear DP at a length the DP can still
        int n = 3000;                                 // reach, with m at the limit
        assert(Solution().zigZagArrays(n, 1, 75) == SolutionLinearDP().zigZagArrays(n, 1, 75));
        assert(Solution().zigZagArrays(n, 1, 75) == SolutionFullMatrix().zigZagArrays(n, 1, 75));
    }
    {                                                 // both limits: n = 10^9, m = 75. The folded and
        int got = Solution().zigZagArrays(1000000000, 1, 75);         // unfolded powers must agree
        assert(got == SolutionFullMatrix().zigZagArrays(1000000000, 1, 75));
        assert(got == Solution().zigZagArrays(1000000000, 26, 100));  // and be shift invariant
    }
    puts("number-of-zigzag-arrays-ii: ok");
}
#endif
