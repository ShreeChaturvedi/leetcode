// two-sum | LC 1 | Easy | https://leetcode.com/problems/two-sum/
// Approaches: 1) brute force O(n^2)  2) hash map, one pass O(n)  <- primary
// C++ only: the Python version is the same algorithm with a dict, nothing new to learn.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: hash map, one pass. Time O(n) avg, Space O(n). PRIMARY.
// Insert AFTER the lookup, otherwise nums[i] matches itself when 2*nums[i] == target.
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> seen;                 // value -> index
        for (int i = 0; i < (int)nums.size(); ++i) {
            auto it = seen.find(target - nums[i]);    // search the COMPLEMENT
            if (it != seen.end()) return {it->second, i};
            seen[nums[i]] = i;
        }
        return {};
    }
};

// ===== Approach 1: brute force. Time O(n^2), Space O(1). The starting point you optimize away from.
class SolutionBrute {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        for (int i = 0; i < (int)nums.size(); ++i)
            for (int j = i + 1; j < (int)nums.size(); ++j)
                if (nums[i] + nums[j] == target) return {i, j};
        return {};
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int target, vector<int> want) {
    for (auto got : {Solution().twoSum(nums, target), SolutionBrute().twoSum(nums, target)}) {
        sort(got.begin(), got.end());                 // index order is not specified
        assert(got == want);
    }
}
int main() {
    check({2, 7, 11, 15}, 9, {0, 1});                 // sample
    check({3, 2, 4}, 6, {1, 2});                      // answer is not the first element
    check({3, 3}, 6, {0, 1});                         // duplicate values, distinct indices
    check({-3, 4, 3, 90}, 0, {0, 2});                 // negatives
    {                                                 // no pair exists
        vector<int> a{1, 2, 3};
        assert(Solution().twoSum(a, 100).empty());
    }
    {                                                 // large: answer at the far end
        vector<int> a(200000);
        iota(a.begin(), a.end(), 0);
        auto got = Solution().twoSum(a, 399997);
        assert((got == vector<int>{199998, 199999}));
    }
    puts("two-sum: ok");
}
#endif
