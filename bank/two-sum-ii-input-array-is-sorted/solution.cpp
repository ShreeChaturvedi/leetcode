// two-sum-ii-input-array-is-sorted | LC 167 | Medium | https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
// Approaches: 1) two pointers from both ends O(n), O(1) space  <- primary
//             2) binary search for each complement O(n log n)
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

// ===== Approach 2: fix i, binary search the complement in (i, n). Time O(n log n), Space O(1).
// The first thing sortedness buys you, and the step before noticing that the search bound only ever
// moves one way, which is the two-pointer scan.
class SolutionBinary {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int n = numbers.size();
        for (int i = 0; i < n; ++i) {
            int want = target - numbers[i];
            auto it = lower_bound(numbers.begin() + i + 1, numbers.end(), want);
            if (it != numbers.end() && *it == want) return {i + 1, (int)(it - numbers.begin()) + 1};
        }
        return {};
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> a, int target, vector<int> want) {
    assert(Solution().twoSum(a, target) == want);
    assert(SolutionBinary().twoSum(a, target) == want);
}

int main() {
    check({2,7,11,15}, 9, {1,2});                    // sample
    check({2,3,4}, 6, {1,3});                        // sample
    check({-1,0}, -1, {1,2});                        // sample, negatives
    check({1,1}, 2, {1,2});                          // n = 2, equal values
    check({0,0,3,4}, 0, {1,2});                      // duplicate zeros
    check({-1000,-500,0,500,1000}, 0, {1,5});        // value bounds
    {   // n at the stated limit, answer at the ends and then one in from them
        vector<int> a(30000);
        iota(a.begin(), a.end(), 0);
        assert((Solution().twoSum(a, 29999) == vector<int>{1, 30000}));
        assert((Solution().twoSum(a, 30001) == vector<int>{3, 30000}));   // 2 + 29999
        assert((SolutionBinary().twoSum(a, 30001) == vector<int>{3, 30000}));
    }
    puts("two-sum-ii-input-array-is-sorted: ok");
}
#endif
