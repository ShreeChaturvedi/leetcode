// kth-largest-element-in-an-array | LC 215 | Medium | https://leetcode.com/problems/kth-largest-element-in-an-array/
// Approaches: 1) quickselect, expected O(n)  <- primary  2) min-heap of size k, O(n log k)
//             3) counting sort over the +-10^4 value range, O(n + range)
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

// ===== Approach 2: min-heap holding the k largest so far. Time O(n log k), Space O(k).
// The heap's top is the smallest of the k best, which is the kth largest once every element has been
// offered. This is the version to write when the input is a stream, or when k is tiny next to n, and
// unlike quickselect it does not touch the input.
class SolutionHeap {
public:
    int findKthLargest(vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> pq;
        for (int x : nums) {
            pq.push(x);
            if ((int)pq.size() > k) pq.pop();          // evict the smallest, keep the top k
        }
        return pq.top();
    }
};

// ===== Approach 3: counting sort. Time O(n + range), Space O(range).
// nums[i] is bounded by +-10^4, so 20001 buckets cover every possible value. Walking the buckets from
// the top and subtracting counts finds the kth largest in worst-case linear time, no randomness
// needed. Only works because the value range is small and stated; it is not a general answer.
class SolutionCount {
public:
    int findKthLargest(vector<int>& nums, int k) {
        const int OFF = 10000;
        vector<int> cnt(2 * OFF + 1, 0);
        for (int x : nums) ++cnt[x + OFF];
        for (int v = 2 * OFF; v >= 0; --v) {
            k -= cnt[v];
            if (k <= 0) return v - OFF;
        }
        return 0;                                      // unreachable for 1 <= k <= n
    }
};

#ifndef LEETCODE_SUBMIT
static int kth(vector<int> a, int k) {
    vector<int> b = a, c = a;
    int r = Solution().findKthLargest(a, k);
    assert(SolutionHeap().findKthLargest(b, k) == r);
    assert(SolutionCount().findKthLargest(c, k) == r);
    return r;
}

int main() {
    assert(kth({3,2,1,5,6,4}, 2) == 5);                   // sample
    assert(kth({3,2,3,1,2,4,5,5,6}, 4) == 4);             // sample, duplicates
    assert(kth({1}, 1) == 1);                             // single element
    assert(kth({2,1}, 2) == 1);                           // k == n, the minimum
    assert(kth({7,7,7,7}, 3) == 7);                       // all equal
    assert(kth({-10000,0,10000}, 1) == 10000);            // value bounds
    assert(kth({-10000,0,10000}, 3) == -10000);
    {   // every k against a sorted reference
        vector<int> base{5,-1,3,3,9,0,-7,12,3,8};
        vector<int> sorted = base;
        sort(sorted.rbegin(), sorted.rend());
        for (int k = 1; k <= (int)base.size(); ++k) assert(kth(base, k) == sorted[k - 1]);
    }
    {   // n at the stated limit, already sorted: the input that makes a fixed pivot O(n^2)
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = i / 5 - 10000;  // sorted, and inside the +-10^4 value range
        assert(kth(a, 1) == 9999);
        assert(kth(a, n) == -10000);
        assert(kth(a, 3) == 9999);                        // ties across the top
        assert(kth(a, 6) == 9998);
        assert(kth(vector<int>(n, 4), 50000) == 4);       // all equal, n = 1e5
    }
    puts("kth-largest-element-in-an-array: ok");
}
#endif
