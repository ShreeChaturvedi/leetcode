// count-partitions-with-even-sum-difference | LC 3432 | Easy | https://leetcode.com/problems/count-partitions-with-even-sum-difference/
// Approaches: 1) parity of the total, O(n)  <- primary  2) prefix-sum scan, O(n), kept for the derivation
// Constraints: 2 <= n <= 100, 1 <= nums[i] <= 100. Total fits in int (<= 10000), no overflow.
//
// left - right = left - (total - left) = 2*left - total. The 2*left term is always even, so the
// difference has the parity of total and does NOT depend on where you cut. Either every one of
// the n-1 splits works or none does. That collapses the problem to one parity check.
//
// The two natural wrong answers are both caught by the official samples, so no WRONG class here:
//   - returning n instead of n-1 (forgetting both sides must be non-empty): sample 1 gives 5, not 4.
//   - counting splits where both halves are even, instead of same-parity: sample 1 gives 3, not 4
//     (the split [10,10,3] | [7,6] is odd-odd, and it counts).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: parity of the total. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int countPartitions(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        return (total % 2 == 0) ? (int)nums.size() - 1 : 0;
    }
};

// ===== Approach 2: prefix-sum scan, test each split. Time O(n), Space O(1).
// The version you write before noticing the 2*left cancellation. Same complexity, but it does
// real work per split; keeping it makes the collapse above obvious by comparison.
class SolutionPrefix {
public:
    int countPartitions(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0), left = 0, ans = 0;
        for (size_t i = 0; i + 1 < nums.size(); ++i) {
            left += nums[i];
            int right = total - left;
            if ((left - right) % 2 == 0) ++ans;             // negative % 2 is 0 or -1, so == 0 is safe
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution s;
    SolutionPrefix p;
    {   vector<int> a{10, 10, 3, 7, 6};  assert(s.countPartitions(a) == 4);  assert(p.countPartitions(a) == 4); }  // sample 1
    {   vector<int> a{1, 2, 2};          assert(s.countPartitions(a) == 0);  assert(p.countPartitions(a) == 0); }  // sample 2
    {   vector<int> a{2, 4, 6, 8};       assert(s.countPartitions(a) == 3);  assert(p.countPartitions(a) == 3); }  // sample 3
    {   vector<int> a{1, 1};             assert(s.countPartitions(a) == 1);  assert(p.countPartitions(a) == 1); }  // n at the minimum, even total
    {   vector<int> a{1, 2};             assert(s.countPartitions(a) == 0);  assert(p.countPartitions(a) == 0); }  // n at the minimum, odd total
    {   vector<int> a{100, 100, 100};    assert(s.countPartitions(a) == 2);  assert(p.countPartitions(a) == 2); }  // all-same even values, total 300
    {   vector<int> a{5, 5, 5};          assert(s.countPartitions(a) == 0);  assert(p.countPartitions(a) == 0); }  // all-same odd values, total odd
    {   vector<int> a{5, 5, 5, 5};       assert(s.countPartitions(a) == 3);  assert(p.countPartitions(a) == 3); }  // all-same odd values, even count

    // n at the stated limit, values at the limit.
    {   vector<int> a(100, 100);         assert(s.countPartitions(a) == 99); assert(p.countPartitions(a) == 99); }
    {   vector<int> a(100, 100); a[0] = 99;
        assert(s.countPartitions(a) == 0);  assert(p.countPartitions(a) == 0); }

    // Cross-check the closed form against the honest scan on random inputs.
    mt19937 rng(7);
    for (int t = 0; t < 2000; ++t) {
        int n = 2 + (int)(rng() % 99);
        vector<int> a(n);
        for (int& x : a) x = 1 + (int)(rng() % 100);
        assert(s.countPartitions(a) == p.countPartitions(a));
    }
    puts("count-partitions-with-even-sum-difference: ok");
}
#endif
