// sort-an-array | LC 912 | Medium | https://leetcode.com/problems/sort-an-array/
// Approaches: 1) top-down merge sort  <- primary  2) randomized 3-way quicksort  3) counting sort
// The problem bans the built-in sort, so std::sort appears only in the tests as the oracle.
// C++ only: this is about writing the sort by hand, which is the same exercise in any language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: top-down merge sort. Time O(n log n) always, Space O(n). PRIMARY.
// Chosen because its worst case IS its average case: no pivot to get unlucky with, no input that
// degrades it, and it is stable. The two details that matter:
//   - one scratch buffer allocated once, not a fresh vector per merge (that is what makes the naive
//     version 10x slower than it should be),
//   - the `a[mid-1] <= a[mid]` check, which skips the merge entirely on an already-ordered join and
//     turns sorted input into a linear pass.
class Solution {
public:
    vector<int> sortArray(vector<int>& nums) {
        vector<int> buf(nums.size());
        msort(nums, buf, 0, (int)nums.size());
        return nums;
    }

private:
    static void msort(vector<int>& a, vector<int>& buf, int lo, int hi) {   // [lo, hi)
        if (hi - lo < 2) return;
        int mid = lo + (hi - lo) / 2;
        msort(a, buf, lo, mid);
        msort(a, buf, mid, hi);
        if (a[mid - 1] <= a[mid]) return;              // halves already in order, nothing to merge
        int i = lo, j = mid, k = lo;
        while (i < mid && j < hi) buf[k++] = a[i] <= a[j] ? a[i++] : a[j++];   // <= keeps it stable
        while (i < mid) buf[k++] = a[i++];
        while (j < hi) buf[k++] = a[j++];
        copy(buf.begin() + lo, buf.begin() + hi, a.begin() + lo);
    }
};

// ===== Approach 2: randomized 3-way quicksort (Dutch national flag). Time O(n log n) expected,
// Space O(log n) stack. In-place, which merge sort is not.
// Two separate hazards, two separate fixes, and this problem's test set contains both:
//   - sorted or reverse-sorted input kills a first/last-element pivot -> pick the pivot at random.
//   - an array of all equal values kills a 2-way partition, every element lands on one side and it
//     goes quadratic -> partition into <, ==, > and recurse only on the outer two. With 3-way, the
//     all-equal case finishes in a single linear pass.
// Recursing into the smaller side and looping on the larger caps stack depth at O(log n).
class SolutionQuick {
public:
    vector<int> sortArray(vector<int>& nums) {
        mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
        qs(nums, 0, (int)nums.size() - 1, rng);
        return nums;
    }

private:
    static void qs(vector<int>& a, int lo, int hi, mt19937& rng) {
        while (lo < hi) {
            int pivot = a[lo + (int)(rng() % (unsigned)(hi - lo + 1))];
            int lt = lo, i = lo, gt = hi;              // [lo,lt) < pivot, [lt,i) == pivot, (gt,hi] > pivot
            while (i <= gt) {
                if (a[i] < pivot) swap(a[lt++], a[i++]);
                else if (a[i] > pivot) swap(a[i], a[gt--]);   // do NOT advance i: a[i] is unexamined
                else ++i;
            }
            if (lt - lo < hi - gt) { qs(a, lo, lt - 1, rng); lo = gt + 1; }
            else                   { qs(a, gt + 1, hi, rng); hi = lt - 1; }
        }
    }
};

// ===== Approach 3: counting sort. Time O(n + range), Space O(range).
// The constraint -5e4 <= nums[i] <= 5e4 makes the value range 100001, comparable to n itself, so
// this beats both comparison sorts here. It is also the answer to "can you do better than
// n log n", which you can only because the values are bounded. Offset by 50000 to index negatives.
class SolutionCounting {
public:
    vector<int> sortArray(vector<int>& nums) {
        const int OFF = 50000, RANGE = 100001;
        vector<int> cnt(RANGE, 0);
        for (int x : nums) ++cnt[x + OFF];
        int k = 0;
        for (int v = 0; v < RANGE; ++v)
            for (int c = cnt[v]; c > 0; --c) nums[k++] = v - OFF;
        return nums;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums) {
    vector<int> want = nums;
    sort(want.begin(), want.end());                    // oracle: allowed in the test, not the answer
    vector<int> a = nums, b = nums, c = nums;
    assert(Solution().sortArray(a) == want);
    assert(SolutionQuick().sortArray(b) == want);
    assert(SolutionCounting().sortArray(c) == want);
}
int main() {
    check({5, 2, 3, 1});                               // sample 1
    check({5, 1, 1, 2, 0, 0});                         // sample 2
    check({1});                                        // n at the lower bound of 1
    check({2, 1});                                     // two elements, swapped
    check({-50000, 50000, 0, -1, 1});                  // the stated value bounds
    check(vector<int>(1000, 7));                       // ALL EQUAL: quadratic for a 2-way partition
    {                                                  // already sorted: quadratic for a fixed pivot
        vector<int> v(20000);
        iota(v.begin(), v.end(), -10000);
        check(v);
    }
    {                                                  // reverse sorted, the other fixed-pivot killer
        vector<int> v(20000);
        iota(v.rbegin(), v.rend(), -10000);
        check(v);
    }
    {                                                  // organ pipe: up then down, kills median-of-3
        vector<int> v;
        for (int i = 0; i < 10000; ++i) v.push_back(i);
        for (int i = 10000; i >= 0; --i) v.push_back(i);
        check(v);
    }
    {                                                  // n at the stated limit of 5e4, random values
        mt19937 rng(12345);
        vector<int> v(50000);
        for (int& x : v) x = (int)(rng() % 100001) - 50000;
        check(v);
    }
    {                                                  // 5e4 elements drawn from only 3 values
        mt19937 rng(999);
        vector<int> v(50000);
        for (int& x : v) x = (int)(rng() % 3) - 1;
        check(v);
    }
    puts("sort-an-array: ok");
}
#endif
