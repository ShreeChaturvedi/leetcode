// number-of-zigzag-arrays-i | LC 3699 | Hard | https://leetcode.com/problems/number-of-zigzag-arrays-i/
// Count length-n arrays with values in [l, r], no two adjacent equal, and no three consecutive
// strictly increasing or strictly decreasing. Modulo 1e9+7. 3 <= n <= 2000, 1 <= l < r <= 2000.
// Approaches: 1) enumerate every array (m^n, tiny inputs only)  2) DP over (position, last value,
//             direction) O(n*m^2)  3) same DP with prefix sums, O(n*m)  <- primary
// C++ only: identical arithmetic anywhere, and the modulus makes big ints irrelevant.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: DP over direction + prefix sums. Time O(n*m), Space O(m). PRIMARY.
// Values are shifted to 0..m-1 (m = r-l+1); only their relative order matters, not l itself.
// up[v]   = zigzag arrays built so far ending at v where the LAST step went up (prev < v)
// down[v] = ... where the last step went down (prev > v)
// "No three consecutive increasing" is exactly "the direction alternates", so a step up must follow
// a step down and vice versa:
//     up'[v]   = sum_{u < v} down[u]        down'[v] = sum_{u > v} up[u]
// Those are a prefix sum and a suffix sum, so each length costs O(m), not O(m^2).
// Base at length 1: up[v] = down[v] = 1 for every v. There is no direction yet, and seeding both to 1
// makes length 2 come out right (up'[v] = #{u < v}), which is the count of ascents into v.
// Answer for n >= 2 is sum(up) + sum(down); no array is counted twice because the last step is
// either up or down, never both.
class Solution {
public:
    int zigZagArrays(int n, int l, int r) {
        const long long MOD = 1'000'000'007;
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
        // Symmetry note: down[v] == up[m-1-v] at every length, so one array would do. Kept as two
        // because the mirrored indexing buys nothing at O(n*m) and hides the recurrence.
    }
};

// ===== Approach 2: the same DP, sums written out. Time O(n*m^2), Space O(m).
// 2000 * 2000^2 = 8*10^9, so this TLEs at the limit. It is the version you write first, and seeing
// that the inner sum is a prefix of a fixed array is the whole optimization.
class SolutionNaiveDP {
public:
    int zigZagArrays(int n, int l, int r) {
        const long long MOD = 1'000'000'007;
        int m = r - l + 1;
        vector<long long> up(m, 1), down(m, 1);
        for (int len = 2; len <= n; ++len) {
            vector<long long> nu(m, 0), nd(m, 0);
            for (int v = 0; v < m; ++v) {
                for (int u = 0; u < v; ++u) nu[v] = (nu[v] + down[u]) % MOD;
                for (int u = v + 1; u < m; ++u) nd[v] = (nd[v] + up[u]) % MOD;
            }
            up = nu;
            down = nd;
        }
        long long total = 0;
        for (int v = 0; v < m; ++v) total = (total + up[v] + down[v]) % MOD;
        return (int)total;
    }
};

// ===== Approach 1: enumerate all m^n arrays and test each. Only usable for m^n in the thousands.
// The reference the DPs are checked against.
class SolutionBrute {
public:
    int zigZagArrays(int n, int l, int r) {
        int m = r - l + 1;
        vector<int> a(n);
        long long total = 0;
        function<void(int)> rec = [&](int i) {
            if (i == n) { ++total; return; }
            for (int v = 0; v < m; ++v) {
                if (i >= 1 && v == a[i - 1]) continue;                  // adjacent equal
                if (i >= 2 && ((a[i - 2] < a[i - 1] && a[i - 1] < v) || // three increasing
                               (a[i - 2] > a[i - 1] && a[i - 1] > v)))  // three decreasing
                    continue;
                a[i] = v;
                rec(i + 1);
            }
        };
        rec(0);
        return (int)(total % 1'000'000'007);
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, int l, int r, int want) {
    assert(Solution().zigZagArrays(n, l, r) == want);
    assert(SolutionNaiveDP().zigZagArrays(n, l, r) == want);
    assert(SolutionBrute().zigZagArrays(n, l, r) == want);
}
int main() {
    check(3, 4, 5, 2);                          // sample 1: only [4,5,4] and [5,4,5]
    check(3, 1, 3, 10);                         // sample 2
    check(3, 1, 2, 2);                          // smallest range, l is not 1-based anywhere
    check(4, 1, 2, 2);                          // with 2 values the answer stays 2 for any n
    check(4, 1, 3, 16);
    check(5, 1, 4, 140);
    check(6, 2, 5, 314);                        // l offset: only r - l matters
    check(7, 1, 3, 68);
    check(3, 1, 4, 28);
    for (int n = 3; n <= 8; ++n)                // exhaustive cross-check, brute vs both DPs
        for (int r = 2; r <= 4; ++r)
            check(n, 1, r, SolutionBrute().zigZagArrays(n, 1, r));
    {                                           // n = 3 closed form: sum_v (below^2 + above^2)
        long long want = 0;                     // = 2 * sum_{k<2000} k^2 mod 1e9+7
        for (long long k = 0; k < 2000; ++k) want += 2 * k * k;
        assert(Solution().zigZagArrays(3, 1, 2000) == (int)(want % 1'000'000'007));
    }
    {                                           // stress at both limits: n = m = 2000, 4*10^6 states.
        assert(Solution().zigZagArrays(2000, 1, 2000) == 594850306);   // the O(n*m^2) DP would not finish
        assert(Solution().zigZagArrays(2000, 1, 2) == 2);
    }
    puts("number-of-zigzag-arrays-i: ok");
}
#endif
