// h-index | LC 274 | Medium | https://leetcode.com/problems/h-index/
// Approaches: 1) counting sort over the capped citation count, O(n) <- primary
//             2) sort descending, walk until citations[i] <= i, O(n log n)
//             3) binary search on the answer h, O(n log n), the "search the answer space" framing
// Definition: h is the largest value such that at least h papers have >= h citations each.
// The key bound: h <= n always, so any citation count above n is indistinguishable from n. That is
// what makes the counting sort work in O(n) with only n+1 buckets, ignoring the 0..1000 value range.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: counting sort with everything above n folded into bucket n. Time O(n), Space O(n). PRIMARY.
// bucket[c] = how many papers have exactly c citations, with c >= n lumped into bucket[n].
// Sweep c from n down to 0 accumulating `atLeast` = papers with >= c citations. The first c where
// atLeast >= c is the answer, and it is the largest such c because we came down from the top.
class Solution {
public:
    int hIndex(vector<int>& citations) {
        int n = citations.size();
        vector<int> bucket(n + 1, 0);
        for (int c : citations) bucket[min(c, n)]++;
        int atLeast = 0;
        for (int c = n; c >= 0; --c) {
            atLeast += bucket[c];
            if (atLeast >= c) return c;
        }
        return 0;                                  // unreachable: c == 0 always satisfies atLeast >= 0
    }
};

// ===== Approach 2: sort descending. Time O(n log n), Space O(1). The derivation everyone writes first.
// After sorting descending, citations[i] is the (i+1)-th largest, so "i+1 papers have >= citations[i]".
// Walk while citations[i] > i; the loop count is the h-index.
class SolutionSort {
public:
    int hIndex(vector<int>& citations) {
        vector<int> a = citations;
        sort(a.begin(), a.end(), greater<int>());
        int h = 0;
        while (h < (int)a.size() && a[h] > h) ++h;
        return h;
    }
};

// ===== Approach 3: binary search the answer. Time O(n log n), Space O(1).
// feasible(h) = "at least h papers have >= h citations" is monotone: if h works, h-1 works too.
// So binary search the largest feasible h in [0, n]. Slower than approach 1 but it is the
// pattern to reach for when the counting trick is not available.
class SolutionBinary {
public:
    int hIndex(vector<int>& citations) {
        int lo = 0, hi = citations.size();
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;      // bias up: we want the largest feasible value
            int cnt = 0;
            for (int c : citations) cnt += (c >= mid);
            if (cnt >= mid) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto check = [](vector<int> a, int want) {
        vector<int> b = a, c = a;
        assert(Solution().hIndex(a) == want);
        assert(SolutionSort().hIndex(b) == want);
        assert(SolutionBinary().hIndex(c) == want);
    };
    check({3, 0, 6, 1, 5}, 3);                     // sample 1
    check({1, 3, 1}, 1);                           // sample 2
    check({0}, 0);                                 // single paper, never cited
    check({100}, 1);                               // single paper, h capped by n, not by the citation count
    check({0, 0, 0, 0}, 0);                        // all zero
    check({4, 4, 4, 4}, 4);                        // every paper clears n: h == n
    check({1000, 1000, 1000}, 3);                  // values far above n, folded into bucket n
    check({1, 1, 1, 1, 1}, 1);                     // all ones
    check({0, 1, 2, 3, 4, 5, 6}, 3);               // sorted ascending input
    check({6, 5, 4, 3, 2, 1, 0}, 3);               // same multiset, sorted descending
    check({2, 2}, 2);
    check({11, 15}, 2);
    {   // brute force cross-check on random small inputs: h = max h with count(c >= h) >= h
        mt19937 rng(274);
        for (int trial = 0; trial < 2000; ++trial) {
            int n = 1 + (int)(rng() % 8);
            vector<int> a(n);
            for (int& x : a) x = rng() % 10;
            int want = 0;
            for (int h = 0; h <= n; ++h) {
                int cnt = 0;
                for (int x : a) cnt += (x >= h);
                if (cnt >= h) want = h;
            }
            vector<int> b = a, c = a;
            assert(Solution().hIndex(a) == want);
            assert(SolutionSort().hIndex(b) == want);
            assert(SolutionBinary().hIndex(c) == want);
        }
    }
    {   // n at the stated limit, citations at the stated limit
        vector<int> a(5000, 1000);
        assert(Solution().hIndex(a) == 1000);      // capped by the citation count here, not by n
        vector<int> b(5000);
        for (int i = 0; i < 5000; ++i) b[i] = i;   // 0..4999 -> h = 2500
        assert(Solution().hIndex(b) == 2500);
    }
    puts("h-index: ok");
}
#endif
