// find-all-numbers-disappeared-in-an-array | LC 448 | Easy | https://leetcode.com/problems/find-all-numbers-disappeared-in-an-array/
// Approaches: 1) seen[] bitmap O(n) space  2) sign-mark nums itself, O(1) extra  <- primary
//             3) cyclic sort, put v at index v-1, then scan
// The whole trick is the guarantee 1 <= nums[i] <= n: every value is a legal index into the array,
// so the array can be its own hash set.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sign marking. Time O(n), Space O(1) extra. PRIMARY (answers the follow-up).
// Pass 1: for each value v, flip the sign of nums[|v|-1] to record "v was seen". Reading through
// abs() is mandatory because an earlier mark may already have negated the slot you are reading.
// Pass 2: an index still holding a positive value was never marked, so i+1 is missing.
class Solution {
public:
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; ++i) {
            int j = abs(nums[i]) - 1;
            if (nums[j] > 0) nums[j] = -nums[j];   // idempotent: duplicates mark the same slot
        }
        vector<int> out;
        for (int i = 0; i < n; ++i)
            if (nums[i] > 0) out.push_back(i + 1);
        return out;
    }
};

// ===== Approach 1: separate seen bitmap. Time O(n), Space O(n). The obvious first draft.
// Identical work, but it needs a second array and does not mutate the input.
class SolutionSeen {
public:
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        int n = nums.size();
        vector<char> seen(n + 1, 0);
        for (int v : nums) seen[v] = 1;
        vector<int> out;
        for (int v = 1; v <= n; ++v)
            if (!seen[v]) out.push_back(v);
        return out;
    }
};

// ===== Approach 3: cyclic sort. Time O(n) amortized, Space O(1) extra.
// Swap each value home (v belongs at index v-1) until the slot already holds it or holds a
// duplicate. Every swap places one value permanently, so the total swap count is < n.
class SolutionCyclic {
public:
    vector<int> findDisappearedNumbers(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; ++i)
            while (nums[i] != nums[nums[i] - 1]) swap(nums[i], nums[nums[i] - 1]);
        vector<int> out;
        for (int i = 0; i < n; ++i)
            if (nums[i] != i + 1) out.push_back(i + 1);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    { auto a = nums; assert(Solution().findDisappearedNumbers(a) == want); }
    { auto a = nums; assert(SolutionSeen().findDisappearedNumbers(a) == want); }
    { auto a = nums; assert(SolutionCyclic().findDisappearedNumbers(a) == want); }
}
int main() {
    check({4, 3, 2, 7, 8, 2, 3, 1}, {5, 6});          // sample 1
    check({1, 1}, {2});                                // sample 2
    check({1}, {});                                    // n == 1, nothing missing
    check({2, 2}, {1});                                // single value repeated, 1 missing
    check({1, 2, 3, 4, 5}, {});                        // a full permutation
    check({3, 3, 3, 3}, {1, 2, 4});                    // one value fills everything
    {                                                  // large: every even number missing
        int n = 100000;
        vector<int> a(n), want;
        for (int i = 0; i < n; ++i) a[i] = (i % 2 == 0) ? i + 1 : 1;
        for (int v = 2; v <= n; ++v)
            if (v % 2 == 0) want.push_back(v);
        auto b = a;
        assert(Solution().findDisappearedNumbers(b) == want);
        b = a;
        assert(SolutionCyclic().findDisappearedNumbers(b) == want);
    }
    puts("find-all-numbers-disappeared-in-an-array: ok");
}
#endif
