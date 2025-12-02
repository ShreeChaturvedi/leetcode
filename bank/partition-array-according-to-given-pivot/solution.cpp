// partition-array-according-to-given-pivot | LC 2161 | Medium | https://leetcode.com/problems/partition-array-according-to-given-pivot/
// Approaches: 1) two write pointers, one forward one backward, single output pass O(n)  <- primary
//             2) three buckets appended in order O(n), the obvious derivation
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two write cursors into the output. Time O(n), Space O(1) beyond the output. PRIMARY.
// The trap is the word "relative order": this is a STABLE partition, so the in-place Dutch-flag
// three-way swap that everyone reaches for from `sort-colors` is wrong here. It reorders equal
// elements.
//
// Instead build the answer directly. Walk nums left to right and drop every element < pivot at the
// next free slot from the front; that keeps their order by construction. Walk nums RIGHT to LEFT and
// drop every element > pivot at the next free slot from the back. Going backwards on the back half
// is the part to get right: writing back-to-front while reading front-to-back would reverse the
// greater-than block. Whatever is left in the middle is exactly the pivot copies, and they are all
// equal so their "order" is free.
//
// One pass over nums does both directions at once with the mirrored index n-1-i.
class Solution {
public:
    vector<int> pivotArray(vector<int>& nums, int pivot) {
        int n = nums.size();
        vector<int> out(n, pivot);            // middle band pre-filled; only the two ends get written
        int lo = 0, hi = n - 1;
        for (int i = 0; i < n; ++i) {
            if (nums[i] < pivot) out[lo++] = nums[i];
            if (nums[n - 1 - i] > pivot) out[hi--] = nums[n - 1 - i];
        }
        return out;
    }
};

// ===== Approach 2: three buckets. Time O(n), Space O(n). Kept for the derivation.
// Literal reading of the statement: collect less, equal, greater in order, concatenate. Same
// complexity, an extra pass and two extra vectors, but it is the version that makes the stability
// requirement obvious.
class SolutionBuckets {
public:
    vector<int> pivotArray(vector<int>& nums, int pivot) {
        vector<int> lt, eq, gt;
        for (int v : nums) {
            if (v < pivot) lt.push_back(v);
            else if (v == pivot) eq.push_back(v);
            else gt.push_back(v);
        }
        lt.insert(lt.end(), eq.begin(), eq.end());
        lt.insert(lt.end(), gt.begin(), gt.end());
        return lt;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> a{9, 12, 5, 10, 14, 3, 10};
        assert((Solution().pivotArray(a, 10) == vector<int>{9, 5, 3, 10, 10, 12, 14}));
    }
    {   // sample 2: pivot is the only element on its side
        vector<int> a{-3, 4, 3, 2};
        assert((Solution().pivotArray(a, 2) == vector<int>{-3, 2, 4, 3}));
    }
    {   // every element equals the pivot
        vector<int> a{7, 7, 7};
        assert((Solution().pivotArray(a, 7) == vector<int>{7, 7, 7}));
    }
    {   // n == 1, the stated minimum; pivot must be an element of nums
        vector<int> a{5};
        assert((Solution().pivotArray(a, 5) == vector<int>{5}));
    }
    {   // nothing less than the pivot, so the front cursor never moves
        vector<int> a{6, 1, 9, 8};
        assert((Solution().pivotArray(a, 1) == vector<int>{1, 6, 9, 8}));
    }
    {   // extremes of the value range, -1e6 .. 1e6
        vector<int> a{1000000, -1000000, 0, 1000000, -1000000};
        assert((Solution().pivotArray(a, 0) == vector<int>{-1000000, -1000000, 0, 1000000, 1000000}));
    }
    {   // the case a Dutch-flag swap gets wrong: two distinct values on the same side must keep order
        vector<int> a{4, 3, 2};
        assert((Solution().pivotArray(a, 2) == vector<int>{2, 4, 3}));
    }
    {   // randomized cross-check against the bucket version
        mt19937 rng(2161);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 12;
            vector<int> a(n);
            for (int& v : a) v = (int)(rng() % 9) - 4;
            int pivot = a[rng() % n];
            assert(Solution().pivotArray(a, pivot) == SolutionBuckets().pivotArray(a, pivot));
        }
    }
    {   // stress at the stated limit: n = 1e5
        int n = 100000;
        vector<int> a(n);
        mt19937 rng(7);
        for (int& v : a) v = (int)(rng() % 2000001) - 1000000;
        a[n / 2] = 0;
        vector<int> got = Solution().pivotArray(a, 0);
        assert((int)got.size() == n);
        assert(is_partitioned(got.begin(), got.end(), [](int v) { return v < 0; }));
        assert(count(got.begin(), got.end(), 0) == count(a.begin(), a.end(), 0));
    }
    puts("partition-array-according-to-given-pivot: ok");
}
#endif
