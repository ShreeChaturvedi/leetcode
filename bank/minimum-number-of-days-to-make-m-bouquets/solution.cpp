// minimum-number-of-days-to-make-m-bouquets | LC 1482 | Medium | https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/
// Approaches: 1) binary search on the answer day + greedy feasibility O(n log C)  <- primary
//             2) scan every distinct bloom day in order O(n^2)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search the day, greedy check. Time O(n log C), Space O(1). PRIMARY.
// Feasibility is monotone: a garden that yields m bouquets on day d still yields them on day d+1,
// because flowers never un-bloom. That makes "smallest feasible day" a binary search over the day
// value, not over an index. The check is a single sweep counting runs of adjacent bloomed flowers;
// a run of length L gives L/k bouquets and any flower not yet bloomed cuts the run.
// Overflow: m <= 10^6 and k <= n <= 10^5, so m*k reaches 10^11. Compare it as long long or the
// impossible case wraps and the search runs on garbage. Days are up to 10^9, so log C is ~30.
class Solution {
public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();
        if ((long long)m * k > n) return -1;                 // not enough flowers, ever
        int lo = *min_element(bloomDay.begin(), bloomDay.end());
        int hi = *max_element(bloomDay.begin(), bloomDay.end());
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;                    // no lo+hi, both reach 10^9
            if (feasible(bloomDay, mid, m, k)) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }

private:
    // Can we cut m bouquets of k adjacent flowers using only flowers bloomed by `day`?
    bool feasible(const vector<int>& bloomDay, int day, int m, int k) {
        int run = 0, made = 0;
        for (int b : bloomDay) {
            if (b > day) { run = 0; continue; }              // gap: the run restarts
            if (++run == k) { ++made; run = 0; }             // consume these k, start a new group
            if (made >= m) return true;                      // early out keeps the check cheap
        }
        return made >= m;
    }
};

// ===== Approach 2: try each distinct bloom day in increasing order. Time O(n^2), Space O(n).
// The answer is always some bloomDay[i] (the day the last needed flower opens), so the candidate
// set is the n distinct values, and the first feasible one wins. This is the honest baseline;
// binary search replaces the linear scan over candidates. n <= 10^5 makes it 10^10 and it TLEs.
class SolutionScan {
public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();
        if ((long long)m * k > n) return -1;
        vector<int> days = bloomDay;
        sort(days.begin(), days.end());
        days.erase(unique(days.begin(), days.end()), days.end());
        for (int d : days) {
            int run = 0, made = 0;
            for (int b : bloomDay) {
                if (b > d) { run = 0; continue; }
                if (++run == k) { ++made; run = 0; }
            }
            if (made >= m) return d;
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{1,10,3,10,2};   assert(Solution().minDays(a, 3, 1) == 3);  }  // sample 1
    { vector<int> a{1,10,3,10,2};   assert(Solution().minDays(a, 3, 2) == -1); }  // sample 2, too few flowers
    { vector<int> a{7,7,7,7,12,7,7};assert(Solution().minDays(a, 2, 3) == 12); }  // sample 3, adjacency matters
    { vector<int> a{1,10,2,9,3,8,4,7,5,6}; assert(Solution().minDays(a, 4, 2) == 9); }  // interleaved
    { vector<int> a{5};             assert(Solution().minDays(a, 1, 1) == 5);  }  // n = 1
    { vector<int> a{1000000000};    assert(Solution().minDays(a, 1, 1) == 1000000000); }  // day at the limit
    { vector<int> a{1,1,1,1,1};     assert(Solution().minDays(a, 5, 1) == 1);  }  // all same day
    { vector<int> a(100000, 1);     assert(Solution().minDays(a, 1000000, 1) == -1); }  // m*k = 10^11 > n, must not wrap
    {   // greedy must not reuse flowers across bouquets: 6 adjacent, k = 3, gives exactly 2
        vector<int> a{1,1,1,1,1,1};
        assert(Solution().minDays(a, 2, 3) == 1);
        assert(Solution().minDays(a, 3, 3) == -1);           // m*k = 9 > 6
        vector<int> b{1,1,1,1,1};
        assert(Solution().minDays(b, 2, 3) == -1);           // 5 flowers, 2 bouquets of 3 impossible
    }
    {   // cross-check binary search against the candidate scan on random gardens
        mt19937 rng(1482);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 12;
            vector<int> a(n);
            for (int& x : a) x = 1 + rng() % 8;
            int k = 1 + rng() % n, m = 1 + rng() % 5;
            vector<int> b = a;
            assert(Solution().minDays(a, m, k) == SolutionScan().minDays(b, m, k));
        }
    }
    {   // n at the stated limit with distinct days: the O(n^2) scan would time out here
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = n - i;            // strictly decreasing, days 10^5..1
        // by day d the bloomed flowers are the suffix of length d, one run, so d/k bouquets
        assert(Solution().minDays(a, 1000, 100) == 100000);
        assert(Solution().minDays(a, 1, 1) == 1);
        assert(Solution().minDays(a, 500, 100) == 50000);
    }
    puts("minimum-number-of-days-to-make-m-bouquets: ok");
}
#endif
