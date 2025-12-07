// sum-of-subarray-minimums | LC 907 | Medium | https://leetcode.com/problems/sum-of-subarray-minimums/
// Approaches: 1) brute force over all subarrays O(n^2)  2) monotonic stack, contribution per element O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: monotonic stack, count each element's contribution. Time O(n), Space O(n). PRIMARY.
// Instead of asking "what is the min of this subarray", ask "for how many subarrays is arr[i]
// the min". That count is left * right, where left = i - prevLess(i) and right = nextLessOrEqual(i) - i.
// The asymmetry is the whole trick: strict on one side, non-strict on the other, so a run of
// equal values assigns each subarray to exactly one of them. Strict on both sides double counts,
// non-strict on both sides drops subarrays.
// One element's contribution can reach 3e4 * 3e4 * 3e4 = 2.7e13, so the product needs long long
// even though the reduced answer is an int.
class Solution {
public:
    int sumSubarrayMins(vector<int>& arr) {
        const long long MOD = 1'000'000'007LL;
        int n = arr.size();
        vector<int> st;                      // indices, values strictly increasing
        st.reserve(n);
        vector<int> left(n), right(n);
        for (int i = 0; i < n; ++i) {        // previous strictly smaller
            while (!st.empty() && arr[st.back()] >= arr[i]) st.pop_back();
            left[i] = st.empty() ? i + 1 : i - st.back();
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; --i) {   // next smaller or equal
            while (!st.empty() && arr[st.back()] > arr[i]) st.pop_back();
            right[i] = st.empty() ? n - i : st.back() - i;
            st.push_back(i);
        }
        long long total = 0;
        for (int i = 0; i < n; ++i)
            total = (total + (long long)arr[i] % MOD * left[i] % MOD * right[i]) % MOD;
        return (int)total;
    }
};

// ===== Approach 1: brute force. Time O(n^2), Space O(1). Kept for the derivation and as the oracle.
// Extend each subarray one element at a time, carrying the running minimum. n = 3e4 makes this
// 9e8 operations, too slow for the judge, but it is what the stack version is checked against.
class SolutionBrute {
public:
    int sumSubarrayMins(vector<int>& arr) {
        const long long MOD = 1'000'000'007LL;
        long long total = 0;
        int n = arr.size();
        for (int i = 0; i < n; ++i) {
            int mn = INT_MAX;
            for (int j = i; j < n; ++j) {
                mn = min(mn, arr[j]);
                total += mn;
            }
        }
        return (int)(total % MOD);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{3,1,2,4};      assert(Solution().sumSubarrayMins(a) == 17);
                                   assert(SolutionBrute().sumSubarrayMins(a) == 17); }
    { vector<int> a{11,81,94,43,3};assert(Solution().sumSubarrayMins(a) == 444);
                                   assert(SolutionBrute().sumSubarrayMins(a) == 444); }
    // single element
    { vector<int> a{7};            assert(Solution().sumSubarrayMins(a) == 7); }
    // all equal: the case that exposes a strict/strict or loose/loose boundary rule.
    // n=4 gives 10 subarrays, each with min 5 -> 50.
    { vector<int> a{5,5,5,5};      assert(Solution().sumSubarrayMins(a) == 50);
                                   assert(SolutionBrute().sumSubarrayMins(a) == 50); }
    // strictly increasing and strictly decreasing
    { vector<int> a{1,2,3,4,5};    assert(Solution().sumSubarrayMins(a) == SolutionBrute().sumSubarrayMins(a)); }
    { vector<int> a{5,4,3,2,1};    assert(Solution().sumSubarrayMins(a) == SolutionBrute().sumSubarrayMins(a)); }
    // randomized cross-check, heavy on duplicates so equal runs get hit constantly
    { mt19937 rng(907);
      for (int trial = 0; trial < 400; ++trial) {
          int n = 1 + rng() % 12;
          vector<int> a(n);
          for (int &x : a) x = 1 + rng() % 4;
          assert(Solution().sumSubarrayMins(a) == SolutionBrute().sumSubarrayMins(a));
      } }
    // n and values at the stated limits, all equal: sum = 3e4 * (3e4)(3e4+1)/2, far past 2^63/...
    // but well inside long long; check it against the closed form under the modulus.
    { const long long MOD = 1'000'000'007LL;
      int n = 30000, v = 30000;
      vector<int> a(n, v);
      long long subarrays = (long long)n * (n + 1) / 2;           // 450,015,000
      long long want = subarrays % MOD * v % MOD;
      assert(Solution().sumSubarrayMins(a) == (int)want); }
    // n at the limit, strictly increasing: a[i] is the min of exactly the (n - i) subarrays
    // that start at i, so its contribution is a[i] * 1 * (n - i).
    { const long long MOD = 1'000'000'007LL;
      int n = 30000;
      vector<int> a(n);
      for (int i = 0; i < n; ++i) a[i] = i + 1;
      long long want = 0;
      for (int i = 0; i < n; ++i) want = (want + (long long)a[i] * (n - i)) % MOD;
      assert(Solution().sumSubarrayMins(a) == (int)want); }
    puts("sum-of-subarray-minimums: ok");
}
#endif
