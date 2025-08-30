// 3sum | LC 15 | Medium | https://leetcode.com/problems/3sum/
// Approaches: 1) sort + two pointers O(n^2), O(1) extra  <- primary  2) sort + hash set per i  3) brute O(n^3)
// n <= 3000, values in [-1e5, 1e5]. Triplets must be unique as VALUE multisets, which is the whole
// difficulty: sorting makes duplicates adjacent, so dedup is "skip equal neighbours", not a set of results.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort, fix i, two pointers on the suffix. Time O(n^2), Space O(1) beyond the sort. PRIMARY.
// Three dedup sites, all needed: the fixed element, and both pointers after a hit.
// Early exit: once nums[i] > 0 the whole suffix is positive and can never sum to 0.
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> out;
        for (int i = 0; i + 2 < n; ++i) {
            if (nums[i] > 0) break;                         // sorted: no way back to 0
            if (i > 0 && nums[i] == nums[i - 1]) continue;  // dedup the fixed element
            int lo = i + 1, hi = n - 1;
            while (lo < hi) {
                int sum = nums[i] + nums[lo] + nums[hi];    // |sum| <= 3e5, no overflow
                if (sum < 0) ++lo;
                else if (sum > 0) --hi;
                else {
                    out.push_back({nums[i], nums[lo], nums[hi]});
                    ++lo; --hi;
                    while (lo < hi && nums[lo] == nums[lo - 1]) ++lo;    // dedup left
                    while (lo < hi && nums[hi] == nums[hi + 1]) --hi;    // dedup right
                }
            }
        }
        return out;
    }
};

// ===== Approach 2: sort, fix i, hash set of "seen" over the suffix. Time O(n^2), Space O(n).
// Same shape as two-sum-with-a-hash-map applied n times. Dedup of the pair is handled by only
// recording a hit when nums[j] is the larger of the pair's two values and skipping equal j's.
class SolutionHash {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<vector<int>> out;
        for (int i = 0; i + 2 < n; ++i) {
            if (nums[i] > 0) break;
            if (i > 0 && nums[i] == nums[i - 1]) continue;
            unordered_set<int> seen;
            for (int j = i + 1; j < n; ++j) {
                int need = -nums[i] - nums[j];
                if (seen.count(need)) {
                    out.push_back({nums[i], need, nums[j]});
                    while (j + 1 < n && nums[j] == nums[j + 1]) ++j;     // dedup the pair's larger end
                }
                seen.insert(nums[j]);
            }
        }
        return out;
    }
};

// ===== Approach 3: brute force over all triples, deduped through a set. Time O(n^3 log n), Space O(k).
// Only usable on tiny inputs; kept as the oracle the fast versions are checked against.
class SolutionBrute {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        int n = nums.size();
        set<vector<int>> uniq;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                for (int k = j + 1; k < n; ++k)
                    if (nums[i] + nums[j] + nums[k] == 0) {
                        vector<int> t{nums[i], nums[j], nums[k]};
                        sort(t.begin(), t.end());
                        uniq.insert(t);
                    }
        return {uniq.begin(), uniq.end()};
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<int>> norm(vector<vector<int>> v) {   // triplet order and output order are unspecified
    for (auto& t : v) sort(t.begin(), t.end());
    sort(v.begin(), v.end());
    return v;
}
static void check(vector<int> nums, vector<vector<int>> want) {
    want = norm(want);
    for (auto run : {+[](vector<int> a) { return Solution().threeSum(a); },
                     +[](vector<int> a) { return SolutionHash().threeSum(a); },
                     +[](vector<int> a) { return SolutionBrute().threeSum(a); }})
        assert(norm(run(nums)) == want);
}
int main() {
    check({-1, 0, 1, 2, -1, -4}, {{-1, -1, 2}, {-1, 0, 1}});   // sample 1
    check({0, 1, 1}, {});                                      // sample 2
    check({0, 0, 0}, {{0, 0, 0}});                             // sample 3
    check({0, 0, 0, 0}, {{0, 0, 0}});                          // four zeros still yield ONE triplet
    check({1, 2, 3}, {});                                      // all positive, the early break path
    check({-1, -2, -3}, {});                                   // all negative
    check({-2, 0, 1, 1, 2}, {{-2, 0, 2}, {-2, 1, 1}});         // duplicate pair values inside a hit
    check({-4, -2, -2, -2, 0, 1, 2, 2, 2, 3, 3, 4, 4, 6, 6},
          {{-4, -2, 6}, {-4, 0, 4}, {-4, 1, 3}, {-4, 2, 2}, {-2, -2, 4}, {-2, 0, 2}});
    check({100000, -100000, 0}, {{-100000, 0, 100000}});       // value bounds
    {   // no zero-sum triplet at all despite many candidates
        vector<int> a(50);
        iota(a.begin(), a.end(), 1);
        assert(Solution().threeSum(a).empty());
    }
    {   // stress: n = 3000 (the stated limit) of all zeros -> exactly one triplet, and O(n^2) must
        // not degrade to O(n^3) here, which is what the "skip equal neighbours" dedup guarantees.
        vector<int> a(3000, 0);
        auto got = Solution().threeSum(a);
        assert((got == vector<vector<int>>{{0, 0, 0}}));
        assert(SolutionHash().threeSum(a) == got);
    }
    {   // stress: n = 3000 distinct values, cross-check the two fast approaches against each other
        vector<int> a;
        mt19937 rng(7);
        for (int i = 0; i < 3000; ++i) a.push_back((int)(rng() % 2001) - 1000);
        assert(norm(Solution().threeSum(a)) == norm(SolutionHash().threeSum(a)));
    }
    puts("3sum: ok");
}
#endif
