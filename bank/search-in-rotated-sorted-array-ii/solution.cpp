// search-in-rotated-sorted-array-ii | LC 81 | Medium | https://leetcode.com/problems/search-in-rotated-sorted-array-ii/
// Approaches: 1) binary search with the ambiguity shrink, O(log n) average, O(n) worst  <- primary
//             2) LC 33's duplicate-free binary search, kept ONLY to show where it breaks
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search, shrink when the halves are indistinguishable.
// Time O(log n) average, O(n) worst. Space O(1). PRIMARY.
//
// THE POINT OF THIS FILE. LC 33 (`search-in-rotated-sorted-array`, distinct values) rests on one
// fact: after splitting a rotated sorted array at mid, at least one half is sorted, and you can tell
// WHICH by a single comparison, nums[lo] <= nums[mid]. Duplicates destroy the second half of that
// sentence. The fact still holds, the test no longer detects it.
//
// The counterexample, and the only one worth memorizing:
//
//     nums = [1, 0, 1, 1, 1], target = 0
//     lo = 0, mid = 2, hi = 4.  nums[lo] = 1, nums[mid] = 1, nums[hi] = 1.
//
// nums[lo] <= nums[mid] says "left half is sorted", so LC 33 checks 0 in [nums[0], nums[2]) =
// [1, 1), fails, and discards the left half. The 0 was in the left half. It returns false.
//
// Mirror it and the mirror breaks too: [1, 1, 1, 0, 1] with the >= form drops the right half. No
// comparison of three equal values can tell the two cases apart, because the two arrays are locally
// identical at lo, mid, hi. This is not a bug in a particular formulation; the information is not
// there.
//
// The fix is to admit it. When nums[lo] == nums[mid] && nums[mid] == nums[hi], no half can be ruled
// out, so give up on halving and peel one element off each end. That costs a step but strictly
// shrinks the window, so it terminates. Everywhere else at least one of the two ends differs from
// mid and the LC 33 logic is sound again.
//
// Complexity: the shrink is O(1) work but only removes 2 elements, so [1,1,...,1,0] searching for 0
// degrades to O(n). That is the answer to the follow-up, and it is unavoidable: with n-1 copies of
// one value, an adversary can hide the target anywhere and any algorithm must look at O(n) cells.
// LC 33's guaranteed O(log n) is bought entirely by "all values distinct".
//
// Note the return type is bool, not int. With duplicates an index is not well defined.
class Solution {
public:
    bool search(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return true;

            if (nums[lo] == nums[mid] && nums[mid] == nums[hi]) {
                // Indistinguishable: neither half can be excluded. Peel both ends.
                ++lo;
                --hi;
            } else if (nums[lo] <= nums[mid]) {
                // Left half [lo, mid] is genuinely sorted (the equality case was just excluded).
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {
                // Right half [mid, hi] is genuinely sorted.
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return false;
    }
};

// ===== Approach 2: LC 33's search, unchanged. WRONG HERE. Kept as the exhibit.
// Identical to approach 1 minus the ambiguity branch. The randomized test below runs it against the
// correct answer and asserts it disagrees on the known counterexample, so the file breaks loudly if
// anyone "simplifies" the primary into this.
class SolutionNoDupHandling {
public:
    bool search(vector<int>& nums, int target) {
        int lo = 0, hi = (int)nums.size() - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[mid] == target) return true;
            if (nums[lo] <= nums[mid]) {
                if (nums[lo] <= target && target < nums[mid]) hi = mid - 1;
                else lo = mid + 1;
            } else {
                if (nums[mid] < target && target <= nums[hi]) lo = mid + 1;
                else hi = mid - 1;
            }
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> a{2, 5, 6, 0, 0, 1, 2};
        assert(Solution().search(a, 0) == true);
    }
    {   // sample 2
        vector<int> a{2, 5, 6, 0, 0, 1, 2};
        assert(Solution().search(a, 3) == false);
    }
    {   // THE counterexample: the plateau at lo/mid/hi that fools LC 33's sorted-half test
        vector<int> a{1, 0, 1, 1, 1};
        assert(Solution().search(a, 0) == true);
        assert(SolutionNoDupHandling().search(a, 0) == false);   // documents the failure
    }
    {   // the mirror image, which breaks the opposite formulation
        vector<int> a{1, 1, 1, 0, 1};
        assert(Solution().search(a, 0) == true);
    }
    {   // n == 1, the stated minimum, hit and miss
        vector<int> a{1};
        assert(Solution().search(a, 1) == true);
        assert(Solution().search(a, 0) == false);
    }
    {   // every element identical: the worst case for the shrink, target absent
        vector<int> a(5000, 3);
        assert(Solution().search(a, 3) == true);
        assert(Solution().search(a, 4) == false);
    }
    {   // rotation of zero, i.e. plainly sorted with duplicates
        vector<int> a{1, 1, 2, 2, 3, 3};
        assert(Solution().search(a, 2) == true);
        assert(Solution().search(a, 0) == false);
        assert(Solution().search(a, 4) == false);
    }
    {   // value-range boundaries, -1e4 .. 1e4
        vector<int> a{0, 10000, -10000, -10000, 0};   // rotation of {-10000,-10000,0,0,10000}
        assert(Solution().search(a, -10000) == true);
        assert(Solution().search(a, 10000) == true);
        assert(Solution().search(a, 5) == false);
    }
    {   // randomized: every rotation of every small sorted multiset, every plausible target.
        // Linear scan is the oracle. Also counts how often the naive version is wrong.
        mt19937 rng(81);
        int naiveWrong = 0;
        for (int t = 0; t < 3000; ++t) {
            int n = 1 + rng() % 9;
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 4);
            sort(a.begin(), a.end());
            rotate(a.begin(), a.begin() + rng() % n, a.end());
            for (int target = -1; target <= 4; ++target) {
                bool want = find(a.begin(), a.end(), target) != a.end();
                assert(Solution().search(a, target) == want);
                if (SolutionNoDupHandling().search(a, target) != want) ++naiveWrong;
            }
        }
        assert(naiveWrong > 0);   // if this ever fires as 0, the exhibit stopped being an exhibit
    }
    {   // stress at the stated limit: n = 5000 with heavy duplication, worst-case O(n) path
        int n = 5000;
        vector<int> a(n, 7);
        a[n - 1] = 6;
        rotate(a.begin(), a.begin() + 1234, a.end());   // still a rotated sorted array
        assert(Solution().search(a, 6) == true);
        assert(Solution().search(a, 8) == false);
    }
    puts("search-in-rotated-sorted-array-ii: ok");
}
#endif
