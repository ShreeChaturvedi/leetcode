// find-the-duplicate-number | LC 287 | Medium | https://leetcode.com/problems/find-the-duplicate-number/
// Approaches: 1) Floyd cycle detection O(n) time O(1) space <- primary  2) binary search on the value O(n log n)
// Constraints: n + 1 values in [1, n], exactly one value repeated (possibly many times).
// The follow-up is the whole problem: read-only array, O(1) extra space. A hash set or a sort both
// answer it and both violate one of those, so neither is kept here.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Floyd's tortoise and hare. Time O(n), Space O(1). PRIMARY.
// Read the array as a functional graph i -> nums[i]. Every index in [0, n] has an outgoing edge and
// values live in [1, n], so index 0 is never a target: start there and you can never re-enter it.
// Two indices share a value exactly when two nodes point at the same node, which is a cycle entrance
// with two incoming edges. So "find the duplicate" is "find the cycle entrance", and that is Floyd:
// phase 1 meets somewhere inside the cycle, phase 2 walks one pointer from the start and one from
// the meeting point at equal speed, and they collide at the entrance.
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int slow = nums[0], fast = nums[0];
        do {                                             // do-while: they start equal
            slow = nums[slow];
            fast = nums[nums[fast]];
        } while (slow != fast);
        slow = nums[0];
        while (slow != fast) {                           // both now move one step at a time
            slow = nums[slow];
            fast = nums[fast];
        }
        return slow;
    }
};

// ===== Approach 2: binary search over the value range. Time O(n log n), Space O(1).
// Count how many entries are <= mid. Without a duplicate that count is exactly mid. The duplicate
// pushes the count above mid for every mid at or past it, so the predicate "count > mid" is
// monotone and the first mid where it holds is the answer.
class SolutionBinary {
public:
    int findDuplicate(vector<int>& nums) {
        int lo = 1, hi = (int)nums.size() - 1;           // values live in [1, n], n = size - 1
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            int cnt = 0;
            for (int v : nums) cnt += (v <= mid);
            if (cnt > mid) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};

// ===== Approach 3: count bits. Time O(n log n), Space O(1).
// Per bit position, compare the number of set bits in nums against the number in 1..n. The excess
// can only come from the extra copies of the duplicate, so a positive excess means that bit is set
// in the answer. Works even when the duplicate appears many times.
class SolutionBits {
public:
    int findDuplicate(vector<int>& nums) {
        int n = (int)nums.size() - 1, ans = 0;
        for (int b = 0; b < 20; ++b) {                   // n <= 1e5 < 2^17
            long long have = 0, want = 0;
            for (int v : nums) have += (v >> b) & 1;
            for (int v = 1; v <= n; ++v) want += (v >> b) & 1;
            if (have > want) ans |= 1 << b;
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    const vector<int> orig = nums;
    assert(Solution().findDuplicate(nums) == want);
    assert(SolutionBinary().findDuplicate(nums) == want);
    assert(SolutionBits().findDuplicate(nums) == want);
    assert(nums == orig);                                // the follow-up: the input stays read-only
}
int main() {
    check({1, 3, 4, 2, 2}, 2);                           // sample 1
    check({3, 1, 3, 4, 2}, 3);                           // sample 2
    check({3, 3, 3, 3, 3}, 3);                           // sample 3: repeated many times
    check({1, 1}, 1);                                    // smallest possible input, n = 1
    check({2, 2, 2, 2, 2}, 2);                           // all same, duplicate is not nums[0]'s target
    check({1, 4, 4, 2, 3}, 4);                           // duplicate adjacent
    check({2, 5, 9, 6, 9, 3, 8, 9, 7, 1}, 9);            // duplicate appears three times
    {                                                    // large: n = 1e5, would TLE at O(n^2)
        int n = 100000;
        vector<int> a(n + 1);
        for (int i = 0; i < n; ++i) a[i] = i + 1;
        a[n] = 77777;                                    // the duplicate
        mt19937 rng(1);
        shuffle(a.begin(), a.end(), rng);
        assert(Solution().findDuplicate(a) == 77777);
        assert(SolutionBinary().findDuplicate(a) == 77777);
        assert(SolutionBits().findDuplicate(a) == 77777);
    }
    puts("find-the-duplicate-number: ok");
}
#endif
