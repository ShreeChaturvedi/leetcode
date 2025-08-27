// single-element-in-a-sorted-array | LC 540 | Medium | https://leetcode.com/problems/single-element-in-a-sorted-array/
// Approaches: 1) XOR everything O(n)  2) binary search on pair parity O(log n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: binary search on even indices. Time O(log n), Space O(1). PRIMARY.
// Before the single element every pair starts at an even index: nums[2i] == nums[2i+1].
// After it, that alignment breaks. Snap mid down to an even index and test nums[mid] == nums[mid+1]:
// true means the single element is strictly to the right, false means it is at mid or to the left.
// The problem asks for O(log n) time and O(1) space, so the O(n) XOR does not satisfy it.
class Solution {
public:
    int singleNonDuplicate(vector<int>& nums) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            mid -= (mid & 1);                          // force even, so mid+1 is its partner slot
            if (nums[mid] == nums[mid + 1]) lo = mid + 2;   // pairing still intact, go right
            else hi = mid;                             // break is here or earlier
        }
        return nums[lo];
    }
};

// ===== Approach 1: XOR fold. Time O(n), Space O(1). Ignores the sortedness, so it misses the bound.
// Every paired value cancels itself; the survivor is the single one. Worth keeping because it is the
// answer when the array is NOT sorted, and it shows exactly which hypothesis the log(n) version buys.
class SolutionXor {
public:
    int singleNonDuplicate(vector<int>& nums) {
        int x = 0;
        for (int v : nums) x ^= v;
        return x;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().singleNonDuplicate(nums) == want);
    assert(SolutionXor().singleNonDuplicate(nums) == want);
}
int main() {
    check({1, 1, 2, 3, 3, 4, 4, 8, 8}, 2);            // sample 1
    check({3, 3, 7, 7, 10, 11, 11}, 10);              // sample 2
    check({1}, 1);                                    // single element, whole array
    check({1, 1, 2}, 2);                              // answer at the last index
    check({2, 3, 3}, 2);                              // answer at index 0
    check({0, 0, 1, 1, 2}, 2);                        // value 0 present, XOR must not be confused
    {                                                 // stress: n at the limit, odd one at the end
        int n = 99999;                                // 49999 pairs + 1
        vector<int> a;
        for (int v = 0; v < 49999; ++v) { a.push_back(v); a.push_back(v); }
        a.push_back(100000);
        assert((int)a.size() == n);
        assert(Solution().singleNonDuplicate(a) == 100000);
    }
    {                                                 // stress: odd one at the very front
        vector<int> a{0};
        for (int v = 1; v <= 49999; ++v) { a.push_back(v); a.push_back(v); }
        assert(Solution().singleNonDuplicate(a) == 0);
    }
    puts("single-element-in-a-sorted-array: ok");
}
#endif
