// find-target-indices-after-sorting-array | LC 2089 | Easy | https://leetcode.com/problems/find-target-indices-after-sorting-array/
// Approaches: 1) count elements below target and equal to target, O(n) no sort  <- primary
//             2) sort, then collect the positions, O(n log n)
//             3) the positions in the ORIGINAL array, the wrong reading
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two counters, no sort. Time O(n), Space O(1) beyond the output. PRIMARY.
// After sorting, every element smaller than target sits before every copy of target, so the copies
// occupy exactly the block [less, less + equal). Sorting is only a way to compute that block, and
// two counters compute it directly. If target is absent, equal is 0 and the block is empty, which
// is the required "return an empty list" with no special case.
class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        int less = 0, equal = 0;
        for (int v : nums) {
            if (v < target) ++less;
            else if (v == target) ++equal;
        }
        vector<int> res;
        for (int i = 0; i < equal; ++i) res.push_back(less + i);
        return res;
    }
};

// ===== Approach 2: sort and read off the positions. Time O(n log n), Space O(1) beyond the output.
// The literal statement. Kept because it is the derivation the counting version compresses.
class SolutionSort {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        vector<int> a = nums;
        sort(a.begin(), a.end());
        vector<int> res;
        for (int i = 0; i < (int)a.size(); ++i)
            if (a[i] == target) res.push_back(i);
        return res;
    }
};

// ===== WRONG: the indices where target sits in the unsorted array.
// The misreading of "target index". The samples kill it on their own: [1,2,5,2,3] with target 2
// has its 2s at original indices 1 and 3, but the answer is 1 and 2. Kept as the assertion that
// the two really do differ, since on a sorted input they coincide.
class SolutionWrong {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        vector<int> res;
        for (int i = 0; i < (int)nums.size(); ++i)
            if (nums[i] == target) res.push_back(i);
        return res;
    }
};
