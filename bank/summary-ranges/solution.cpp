// summary-ranges | LC 228 | Easy | https://leetcode.com/problems/summary-ranges/
// Approaches: 1) one linear scan, extend a run while the next value is exactly +1 O(n)  <- primary
//             2) set-based reconstruction, kept only as the test oracle
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: single scan. Time O(n), Space O(1) beyond the output. PRIMARY.
// The array is sorted and unique, so a range is exactly a maximal run of consecutive integers.
// Extend while nums[j] + 1 == nums[j + 1], then emit "a" or "a->b".
// On overflow, and this is worth being exact about because the bounds do reach both ends of int:
//   - `nums[j + 1] - nums[j] == 1` DOES overflow. With nums = {INT_MIN, INT_MAX} the difference is
//     2^32 - 1, which is UB in int.
//   - `nums[j] + 1 == nums[j + 1]` does not. It is only ever evaluated when element j + 1 exists,
//     and sorted plus unique means nums[j] < nums[j + 1] <= INT_MAX, so nums[j] <= INT_MAX - 1.
// The empty array is allowed (0 <= nums.length) and must return an empty list, not {""}.
class Solution {
public:
    vector<string> summaryRanges(vector<int>& nums) {
        vector<string> out;
        int n = nums.size();
        for (int i = 0; i < n;) {
            int j = i;
            while (j + 1 < n && nums[j] + 1 == nums[j + 1]) ++j;   // safe: nums[j] < INT_MAX here
            if (i == j) out.push_back(to_string(nums[i]));
            else        out.push_back(to_string(nums[i]) + "->" + to_string(nums[j]));
            i = j + 1;
        }
        return out;
    }
};

// ===== Approach 2: reconstruct from a set. Time O(n log n), Space O(n). Test oracle only.
// Works from the definition instead of from adjacency: a value starts a range when its predecessor
// is absent, and the range runs while successors keep being present. Slower and pointless for a
// sorted input, but it shares no index arithmetic with approach 1, so it is a real cross-check.
class SolutionBrute {
public:
    vector<string> summaryRanges(vector<int>& nums) {
        set<long long> s(nums.begin(), nums.end());            // long long: probing v + 1 freely
        vector<string> out;
        for (long long v : s) {
            if (s.count(v - 1)) continue;                      // not the start of a range
            long long e = v;
            while (s.count(e + 1)) ++e;
            if (e == v) out.push_back(to_string(v));
            else        out.push_back(to_string(v) + "->" + to_string(e));
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<string> want) {
    vector<int> copy = nums;
    assert(Solution().summaryRanges(nums) == want);
    assert(SolutionBrute().summaryRanges(copy) == want);
}

int main() {
    check({0, 1, 2, 4, 5, 7}, {"0->2", "4->5", "7"});           // sample 1
    check({0, 2, 3, 4, 6, 8, 9}, {"0", "2->4", "6", "8->9"});   // sample 2
    check({}, {});                                              // length 0 is allowed
    check({0}, {"0"});                                          // one element, singleton range
    check({-1}, {"-1"});                                        // negatives print with the sign
    check({-3, -2, -1, 0, 1}, {"-3->1"});                       // a run crossing zero
    check({1, 3, 5, 7}, {"1", "3", "5", "7"});                  // no run longer than one
    check({INT_MIN}, {"-2147483648"});                          // to_string handles INT_MIN
    check({INT_MIN, INT_MAX}, {"-2147483648", "2147483647"});   // the pair that overflows a subtraction
    check({INT_MIN, INT_MIN + 1}, {"-2147483648->-2147483647"});
    check({INT_MAX - 1, INT_MAX}, {"2147483646->2147483647"});
    check({INT_MIN, INT_MIN + 1, 0, INT_MAX - 1, INT_MAX},
          {"-2147483648->-2147483647", "0", "2147483646->2147483647"});
    {   // 20 elements, the stated maximum, all consecutive: one range
        vector<int> a(20);
        for (int i = 0; i < 20; ++i) a[i] = i - 10;
        check(a, {"-10->9"});
    }
    {   // 20 elements, all isolated: 20 singleton ranges
        vector<int> a(20);
        vector<string> want;
        for (int i = 0; i < 20; ++i) { a[i] = i * 2; want.push_back(to_string(i * 2)); }
        check(a, want);
    }
    {   // randomized cross-check on sorted unique inputs over a small range, so runs are common
        mt19937 rng(228);
        for (int trial = 0; trial < 500; ++trial) {
            set<int> s;
            int n = (int)(rng() % 21);                          // includes the empty array
            while ((int)s.size() < n) s.insert((int)(rng() % 30) - 15);
            vector<int> a(s.begin(), s.end()), copy = a;
            assert(Solution().summaryRanges(a) == SolutionBrute().summaryRanges(copy));
        }
    }
    puts("summary-ranges: ok");
}
#endif
