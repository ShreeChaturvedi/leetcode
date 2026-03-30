// unique-middle-element | LC 3978 | Easy | https://leetcode.com/problems/unique-middle-element/
// Approaches: 1) count occurrences of nums[n/2] in one pass, O(n) time O(1) space  <- primary
//             2) frequency array over the value range 1..100, O(n) time O(100) space
//
// n is odd and >= 1, so the middle index is exactly n / 2 with integer division and always exists.
// "appears exactly once in the array" is over the WHOLE array, and the middle position itself is one
// of those occurrences, so the count is >= 1 by construction and the test is count == 1, not count == 0.
// n == 1 is legal: the single element is the middle and appears once, so the answer is true.
// Values are 1..100 and n <= 100, so nothing here overflows and a 101-slot table is enough.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count the middle value. Time O(n), Space O(1). PRIMARY.
// Short-circuits as soon as a second occurrence turns up, which is the only early exit available.
class Solution {
public:
    bool isMiddleElementUnique(vector<int>& nums) {
        int mid = nums[nums.size() / 2], seen = 0;
        for (int x : nums)
            if (x == mid && ++seen > 1) return false;
        return true;
    }
};

// ===== Approach 2: tally every value first. Time O(n), Space O(101).
// Worth keeping only because it is the shape you want when the question becomes "which values are
// unique" rather than "is this one value unique"; for a single query it does strictly more work.
class SolutionFreq {
public:
    bool isMiddleElementUnique(vector<int>& nums) {
        array<int, 101> cnt{};
        for (int x : nums) ++cnt[x];
        return cnt[nums[nums.size() / 2]] == 1;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
void check(vector<int> nums, bool want) {
    assert(Solution().isMiddleElementUnique(nums) == want);
    assert(SolutionFreq().isMiddleElementUnique(nums) == want);
}
}  // namespace

int main() {
    check({1, 2, 3}, true);   // sample 1: middle 2 appears once
    check({1, 2, 2}, false);  // sample 2: middle is nums[1] == 2, which appears twice

    check({7}, true);           // n == 1, the element is its own middle
    check({5, 5, 5}, false);    // all the same
    check({1, 1, 2, 1, 1}, true);   // the middle is unique while everything around it repeats
    check({2, 1, 2, 1, 2}, false);  // duplicates sit on both sides of the middle
    check({1, 2, 3, 2, 1}, true);   // palindrome, middle still unique
    check({100, 1, 100}, true);     // the repeat is the pair of ends; the middle is still unique

    // boundary values of the stated range
    check({1, 100, 1}, true);   // middle 100 unique, ends duplicated
    check({100, 100, 100}, false);

    // n at the stated limit, 99 elements (n must be odd, so 99 not 100)
    {
        vector<int> a(99, 4);
        a[49] = 9;                // middle is the only 9
        check(a, true);
        a[0] = 9;                 // now it has a twin far from the middle
        check(a, false);
    }

    // every distinct value: the middle is unique whatever it is
    {
        vector<int> a(99);
        iota(a.begin(), a.end(), 1);
        check(a, true);
    }

    puts("unique-middle-element: ok");
}
#endif
