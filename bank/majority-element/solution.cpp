// majority-element | LC 169 | Easy | https://leetcode.com/problems/majority-element/
// Approaches: 1) hash map count O(n) space  2) sort, take the middle  3) Boyer-Moore vote  <- primary
// "Majority" here means STRICTLY more than n/2 occurrences, and the problem guarantees it exists.
// Both 2 and 3 lean on that guarantee; without it they would need a verification pass.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: Boyer-Moore majority vote. Time O(n), Space O(1). PRIMARY.
// Pair off each candidate occurrence against one non-occurrence and both cancel. A value with
// more than n/2 copies cannot be fully cancelled, so it is whatever survives.
// `count` is not the real frequency, it is only the surplus of the current candidate.
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int cand = 0, count = 0;
        for (int v : nums) {
            if (count == 0) cand = v;             // everything so far cancelled out
            count += (v == cand) ? 1 : -1;
        }
        return cand;                              // guaranteed to exist, so no re-count needed
    }
};

// ===== Approach 2: sort and read the middle. Time O(n log n), Space O(1).
// An element occupying more than half the slots must cover index n/2 wherever its block lands.
class SolutionSort {
public:
    int majorityElement(vector<int>& nums) {
        nth_element(nums.begin(), nums.begin() + nums.size() / 2, nums.end());
        return nums[nums.size() / 2];
    }
};

// ===== Approach 1: count in a hash map. Time O(n), Space O(n). The obvious first answer.
// The follow-up asks for O(1) space, which is exactly what this loses to.
class SolutionCount {
public:
    int majorityElement(vector<int>& nums) {
        unordered_map<int, int> freq;
        for (int v : nums)
            if (++freq[v] > (int)nums.size() / 2) return v;
        return 0;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    { vector<int> a = nums; assert(Solution().majorityElement(a) == want); }
    { vector<int> a = nums; assert(SolutionSort().majorityElement(a) == want); }
    { vector<int> a = nums; assert(SolutionCount().majorityElement(a) == want); }
}
int main() {
    check({3, 2, 3}, 3);                                  // sample
    check({2, 2, 1, 1, 1, 2, 2}, 2);                      // sample: candidate flips mid-scan
    check({1}, 1);                                        // single element
    check({5, 5}, 5);                                     // all the same
    check({1, 2, 3, 4, 5, 5, 5, 5, 5, 5, 5}, 5);          // majority arrives late
    check({5, 5, 5, 5, 5, 5, 5, 1, 2, 3, 4}, 5);          // ...and early
    check({-1000000000, 2, -1000000000}, -1000000000);    // value range limits
    {                                                     // n = 50000, majority is exactly n/2+1
        vector<int> a;
        for (int i = 0; i < 25001; ++i) a.push_back(7);
        for (int i = 0; i < 24999; ++i) a.push_back(i);
        mt19937 rng(42);
        shuffle(a.begin(), a.end(), rng);                 // scattered, so the vote count churns
        check(a, 7);
    }
    puts("majority-element: ok");
}
#endif
