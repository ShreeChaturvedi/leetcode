// find-median-from-data-stream | LC 295 | Hard | https://leetcode.com/problems/find-median-from-data-stream/
// Approaches: 1) two heaps, max-heap low half + min-heap high half. add O(log n), median O(1)  <- primary
// 2) sorted vector with binary-search insert. add O(n) memmove, median O(1).
// The invariant is the whole solution: every element of `lo` <= every element of `hi`, and
// lo.size() is either hi.size() or hi.size() + 1. The medians are then the two heap tops.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two heaps. PRIMARY.
// Always push into lo first, then hand lo's max to hi (this is what enforces the ordering; pushing
// straight into hi when num > hi.top() is a common variant that needs an extra empty-heap case).
// Then rebalance if hi outgrew lo.
class MedianFinder {
    priority_queue<int> lo;                                          // max-heap, lower half
    priority_queue<int, vector<int>, greater<int>> hi;               // min-heap, upper half
public:
    MedianFinder() {}

    void addNum(int num) {
        lo.push(num);
        hi.push(lo.top()); lo.pop();                                 // largest of lo moves up
        if (hi.size() > lo.size()) { lo.push(hi.top()); hi.pop(); }  // lo keeps the extra element
    }

    double findMedian() {
        if (lo.size() > hi.size()) return lo.top();                  // odd count
        return (lo.top() + (double)hi.top()) / 2.0;                  // even: average the two tops.
    }                                                                // cast first: two INT_MAXes
};                                                                   // overflow an int sum

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */

// ===== Approach 2: keep the stream sorted. addNum O(n), findMedian O(1).
// lower_bound finds the slot in O(log n) but the insert still shifts the tail, so this is O(n) per
// add and 5e4 adds make it ~1e9 element moves. Fine as a reference, and it is what you would
// actually write if the follow-up bounded values to 0..100 (then it becomes a counting array).
class MedianFinderSorted {
    vector<int> a;
public:
    MedianFinderSorted() {}
    void addNum(int num) { a.insert(lower_bound(a.begin(), a.end(), num), num); }
    double findMedian() {
        size_t n = a.size();
        if (n & 1) return a[n / 2];
        return (a[n / 2 - 1] + (double)a[n / 2]) / 2.0;
    }
};

#ifndef LEETCODE_SUBMIT
static bool eq(double x, double y) { return fabs(x - y) < 1e-9; }    // never compare doubles with ==

int main() {
    {                                                                // sample: the exact call sequence
        MedianFinder mf;
        mf.addNum(1);
        mf.addNum(2);
        assert(eq(mf.findMedian(), 1.5));
        mf.addNum(3);
        assert(eq(mf.findMedian(), 2.0));
    }
    {                                                                // single element
        MedianFinder mf;
        mf.addNum(7);
        assert(eq(mf.findMedian(), 7.0));
    }
    {                                                                // all equal
        MedianFinder mf;
        for (int i = 0; i < 5; ++i) mf.addNum(4);
        assert(eq(mf.findMedian(), 4.0));
    }
    {                                                                // descending input: the order
        MedianFinder mf;                                             // that breaks a naive
        for (int x : {5, 4, 3, 2, 1}) mf.addNum(x);                  // "push to hi if bigger" split
        assert(eq(mf.findMedian(), 3.0));
    }
    {                                                                // negatives, and an even count
        MedianFinder mf;
        for (int x : {-5, -1, -3, -2}) mf.addNum(x);
        assert(eq(mf.findMedian(), -2.5));                           // sorted: -5 -3 -2 -1
    }
    {                                                                // both INT_MAXes: the average
        MedianFinder mf;                                             // overflows if you add as int.
                                                                     // Past the judge's |num| <= 1e5,
                                                                     // but it is what the cast guards.
        mf.addNum(INT_MAX);
        mf.addNum(INT_MAX);
        assert(eq(mf.findMedian(), (double)INT_MAX));
        MedianFinder mn;
        mn.addNum(INT_MIN);
        mn.addNum(INT_MAX);
        assert(eq(mn.findMedian(), -0.5));
    }
    {                                                                // cross-check both against a
        mt19937 rng(3);                                              // sorted reference, 2000 adds,
        MedianFinder heaps;                                          // median checked after each one
        MedianFinderSorted sorted;
        vector<int> ref;
        for (int i = 0; i < 2000; ++i) {
            int x = (int)(rng() % 4001) - 2000;
            heaps.addNum(x);
            sorted.addNum(x);
            ref.insert(lower_bound(ref.begin(), ref.end(), x), x);
            size_t n = ref.size();
            double want = (n & 1) ? ref[n / 2] : (ref[n / 2 - 1] + (double)ref[n / 2]) / 2.0;
            assert(eq(heaps.findMedian(), want));
            assert(eq(sorted.findMedian(), want));
        }
    }
    {                                                                // stress: 5e4 adds, the stated
        MedianFinder mf;                                             // call limit. Heaps only.
        for (int i = 1; i <= 50000; ++i) mf.addNum(i);               // 1..50000 -> median 25000.5
        assert(eq(mf.findMedian(), 25000.5));
    }
    puts("find-median-from-data-stream: ok");
}
#endif
