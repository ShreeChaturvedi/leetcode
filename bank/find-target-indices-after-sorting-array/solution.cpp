// find-target-indices-after-sorting-array | LC 2089 | Easy | https://leetcode.com/problems/find-target-indices-after-sorting-array/
// Approaches: 1) count elements below target and equal to target, O(n) no sort  <- primary
//             2) sort, then collect the positions, O(n log n)
//             3) the positions in the ORIGINAL array, the wrong reading
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two counters, no sort. Time O(n), Space O(1) beyond the output. PRIMARY.
// After sorting, every element smaller than target sits before every copy of target, so the copies
// occupy exactly the block [less, less + equal). Sorting is only a way to compute that block, and
// two counters compute it directly. If target is absent, equal is 0 and the block is empty, which
// is the required "return an empty list" with no special case.
class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        int less = 0, equal = 0;
        for (int v : nums) {
            if (v < target) ++less;
            else if (v == target) ++equal;
        }
        vector<int> res;
        for (int i = 0; i < equal; ++i) res.push_back(less + i);
        return res;
    }
};

// ===== Approach 2: sort and read off the positions. Time O(n log n), Space O(1) beyond the output.
// The literal statement. Kept because it is the derivation the counting version compresses.
class SolutionSort {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        vector<int> a = nums;
        sort(a.begin(), a.end());
        vector<int> res;
        for (int i = 0; i < (int)a.size(); ++i)
            if (a[i] == target) res.push_back(i);
        return res;
    }
};

// ===== WRONG: the indices where target sits in the unsorted array.
// The misreading of "target index". The samples kill it on their own: [1,2,5,2,3] with target 2
// has its 2s at original indices 1 and 3, but the answer is 1 and 2. Kept as the assertion that
// the two really do differ, since on a sorted input they coincide.
class SolutionWrong {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        vector<int> res;
        for (int i = 0; i < (int)nums.size(); ++i)
            if (nums[i] == target) res.push_back(i);
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{1,2,5,2,3};
      assert((Solution().targetIndices(a, 2) == vector<int>{1,2}));
      assert((SolutionSort().targetIndices(a, 2) == vector<int>{1,2})); }
    { vector<int> a{1,2,5,2,3};
      assert((Solution().targetIndices(a, 3) == vector<int>{3}));
      assert((SolutionSort().targetIndices(a, 3) == vector<int>{3})); }
    { vector<int> a{1,2,5,2,3};
      assert((Solution().targetIndices(a, 5) == vector<int>{4}));
      assert((SolutionSort().targetIndices(a, 5) == vector<int>{4})); }

    // target absent: empty list, not a crash and not a [-1]
    { vector<int> a{1,2,5,2,3};
      assert(Solution().targetIndices(a, 4).empty());
      assert(SolutionSort().targetIndices(a, 4).empty()); }
    // target below and above everything present
    { vector<int> a{5,7,6}; assert(Solution().targetIndices(a, 1).empty());
                            assert(Solution().targetIndices(a, 100).empty()); }
    // n = 1, both ways
    { vector<int> a{50}; assert((Solution().targetIndices(a, 50) == vector<int>{0}));
                         assert(Solution().targetIndices(a, 49).empty()); }
    // every element is the target: the whole index range
    { vector<int> a(6, 9); vector<int> want{0,1,2,3,4,5};
      assert(Solution().targetIndices(a, 9) == want);
      assert(SolutionSort().targetIndices(a, 9) == want); }
    // target is the minimum, so the block starts at 0
    { vector<int> a{3,1,4,1,5}; assert((Solution().targetIndices(a, 1) == vector<int>{0,1})); }
    // target is the maximum, so the block ends at n-1
    { vector<int> a{3,1,4,1,5,5}; assert((Solution().targetIndices(a, 5) == vector<int>{4,5})); }
    // value bounds 1 and 100
    { vector<int> a{100,1,100,1}; assert((Solution().targetIndices(a, 1) == vector<int>{0,1}));
                                  assert((Solution().targetIndices(a, 100) == vector<int>{2,3})); }
    // already sorted input, where the wrong reading happens to be right
    { vector<int> a{1,2,2,3,5}; assert((Solution().targetIndices(a, 2) == vector<int>{1,2}));
                                assert((SolutionWrong().targetIndices(a, 2) == vector<int>{1,2})); }

    // SolutionWrong on the statement's own sample: the samples already separate it, no
    // constructed input needed. Original positions 1 and 3 versus sorted positions 1 and 2.
    { vector<int> a{1,2,5,2,3}; assert((SolutionWrong().targetIndices(a, 2) == vector<int>{1,3})); }

    // n at the stated limit, half of it the target
    { vector<int> a(100); for (int i = 0; i < 100; ++i) a[i] = (i % 2) ? 7 : 3;
      vector<int> got = Solution().targetIndices(a, 7);
      assert(got.size() == 50);
      for (int i = 0; i < 50; ++i) assert(got[i] == 50 + i);
      assert(got == SolutionSort().targetIndices(a, 7)); }

    // the two correct approaches agree on random inputs over the full value range
    { mt19937 rng(2089);
      for (int t = 0; t < 400; ++t) {
          int n = 1 + rng() % 100;
          vector<int> a(n); for (int &v : a) v = 1 + rng() % 8;
          int target = 1 + rng() % 10;
          assert(Solution().targetIndices(a, target) == SolutionSort().targetIndices(a, target));
      } }

    puts("find-target-indices-after-sorting-array: ok");
}
#endif
