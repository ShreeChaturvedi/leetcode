// contains-duplicate | LC 217 | Easy | https://leetcode.com/problems/contains-duplicate/
// Approaches: 1) sort + adjacent scan O(n log n)  2) hash set, early exit O(n)  <- primary
// C++ only: every language spells this "put it in a set", nothing new to learn elsewhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: hash set. Time O(n) avg, Space O(n). PRIMARY.
// insert() returns {iterator, inserted}; .second == false means the value was already there.
// Early exit matters: a duplicate at index 1 costs 2 inserts, not n.
class Solution {
public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;
        seen.reserve(nums.size() * 2);            // avoid rehashing at 1e5 elements
        for (int x : nums)
            if (!seen.insert(x).second) return true;
        return false;
    }
};

// ===== Approach 1: sort, then compare neighbours. Time O(n log n), Space O(1) extra.
// The trade the hash set makes explicit: buy O(n) time with O(n) space. This one mutates
// the input, which is the real cost of "O(1) space" here.
class SolutionSort {
public:
    bool containsDuplicate(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        for (size_t i = 1; i < nums.size(); ++i)
            if (nums[i] == nums[i - 1]) return true;
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, bool want) {
    vector<int> copy = nums;
    assert(Solution().containsDuplicate(nums) == want);
    assert(SolutionSort().containsDuplicate(copy) == want);   // sort version mutates, so use a copy
}
int main() {
    check({1, 2, 3, 1}, true);                    // sample 1
    check({1, 2, 3, 4}, false);                   // sample 2
    check({1, 1, 1, 3, 3, 4, 3, 2, 4, 2}, true);  // sample 3
    check({1}, false);                            // single element (n >= 1 per constraints)
    check({-1000000000, 1000000000, 0}, false);   // value range boundaries, all distinct
    check({-1000000000, 0, -1000000000}, true);   // duplicate at the negative boundary
    {                                             // n = 1e5 all distinct: O(n^2) would die here
        vector<int> a(100000);
        iota(a.begin(), a.end(), -50000);
        assert(Solution().containsDuplicate(a) == false);
        a.back() = a.front();                     // one duplicate, at the far end
        assert(Solution().containsDuplicate(a) == true);
    }
    puts("contains-duplicate: ok");
}
#endif
