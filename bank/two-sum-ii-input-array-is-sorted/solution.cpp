// two-sum-ii-input-array-is-sorted | LC 167 | Medium | https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
// Approaches: 1) two pointers from both ends O(n), O(1) space  <- primary
// Not two-sum (LC 1): the input is sorted, the answer is 1-INDEXED, and O(1) extra space is required,
// which rules out the hash map.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers. Time O(n), Space O(1). PRIMARY.
// Sorted input makes the sum monotone in each pointer. If numbers[l] + numbers[r] is too big, no
// partner for r exists to the left of r either (every candidate is >= numbers[l]), so r is finished;
// symmetrically for l. Each step discards one index, so the scan is linear.
class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int l = 0, r = numbers.size() - 1;
        while (l < r) {
            int sum = numbers[l] + numbers[r];
            if (sum == target) return {l + 1, r + 1};    // 1-indexed
            if (sum < target) ++l;
            else --r;
        }
        return {};                                       // unreachable: exactly one solution exists
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{2,7,11,15};  assert((Solution().twoSum(a, 9)  == vector<int>{1,2})); }   // sample
    { vector<int> a{2,3,4};      assert((Solution().twoSum(a, 6)  == vector<int>{1,3})); }   // sample
    { vector<int> a{-1,0};       assert((Solution().twoSum(a, -1) == vector<int>{1,2})); }   // sample, negatives
    { vector<int> a{1,1};        assert((Solution().twoSum(a, 2)  == vector<int>{1,2})); }   // n = 2, equal values
    { vector<int> a{0,0,3,4};    assert((Solution().twoSum(a, 0)  == vector<int>{1,2})); }   // duplicate zeros
    { vector<int> a{-1000,-500,0,500,1000}; assert((Solution().twoSum(a, 0) == vector<int>{1,5})); }  // value bounds
    {   // n at the stated limit, answer in the middle: 0..29999 with target 29999 -> 0 + 29999
        vector<int> a(30000);
        iota(a.begin(), a.end(), 0);
        assert((Solution().twoSum(a, 29999) == vector<int>{1, 30000}));
        assert((Solution().twoSum(a, 30001) == vector<int>{3, 30000}));   // 2 + 29999
    }
    puts("two-sum-ii-input-array-is-sorted: ok");
}
#endif
