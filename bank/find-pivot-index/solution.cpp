// find-pivot-index | LC 724 | Easy | https://leetcode.com/problems/find-pivot-index/
// Approaches: 1) total sum + running prefix, one pass O(n)  <- primary  2) recompute both sides O(n^2)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one pass with a running left sum. Time O(n), Space O(1). PRIMARY.
// right = total - left - nums[i], so the whole right side is free once the total is known. The
// two traps are both about the ends: index 0 has an empty left side (sum 0, not "no answer") and
// index n-1 has an empty right side, so both are legal pivots and neither may be skipped.
// Values are in [-1000, 1000] with n <= 10^4, so |total| <= 10^7 and int is plenty.
class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        int total = accumulate(nums.begin(), nums.end(), 0);
        int left = 0;
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (left == total - left - nums[i]) return i;   // right side, computed not scanned
            left += nums[i];
        }
        return -1;
    }
};

// ===== Approach 2: for every index, sum both sides from scratch. Time O(n^2), Space O(1).
// Kept because it is the definition, and the one-pass version is just "stop recomputing the same
// prefix". n <= 10^4 makes this 10^8 in the worst case, which is already too slow to rely on.
class SolutionBrute {
public:
    int pivotIndex(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; ++i) {
            int l = 0, r = 0;
            for (int j = 0; j < i; ++j) l += nums[j];
            for (int j = i + 1; j < n; ++j) r += nums[j];
            if (l == r) return i;
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{1,7,3,6,5,6};  assert(Solution().pivotIndex(a) == 3); }   // sample
    { vector<int> a{1,2,3};        assert(Solution().pivotIndex(a) == -1); }  // sample, no pivot
    { vector<int> a{2,1,-1};       assert(Solution().pivotIndex(a) == 0); }   // sample, empty left side
    { vector<int> a{1,-1,0};       assert(Solution().pivotIndex(a) == 2); }   // only the last index, empty right side
    { vector<int> a{5};            assert(Solution().pivotIndex(a) == 0); }   // n = 1, both sides empty
    { vector<int> a{0,0,0,0};      assert(Solution().pivotIndex(a) == 0); }   // all zero, leftmost
    { vector<int> a{-1,-1,0,1,1};  assert(Solution().pivotIndex(a) == -1); }  // negatives, no pivot at all
    { vector<int> a{-1,-1,0,0,-1,-1}; assert(Solution().pivotIndex(a) == 2); } // ties, leftmost index
    {   // cross-check the one-pass answer against the definition on random arrays with negatives
        mt19937 rng(724);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + rng() % 9;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 7) - 3;
            vector<int> b = a;
            assert(Solution().pivotIndex(a) == SolutionBrute().pivotIndex(b));
        }
        vector<int> big(10000, 1000);                       // n and values both at the limit
        assert(Solution().pivotIndex(big) == -1);           // even count of equal positives: none
        big.push_back(1000);
        assert(Solution().pivotIndex(big) == 5000);         // odd count: the exact middle
    }
    puts("find-pivot-index: ok");
}
#endif
