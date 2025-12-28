// limit-occurrences-in-sorted-array | LC 3940 | Easy | https://leetcode.com/problems/limit-occurrences-in-sorted-array/
// Approaches: 1) explicit run counter  2) compare against the k-th slot already written  <- primary
//
// Sorted is the entire point: equal values form one contiguous run, so "at most k copies of each
// distinct value" is decided locally. The generalisation of remove-duplicates-from-sorted-array-ii.
//
// Primary trick: with w slots already written, the value being written would land at index w, and
// its k-th predecessor is out[w-k]. If out[w-k] != nums[i] then fewer than k copies of nums[i] are
// present, so keep it. That needs no counter and no lookback past one index. It is only valid
// because the input is sorted; on unsorted input it silently keeps too many.
//
// The follow-up asks for O(1) extra space, which this is: the write pointer never passes the read
// pointer, so it works in place on nums itself and the result is just nums resized to w.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: k-back comparison, in place. Time O(n), Space O(1) beyond the output. PRIMARY.
class Solution {
public:
    vector<int> limitOccurrences(vector<int>& nums, int k) {
        int w = 0;                                      // number of values kept so far
        for (int x : nums)
            if (w < k || nums[w - k] != x) nums[w++] = x;
        nums.resize(w);
        return nums;
    }
};

// ===== Approach 1: count the current run explicitly. Time O(n), Space O(1) extra.
// Kept because it is the reading everyone writes first, and it makes the "at most k" rule literal.
class SolutionRunCount {
public:
    vector<int> limitOccurrences(vector<int>& nums, int k) {
        vector<int> out;
        int run = 0;
        for (size_t i = 0; i < nums.size(); ++i) {
            run = (i && nums[i] == nums[i - 1]) ? run + 1 : 1;
            if (run <= k) out.push_back(nums[i]);
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> both(vector<int> nums, int k) {
    vector<int> a = nums, b = nums;
    vector<int> ra = Solution().limitOccurrences(a, k);
    vector<int> rb = SolutionRunCount().limitOccurrences(b, k);
    assert(ra == rb);
    return ra;
}

int main() {
    assert((both({1,1,1,2,2,3}, 2) == vector<int>{1,1,2,2,3}));       // sample 1
    assert((both({1,2,3}, 1) == vector<int>{1,2,3}));                 // sample 2, nothing to drop
    assert((both({5}, 1) == vector<int>{5}));                         // single element
    assert((both({7,7,7,7}, 1) == vector<int>{7}));                   // one distinct value, k = 1
    assert((both({7,7,7,7}, 4) == vector<int>{7,7,7,7}));             // k equals the run length
    assert((both({1,1,2,2,3,3}, 3) == vector<int>{1,1,2,2,3,3}));     // k above every run length

    // A value repeated on both sides of another one cannot happen in sorted input, but a long run
    // followed by a short one can, and the run counter must reset rather than carry over.
    assert((both({1,1,1,1,1,2}, 2) == vector<int>{1,1,2}));
    assert((both({1,2,2,2,2,2}, 2) == vector<int>{1,2,2}));

    // Non-decreasing means runs of every shape at once.
    assert((both({1,1,2,3,3,3,4,4,4,4}, 2) == vector<int>{1,1,2,3,3,4,4}));

    // Boundary values from the constraints: nums[i] in [1,100], length 100.
    assert((both(vector<int>(100, 100), 1) == vector<int>{100}));
    assert(both(vector<int>(100, 1), 100).size() == 100);             // k == nums.length, keep all

    // Random cross-check against a reference that counts with a map, i.e. one that does not rely
    // on the array being sorted, so it also confirms the sorted-only shortcut is really equivalent.
    {
        mt19937 rng(20260727);
        for (int trial = 0; trial < 500; ++trial) {
            int n = 1 + (int)(rng() % 100);
            vector<int> nums(n);
            for (int& x : nums) x = 1 + (int)(rng() % 6);
            sort(nums.begin(), nums.end());
            int k = 1 + (int)(rng() % n);
            map<int,int> seen;
            vector<int> ref;
            for (int x : nums) if (++seen[x] <= k) ref.push_back(x);
            assert(both(nums, k) == ref);
        }
    }
    // The in-place version must not corrupt the tail it has not read yet.
    {
        vector<int> a{1,1,1,1,2,2,2,3};
        vector<int> r = Solution().limitOccurrences(a, 2);
        assert((r == vector<int>{1,1,2,2,3}));
        assert(a.size() == r.size());                    // resized in place, aliasing the result
    }
    puts("limit-occurrences-in-sorted-array: ok");
}
#endif
