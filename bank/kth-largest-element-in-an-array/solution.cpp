// kth-largest-element-in-an-array | LC 215 | Medium | https://leetcode.com/problems/kth-largest-element-in-an-array/
// Approaches: 1) quickselect, expected O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: quickselect (Hoare partition, random pivot). Time O(n) expected, Space O(1). PRIMARY.
// The kth largest sits at index n-k of the sorted array, so partition around a pivot and recurse into
// the side holding that index. Only one side is ever visited: n + n/2 + n/4 + ... = O(n).
// The pivot MUST be randomized. A fixed pivot is O(n^2) on the sorted and all-equal inputs LeetCode
// deliberately includes. Hoare's partition also splits an all-equal array near the middle, where
// Lomuto's degrades to O(n^2) on it.
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int lo = 0, hi = nums.size() - 1, want = nums.size() - k;
        mt19937 rng(random_device{}());
        while (lo < hi) {
            int pivot = nums[lo + rng() % (hi - lo + 1)];
            int i = lo - 1, j = hi + 1;
            while (true) {                                 // Hoare: stop on elements on the wrong side
                do { ++i; } while (nums[i] < pivot);
                do { --j; } while (nums[j] > pivot);
                if (i >= j) break;
                swap(nums[i], nums[j]);
            }
            if (want <= j) hi = j;                         // [lo..j] and [j+1..hi] are both non-empty
            else lo = j + 1;
        }
        return nums[lo];
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{3,2,1,5,6,4};       assert(Solution().findKthLargest(a, 2) == 5); }   // sample
    { vector<int> a{3,2,3,1,2,4,5,5,6}; assert(Solution().findKthLargest(a, 4) == 4); }   // sample, duplicates
    { vector<int> a{1};                 assert(Solution().findKthLargest(a, 1) == 1); }   // single element
    { vector<int> a{2,1};               assert(Solution().findKthLargest(a, 2) == 1); }   // k == n, the minimum
    { vector<int> a{7,7,7,7};           assert(Solution().findKthLargest(a, 3) == 7); }   // all equal
    { vector<int> a{-10000,0,10000};    assert(Solution().findKthLargest(a, 1) == 10000); }  // value bounds
    {   // every k against a sorted reference
        vector<int> base{5,-1,3,3,9,0,-7,12,3,8};
        vector<int> sorted = base;
        sort(sorted.rbegin(), sorted.rend());
        for (int k = 1; k <= (int)base.size(); ++k) {
            vector<int> a = base;
            assert(Solution().findKthLargest(a, k) == sorted[k - 1]);
        }
    }
    {   // n at the stated limit, already sorted: the input that makes a fixed pivot O(n^2)
        int n = 100000;
        vector<int> a(n);
        iota(a.begin(), a.end(), -50000);
        assert(Solution().findKthLargest(a, 1) == 49999);
        vector<int> b(n, 4);
        assert(Solution().findKthLargest(b, 50000) == 4);   // all equal, n = 1e5
    }
    puts("kth-largest-element-in-an-array: ok");
}
#endif
