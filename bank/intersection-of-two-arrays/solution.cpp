// intersection-of-two-arrays | LC 349 | Easy | https://leetcode.com/problems/intersection-of-two-arrays/
// Approaches: 1) hash set membership  <- primary  2) sort both, two pointers
// Constraints: 1 <= n <= 1000, 0 <= nums[i] <= 1000. Result elements are UNIQUE, order does not matter.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: hash set. Time O(n + m), Space O(n). PRIMARY.
// Erase on hit so a value repeated in nums2 is emitted once; that is cheaper than
// building a second "already output" set.
class Solution {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> pool(nums1.begin(), nums1.end());
        vector<int> res;
        for (int v : nums2)
            if (pool.erase(v)) res.push_back(v);     // erase returns 1 the first time only
        return res;
    }
};

// ===== Approach 2: sort + two pointers. Time O(n log n + m log m), Space O(1) beyond the sort.
// Worth knowing because it needs no hashing and it is the shape that generalizes to
// intersecting k sorted streams that do not fit in memory.
class SolutionTwoPtr {
public:
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        vector<int> a = nums1, b = nums2, res;
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        size_t i = 0, j = 0;
        while (i < a.size() && j < b.size()) {
            if (a[i] < b[j]) ++i;
            else if (a[i] > b[j]) ++j;
            else {
                if (res.empty() || res.back() != a[i]) res.push_back(a[i]);   // dedupe
                ++i; ++j;
            }
        }
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> a, vector<int> b, vector<int> want) {           // want sorted
    for (int which = 0; which < 2; ++which) {
        vector<int> x = a, y = b;
        auto got = which ? SolutionTwoPtr().intersection(x, y) : Solution().intersection(x, y);
        sort(got.begin(), got.end());                                         // order is unspecified
        assert(got == want);
    }
}
int main() {
    check({1, 2, 2, 1}, {2, 2}, {2});                    // sample 1: duplicates on both sides, one output
    check({4, 9, 5}, {9, 4, 9, 8, 4}, {4, 9});           // sample 2
    check({1, 2, 3}, {4, 5, 6}, {});                     // disjoint
    check({1}, {1}, {1});                                // single element each
    check({0, 0, 0}, {0}, {0});                          // all same, value 0 at the low bound
    check({1000, 1000}, {1000}, {1000});                 // value at the high bound
    {                                       // n at the limit: 1000 each, values within 0..1000, half overlap
        vector<int> a(1000), b(1000), want;
        for (int i = 0; i < 1000; ++i) { a[i] = i; b[i] = 500 + i / 2; }   // b repeats each of 500..999
        for (int i = 500; i < 1000; ++i) want.push_back(i);
        check(a, b, want);
    }
    puts("intersection-of-two-arrays: ok");
}
#endif
