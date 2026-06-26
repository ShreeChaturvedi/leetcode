// minimum-operations-to-reduce-x-to-zero | LC 1658 | Medium | https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/
// Approaches: 1) invert to "longest middle subarray summing to total - x", sliding window  <- primary  2) prefix-sum hash map, same inversion
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sliding window on the complement. Time O(n), Space O(1). PRIMARY.
// The whole problem is the inversion. You remove a prefix and a suffix, so what is LEFT is one
// contiguous middle block. Removing p + s elements summing to x is the same as keeping a middle block
// summing to total - x, and minimising p + s is maximising that block's length:
//     answer = n - (longest subarray with sum == total - x), or -1 if no such subarray exists.
// Searching prefixes and suffixes directly is a two-dimensional search; this is one dimension.
// nums[i] >= 1, so window sums are strictly increasing in the right endpoint, which is exactly the
// condition that makes a two-pointer window valid. With any negative value present, the window
// argument collapses and you need the prefix-sum map (approach 2), which does not care.
// Two edge cases decide correctness:
//   - target = total - x < 0: x exceeds the whole array, return -1 before the loop.
//   - target == 0: the empty middle block is the answer, so best starts at 0 there and at -1
//     otherwise ("not found"). Starting best at 0 unconditionally makes the unsolvable case report n
//     (sample 2 catches that); starting at -1 unconditionally makes total == x report -1 instead of n
//     (no sample catches that, see SolutionWRONG).
// total <= 1e5 * 1e4 = 1e9 fits int32, but x reaches 1e9 too, so total - x is computed in long long.
class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        int n = (int)nums.size();
        long long total = 0;
        for (int v : nums) total += v;
        long long target = total - x;
        if (target < 0) return -1;
        if (target == 0) return n;                       // remove everything

        int best = -1;
        long long sum = 0;
        for (int l = 0, r = 0; r < n; ++r) {
            sum += nums[r];
            // l can end up at r+1, leaving an empty window with sum 0; harmless, because target > 0
            // by the time we get here, so the empty window can never be mistaken for a match.
            while (sum > target) sum -= nums[l++];
            if (sum == target) best = max(best, r - l + 1);
        }
        return best < 0 ? -1 : n - best;
    }
};

// ===== Approach 2: prefix sums in a hash map. Time O(n), Space O(n).
// first[p] = earliest index whose prefix sum is p. At index r, a middle block ending at r with sum
// target exists iff pre[r+1] - target has been seen; the earliest such index gives the longest block.
// Slower in practice but it survives negative values, which the window does not.
class SolutionPrefixMap {
public:
    int minOperations(vector<int>& nums, int x) {
        int n = (int)nums.size();
        unordered_map<long long, int> first;             // prefix sum -> earliest index it occurs at
        first.reserve(n * 2);
        first[0] = 0;                                    // empty prefix
        long long total = 0;
        for (int v : nums) total += v;
        long long target = total - x, pre = 0;
        if (target < 0) return -1;
        int best = -1;
        if (target == 0) best = 0;                       // the empty block already qualifies
        for (int r = 0; r < n; ++r) {
            pre += nums[r];
            auto it = first.find(pre - target);
            if (it != first.end()) best = max(best, r + 1 - it->second);
            if (!first.count(pre)) first[pre] = r + 1;
        }
        return best < 0 ? -1 : n - best;
    }
};

// ===== WRONG on purpose: the same window, but the empty middle block is never considered.
// best starts at -1 and only a non-empty window can raise it, so total == x reports -1 even though
// removing the entire array is legal. All three samples pass (asserted in main) because none of them
// has total == x: 11 vs 5, 35 vs 4, 30 vs 10. nums = [1,2,3], x = 6 separates it: the answer is 3.
class SolutionWRONG {
public:
    int minOperations(vector<int>& nums, int x) {
        int n = (int)nums.size();
        long long total = 0;
        for (int v : nums) total += v;
        long long target = total - x;
        if (target < 0) return -1;
        int best = -1;
        long long sum = 0;
        for (int l = 0, r = 0; r < n; ++r) {
            sum += nums[r];
            while (sum > target && l <= r) sum -= nums[l++];
            if (sum == target && r >= l) best = max(best, r - l + 1);
        }
        return best < 0 ? -1 : n - best;
    }
};

#ifndef LEETCODE_SUBMIT
static void checkAll(vector<int> nums, int x, int want) {
    assert(Solution().minOperations(nums, x) == want);
    assert(SolutionPrefixMap().minOperations(nums, x) == want);
}

int main() {
    checkAll({1, 1, 4, 2, 3}, 5, 2);            // sample 1: keep [1,1,4], drop the last two
    checkAll({5, 6, 7, 8, 9}, 4, -1);           // sample 2: x is smaller than every element
    checkAll({3, 2, 20, 1, 1, 3}, 10, 5);       // sample 3: keep only [20]
    checkAll({1, 2, 3}, 6, 3);                  // total == x, separates SolutionWRONG (it says -1)
    checkAll({1}, 1, 1);                        // n = 1, exact
    checkAll({1}, 2, -1);                       // n = 1, x exceeds the array
    checkAll({2, 2, 2}, 3, -1);                 // reachable sums are even, x is odd
    checkAll({1, 1, 1, 1}, 2, 2);               // ties: several middles of the same length
    checkAll({10000, 1}, 1, 1);                 // one element from the right end
    checkAll({1, 10000}, 1, 1);                 // and from the left end

    { vector<int> a{1, 1, 4, 2, 3};       assert(SolutionWRONG().minOperations(a, 5) == 2); }
    { vector<int> a{5, 6, 7, 8, 9};       assert(SolutionWRONG().minOperations(a, 4) == -1); }
    { vector<int> a{3, 2, 20, 1, 1, 3};   assert(SolutionWRONG().minOperations(a, 10) == 5); }
    { vector<int> a{1, 2, 3};             assert(SolutionWRONG().minOperations(a, 6) == -1); }   // != 3

    // n and values at the stated limits: 1e5 elements of 1e4, total 1e9. Removing 3 from each end
    // costs 6 operations. O(n^2) over prefixes and suffixes would not finish.
    {
        vector<int> big(100000, 10000);
        checkAll(big, 60000, 6);
        checkAll(big, 1000000000, 100000);      // x == total, the whole array goes
        checkAll(big, 1000000000 - 1, -1);      // one below total is unreachable with all values 1e4
    }
    puts("minimum-operations-to-reduce-x-to-zero: ok");
}
#endif
