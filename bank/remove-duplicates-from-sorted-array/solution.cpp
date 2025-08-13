// remove-duplicates-from-sorted-array | LC 26 | Easy | https://leetcode.com/problems/remove-duplicates-from-sorted-array/
// Approaches: 1) two pointers, write index  <- primary
// The judge checks nums[0..k-1] only; whatever sits past k is ignored.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: slow/fast pointers. Time O(n), Space O(1). PRIMARY.
// The array is sorted, so a duplicate is always adjacent to its twin: one comparison against
// the last value written is enough, no set needed. `k` doubles as the write cursor and the
// answer. Start at 1 because nums[0] is always kept (n >= 1 by the constraints).
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) return 0;
        int k = 1;
        for (int i = 1; i < (int)nums.size(); ++i)
            if (nums[i] != nums[k - 1]) nums[k++] = nums[i];
        return k;
    }
};

// ===== Variant: same scan written against the previous SOURCE element instead of the last
// written one. Identical here, but it is the version that generalizes to "at most twice"
// (LC 80), where you compare nums[i] against nums[k - 2].
class SolutionPrevSource {
public:
    int removeDuplicates(vector<int>& nums) {
        int k = 0;
        for (int i = 0; i < (int)nums.size(); ++i)
            if (i == 0 || nums[i] != nums[i - 1]) nums[k++] = nums[i];
        return k;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    for (int which = 0; which < 2; ++which) {
        vector<int> a = nums;
        int k = which ? SolutionPrevSource().removeDuplicates(a)
                      : Solution().removeDuplicates(a);
        assert(k == (int)want.size());
        assert(vector<int>(a.begin(), a.begin() + k) == want);   // only the prefix matters
    }
}
int main() {
    check({1, 1, 2}, {1, 2});                             // sample
    check({0, 0, 1, 1, 1, 2, 2, 3, 3, 4}, {0, 1, 2, 3, 4});  // sample
    check({1}, {1});                                      // single element
    check({2, 2, 2, 2}, {2});                             // all the same
    check({1, 2, 3}, {1, 2, 3});                          // already distinct
    check({-100, -100, 0, 0, 100}, {-100, 0, 100});       // negatives, sorted
    {                                                     // 30000 = n limit, every value twice
        vector<int> a, want;
        for (int v = 0; v < 15000; ++v) { a.push_back(v); a.push_back(v); want.push_back(v); }
        check(a, want);
    }
    puts("remove-duplicates-from-sorted-array: ok");
}
#endif
