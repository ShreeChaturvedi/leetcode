// 4sum | LC 18 | Medium | https://leetcode.com/problems/4sum/
// Approaches: 1) brute O(n^4) with a set to dedupe  2) sort + two fixed indices + two pointers O(n^3) <- primary
// Constraints: 1 <= n <= 200, -1e9 <= nums[i] <= 1e9, -1e9 <= target <= 1e9.
// OVERFLOW: four values near 1e9 sum to 4e9, which does not fit in int. Every sum here is long long.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sort, fix i and j, two pointers on the rest. Time O(n^3), Space O(1) + sort. PRIMARY.
// Sorting buys two things: the two-pointer scan for the inner pair, and dedupe by "skip a value equal
// to the previous one at the same level", which removes the need for a set of results.
class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        for (int i = 0; i + 3 < n; ++i) {
            if (i > 0 && nums[i] == nums[i - 1]) continue;                  // dedupe the first index
            for (int j = i + 1; j + 2 < n; ++j) {
                if (j > i + 1 && nums[j] == nums[j - 1]) continue;          // dedupe the second
                long long need = (long long)target - nums[i] - nums[j];     // long long: target-2e9 underflows int
                int lo = j + 1, hi = n - 1;
                while (lo < hi) {
                    long long s = (long long)nums[lo] + nums[hi];
                    if (s < need) ++lo;
                    else if (s > need) --hi;
                    else {
                        res.push_back({nums[i], nums[j], nums[lo], nums[hi]});
                        while (lo < hi && nums[lo] == nums[lo + 1]) ++lo;   // dedupe the pair
                        while (lo < hi && nums[hi] == nums[hi - 1]) --hi;
                        ++lo; --hi;
                    }
                }
            }
        }
        return res;
    }
};

// ===== Approach 1: brute force, all C(n,4) quadruplets, set-deduped. Time O(n^4 log n), Space O(#res).
// Kept as the cross-check oracle: the sorted-tuple set is what the skip-equal-neighbour trick replaces.
class SolutionBrute {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        int n = nums.size();
        set<vector<int>> uniq;
        for (int a = 0; a < n; ++a)
            for (int b = a + 1; b < n; ++b)
                for (int c = b + 1; c < n; ++c)
                    for (int d = c + 1; d < n; ++d) {
                        long long s = (long long)nums[a] + nums[b] + nums[c] + nums[d];
                        if (s == target) {
                            vector<int> q{nums[a], nums[b], nums[c], nums[d]};
                            sort(q.begin(), q.end());
                            uniq.insert(q);
                        }
                    }
        return {uniq.begin(), uniq.end()};
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<int>> norm(vector<vector<int>> v) {
    for (auto& q : v) sort(q.begin(), q.end());
    sort(v.begin(), v.end());
    return v;
}
static void check(vector<int> nums, int target, vector<vector<int>> want) {
    vector<int> a = nums, b = nums;
    assert(norm(Solution().fourSum(a, target)) == norm(want));
    assert(norm(SolutionBrute().fourSum(b, target)) == norm(want));
}
int main() {
    check({1, 0, -1, 0, -2, 2}, 0, {{-2, -1, 1, 2}, {-2, 0, 0, 2}, {-1, 0, 0, 1}});   // sample 1
    check({2, 2, 2, 2, 2}, 8, {{2, 2, 2, 2}});          // sample 2, one quadruplet from five equal values
    check({1, 2, 3}, 6, {});                            // fewer than four elements
    check({0, 0, 0, 0}, 0, {{0, 0, 0, 0}});             // exactly four, all equal
    check({0, 0, 0, 0}, 1, {});                         // no answer

    // OVERFLOW: 4 * 1e9 = 4e9 wraps to -294967296 in int. A version that sums four ints finds a
    // bogus quadruplet here; the long long version correctly finds none.
    check({1000000000, 1000000000, 1000000000, 1000000000}, -294967296, {});
    check({1000000000, 1000000000, 1000000000, 1000000000}, 1000000000, {});
    // The other direction: target - nums[i] - nums[j] underflows int when both are -1e9.
    check({-1000000000, -1000000000, -1000000000, -1000000000}, -1000000000, {});
    // Genuine hit at the value bounds.
    check({-1000000000, 1000000000, -1000000000, 1000000000}, 0, {{-1000000000, -1000000000, 1000000000, 1000000000}});

    {   // randomized cross-check of the two-pointer dedupe against the brute-force set
        mt19937 rng(18);
        for (int t = 0; t < 200; ++t) {
            int n = 4 + (int)(rng() % 12);
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 15) - 7;      // small range -> lots of duplicates
            int target = (int)(rng() % 21) - 10;
            vector<int> x = a, y = a;
            assert(norm(Solution().fourSum(x, target)) == norm(SolutionBrute().fourSum(y, target)));
        }
    }
    {   // n at the stated limit, all zeros: one quadruplet, and O(n^4) would be 1.6e9 steps
        vector<int> a(200, 0);
        auto got = Solution().fourSum(a, 0);
        assert((got == vector<vector<int>>{{0, 0, 0, 0}}));
    }
    puts("4sum: ok");
}
#endif
