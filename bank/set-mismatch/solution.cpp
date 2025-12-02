// set-mismatch | LC 645 | Easy | https://leetcode.com/problems/set-mismatch/
// Approaches: 1) count array O(n) space  2) sign-mark nums itself, O(1) extra  <- primary
//             3) XOR of everything, split by one differing bit, O(1) extra and no mutation
// Same 1..n-values-as-indices trick as LC 448, but here exactly one value appears twice and exactly
// one is missing, so the duplicate is the slot you try to mark twice.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sign marking. Time O(n), Space O(1) extra. PRIMARY.
// Marking nums[|v|-1] negative records "v seen". Hitting an already-negative slot means this v is
// the duplicate. Whatever slot is still positive at the end names the missing value.
class Solution {
public:
    vector<int> findErrorNums(vector<int>& nums) {
        int n = nums.size(), dup = -1, missing = -1;
        for (int i = 0; i < n; ++i) {
            int j = abs(nums[i]) - 1;
            if (nums[j] < 0) dup = abs(nums[i]);
            else nums[j] = -nums[j];
        }
        for (int i = 0; i < n; ++i)
            if (nums[i] > 0) missing = i + 1;
        for (int i = 0; i < n; ++i) nums[i] = abs(nums[i]);   // restore, the judge reuses nothing but be clean
        return {dup, missing};
    }
};

// ===== Approach 1: count array. Time O(n), Space O(n). The obvious first draft.
class SolutionCount {
public:
    vector<int> findErrorNums(vector<int>& nums) {
        int n = nums.size();
        vector<int> cnt(n + 1, 0);
        for (int v : nums) ++cnt[v];
        int dup = -1, missing = -1;
        for (int v = 1; v <= n; ++v) {
            if (cnt[v] == 2) dup = v;
            if (cnt[v] == 0) missing = v;
        }
        return {dup, missing};
    }
};

// ===== Approach 3: XOR partition. Time O(n), Space O(1), input untouched.
// XOR of nums with 1..n cancels everything except dup ^ missing, which is nonzero. Any set bit of
// that value distinguishes the two: split both nums and 1..n on that bit and XOR each half, and the
// halves collapse to dup and missing individually. A final scan says which of the two is which.
class SolutionXor {
public:
    vector<int> findErrorNums(vector<int>& nums) {
        int n = nums.size(), x = 0;
        for (int v : nums) x ^= v;
        for (int v = 1; v <= n; ++v) x ^= v;
        int bit = x & -x, a = 0, b = 0;
        for (int v : nums) (v & bit) ? a ^= v : b ^= v;
        for (int v = 1; v <= n; ++v) (v & bit) ? a ^= v : b ^= v;
        for (int v : nums)
            if (v == a) return {a, b};
        return {b, a};
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    { auto a = nums; assert(Solution().findErrorNums(a) == want); }
    { auto a = nums; assert(SolutionCount().findErrorNums(a) == want); }
    { auto a = nums; assert(SolutionXor().findErrorNums(a) == want); }
}
int main() {
    check({1, 2, 2, 4}, {2, 3});                       // sample 1
    check({1, 1}, {1, 2});                             // sample 2, n at the minimum
    check({2, 2}, {2, 1});                             // duplicate is the larger value
    check({3, 2, 3, 4, 6, 5}, {3, 1});                 // missing is 1
    check({1, 2, 3, 4, 4}, {4, 5});                    // missing is n
    check({1, 5, 3, 2, 2, 7, 6, 4, 8, 9}, {2, 10});    // unsorted, missing at the top
    {                                                  // large n at the stated limit
        int n = 10000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = i + 1;
        a[7777] = 42;                                  // 42 duplicated, 7778 missing
        auto b = a;
        assert((Solution().findErrorNums(b) == vector<int>{42, 7778}));
        b = a;
        assert((SolutionXor().findErrorNums(b) == vector<int>{42, 7778}));
    }
    puts("set-mismatch: ok");
}
#endif
