// how-many-numbers-are-smaller-than-the-current-number | LC 1365 | Easy | https://leetcode.com/problems/how-many-numbers-are-smaller-than-the-current-number/
// Approaches: 1) brute O(n^2)  2) counting sort over the 0..100 value range O(n + V)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: counting sort. Time O(n + V), Space O(V) with V = 101. PRIMARY.
// Values are bounded by 0 <= nums[i] <= 100, so a 101-slot histogram plus a prefix sum
// answers every query: cnt[v-1] after the prefix pass is "how many values are < v".
// Duplicates are the thing to get right, hence the strict prefix (exclude v itself).
class Solution {
public:
    vector<int> smallerNumbersThanCurrent(vector<int>& nums) {
        array<int, 101> cnt{};
        for (int x : nums) ++cnt[x];
        int running = 0;
        for (int v = 0; v <= 100; ++v) {   // cnt[v] becomes the count of values strictly below v
            int c = cnt[v];
            cnt[v] = running;
            running += c;
        }
        vector<int> res;
        res.reserve(nums.size());
        for (int x : nums) res.push_back(cnt[x]);
        return res;
    }
};

// ===== Approach 1: brute force. Time O(n^2), Space O(1). Kept for the derivation.
// n <= 500 so this actually passes; the counting version is the point of the problem.
class SolutionBrute {
public:
    vector<int> smallerNumbersThanCurrent(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (nums[j] < nums[i]) ++res[i];
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{8,1,2,2,3}; assert((Solution().smallerNumbersThanCurrent(a) == vector<int>{4,0,1,1,3}));
                                assert((SolutionBrute().smallerNumbersThanCurrent(a) == vector<int>{4,0,1,1,3})); }
    { vector<int> a{6,5,4,8};   assert((Solution().smallerNumbersThanCurrent(a) == vector<int>{2,1,0,3})); }
    { vector<int> a{7,7,7,7};   assert((Solution().smallerNumbersThanCurrent(a) == vector<int>{0,0,0,0})); }
    // value-range endpoints, n at its minimum of 2
    { vector<int> a{0,100};     assert((Solution().smallerNumbersThanCurrent(a) == vector<int>{0,1})); }
    // heavy duplicates at both endpoints: every 100 must count all the 0s, not itself
    { vector<int> a{100,0,100,0,0}; assert((Solution().smallerNumbersThanCurrent(a) == vector<int>{3,0,3,0,0})); }
    // n at the stated limit, random values: counting sort must match brute force exactly
    { mt19937 rng(1365);
      for (int trial = 0; trial < 30; ++trial) {
          vector<int> a(500);
          for (int &x : a) x = rng() % 101;
          vector<int> b = a;
          assert(Solution().smallerNumbersThanCurrent(a) == SolutionBrute().smallerNumbersThanCurrent(b));
      } }
    puts("how-many-numbers-are-smaller-than-the-current-number: ok");
}
#endif
