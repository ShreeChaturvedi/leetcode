// find-all-lonely-numbers-in-the-array | LC 2150 | Medium | https://leetcode.com/problems/find-all-lonely-numbers-in-the-array/
// Approaches: 1) frequency map, keep count==1 with no neighbour O(n)  <- primary   2) sort and look at both sides O(n log n)
// C++ only: a Counter would shorten the setup but the logic is the same.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count everything once, then test each distinct value. Time O(n), Space O(n). PRIMARY.
// "Lonely" is two conditions and both are needed: appears exactly once AND neither x-1 nor x+1 is present.
// x-1 can be -1 when x is 0; unordered_map lookup on a missing key is just a miss, so no bounds check.
class Solution {
public:
    vector<int> findLonely(vector<int>& nums) {
        unordered_map<int, int> cnt;
        cnt.reserve(nums.size() * 2);
        for (int x : nums) ++cnt[x];
        vector<int> ans;
        for (auto& [x, c] : cnt)
            if (c == 1 && !cnt.count(x - 1) && !cnt.count(x + 1)) ans.push_back(x);
        return ans;
    }
};

// ===== Approach 2: sort, then a value is lonely iff its neighbours in the sorted array differ by > 1.
// Time O(n log n), Space O(1) beyond the sort. No hashing, and it makes the "exactly once" case visible:
// a duplicate has an equal neighbour, so the >1 gap test rejects it for free.
class SolutionSort {
public:
    vector<int> findLonely(vector<int>& nums) {
        vector<int> a = nums;
        sort(a.begin(), a.end());
        int n = (int)a.size();
        vector<int> ans;
        for (int i = 0; i < n; ++i) {
            bool leftOk  = (i == 0)     || a[i - 1] < a[i] - 1;
            bool rightOk = (i == n - 1) || a[i + 1] > a[i] + 1;
            if (leftOk && rightOk) ans.push_back(a[i]);
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    sort(want.begin(), want.end());                 // the answer may be returned in any order
    for (auto got : {Solution().findLonely(nums), SolutionSort().findLonely(nums)}) {
        sort(got.begin(), got.end());
        assert(got == want);
    }
}

int main() {
    check({10, 6, 5, 8}, {8, 10});                  // sample 1
    check({1, 3, 5, 3}, {1, 5});                    // sample 2, 3 is not lonely because it repeats
    check({0}, {0});                                // single element, and x-1 == -1 is out of range
    check({0, 1}, {});                              // adjacent values, neither is lonely
    check({7, 7}, {});                              // duplicate only
    check({1000000}, {1000000});                    // top of the stated value range
    check({2, 4, 6, 8}, {2, 4, 6, 8});              // gaps of 2 everywhere, all lonely
    check({1, 2, 3, 4, 5}, {});                     // a run, nothing is lonely
    check({5, 5, 7}, {7});                          // 7 survives: 6 and 8 are absent, 5 repeats but 6 is not there
    {                                               // large: 10^5 values spaced 10 apart, all lonely
        vector<int> big;
        for (int i = 0; i < 100000; ++i) big.push_back(i * 10);
        auto got = Solution().findLonely(big);
        sort(got.begin(), got.end());
        assert(got == big);
        assert(got == SolutionSort().findLonely(big));
    }
    puts("find-all-lonely-numbers-in-the-array: ok");
}
#endif
