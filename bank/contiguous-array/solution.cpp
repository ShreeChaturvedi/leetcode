// contiguous-array | LC 525 | Medium | https://leetcode.com/problems/contiguous-array/
// Approaches: 1) brute force over every subarray O(n^2)  2) running balance + first-index hash map O(n)  <- primary
// C++ only: the balance/prefix-index trick is language independent.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: map 0 -> -1, keep a running sum, remember where each balance first appeared.
// Time O(n), Space O(n). PRIMARY.
// Equal counts of 0 and 1 in nums[i+1..j] means balance[j] == balance[i], so the answer is the widest
// gap between two equal balances. Store only the FIRST index for a balance: it maximises j - i.
// Seed the map with balance 0 at index -1 so a prefix that is already balanced is measured correctly.
class Solution {
public:
    int findMaxLength(vector<int>& nums) {
        unordered_map<int, int> firstAt;
        firstAt.reserve(nums.size() * 2);
        firstAt[0] = -1;
        int balance = 0, best = 0;
        for (int i = 0; i < (int)nums.size(); ++i) {
            balance += nums[i] == 1 ? 1 : -1;
            auto it = firstAt.find(balance);
            if (it != firstAt.end()) best = max(best, i - it->second);
            else firstAt[balance] = i;              // only the first occurrence, never overwrite
        }
        return best;
    }
};

// ===== Approach 1: every subarray, tracked with a running balance. Time O(n^2), Space O(1).
// The derivation: seeing that the inner loop only ever asks "is this balance zero again" is what
// suggests indexing prefixes by balance.
class SolutionBrute {
public:
    int findMaxLength(vector<int>& nums) {
        int n = (int)nums.size(), best = 0;
        for (int i = 0; i < n; ++i) {
            int balance = 0;
            for (int j = i; j < n; ++j) {
                balance += nums[j] == 1 ? 1 : -1;
                if (balance == 0) best = max(best, j - i + 1);
            }
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().findMaxLength(nums) == want);
    assert(SolutionBrute().findMaxLength(nums) == want);
}

int main() {
    check({0, 1}, 2);                               // sample 1
    check({0, 1, 0}, 2);                            // sample 2
    check({0, 1, 1, 1, 1, 1, 0, 0, 0}, 6);          // sample 3, the answer is not a prefix
    check({0}, 0);                                  // single element, no balanced subarray
    check({1, 1, 1}, 0);                            // all ones
    check({0, 0, 1, 1}, 4);                         // the whole array balances
    check({1, 1, 0, 0, 1, 0}, 6);                    // balance returns to 0 only at the very end
    check({0, 0, 1, 0, 0, 0, 1, 1}, 6);             // best window is in the middle: indices 2..7
    {                                               // 10^5, alternating: the whole array is balanced
        vector<int> big(100000);
        for (size_t i = 0; i < big.size(); ++i) big[i] = int(i % 2);
        assert(Solution().findMaxLength(big) == 100000);
    }
    {                                               // 10^5 with a long unbalanced head: O(n^2) would die here
        vector<int> big(50000, 1);
        for (int i = 0; i < 50000; ++i) { big.push_back(1); big.push_back(0); }
        // 50000 ones, then 50000 (1,0) pairs. Balance never returns below its start until the pairs,
        // so the widest equal-balance gap is the pair region: 100000 long.
        assert(Solution().findMaxLength(big) == 100000);
    }
    {                                               // randomised cross-check against the brute force
        mt19937 rng(525);
        for (int t = 0; t < 300; ++t) {
            int n = (int)(rng() % 40) + 1;
            vector<int> a(n);
            for (int& x : a) x = int(rng() % 2);
            assert(Solution().findMaxLength(a) == SolutionBrute().findMaxLength(a));
        }
    }
    puts("contiguous-array: ok");
}
#endif
