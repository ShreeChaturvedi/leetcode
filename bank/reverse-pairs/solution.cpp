// reverse-pairs | LC 493 | Hard | https://leetcode.com/problems/reverse-pairs/
// Approaches: 1) brute force over all pairs O(n^2)  2) merge sort, count across the split O(n log n)  <- primary
//             3) BIT over coordinate-compressed values, count "seen and > 2x" as you sweep O(n log n)
// C++ only: nothing here needs another language, and Python's unbounded ints would hide the
// 2 * nums[j] overflow that is half the lesson.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: merge sort. Time O(n log n), Space O(n). PRIMARY.
// Every pair (i, j) with i < j is split by exactly one recursion level, so counting only the pairs
// that straddle the midpoint at each level counts each pair once. Both halves are sorted at that
// point, so the count is a two-pointer sweep: as i walks the left half rightward the qualifying
// prefix of the right half only grows, giving O(n) per level instead of O(n^2).
// Count BEFORE merging: the sweep needs the two halves separately sorted, not interleaved.
// 2 * nums[j] overflows int for large positive values, so the comparison is in long long.
class Solution {
public:
    int reversePairs(vector<int>& nums) {
        vector<int> buf(nums.size());
        return (int)sortCount(nums, buf, 0, nums.size());
    }
private:
    long long sortCount(vector<int>& a, vector<int>& buf, int lo, int hi) {   // [lo, hi)
        if (hi - lo < 2) return 0;
        int mid = lo + (hi - lo) / 2;
        long long count = sortCount(a, buf, lo, mid) + sortCount(a, buf, mid, hi);

        for (int i = lo, j = mid; i < mid; ++i) {          // j never rewinds: O(n) for the level
            while (j < hi && (long long)a[i] > 2LL * a[j]) ++j;
            count += j - mid;
        }
        merge(a.begin() + lo, a.begin() + mid, a.begin() + mid, a.begin() + hi, buf.begin() + lo);
        copy(buf.begin() + lo, buf.begin() + hi, a.begin() + lo);
        return count;
    }
};

// ===== Approach 3: BIT over compressed values. Time O(n log n), Space O(n).
// Sweep j left to right asking "how many already-seen values exceed 2 * nums[j]". A Fenwick tree
// answers that in O(log n) once values are compressed to ranks. The thresholds live in long long
// (2 * INT_MIN through 2 * INT_MAX), so upper_bound runs over a long long copy of the sorted values.
class SolutionBIT {
public:
    int reversePairs(vector<int>& nums) {
        int n = nums.size();
        vector<long long> sorted(nums.begin(), nums.end());
        sort(sorted.begin(), sorted.end());
        sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
        int m = sorted.size();
        vector<int> bit(m + 1, 0);
        auto add = [&](int i) { for (++i; i <= m; i += i & -i) ++bit[i]; };
        auto sum = [&](int k) {                              // count of ranks in [0, k)
            int s = 0;
            for (; k > 0; k -= k & -k) s += bit[k];
            return s;
        };
        long long count = 0;
        for (int j = 0; j < n; ++j) {
            long long thr = 2LL * nums[j];
            int cut = upper_bound(sorted.begin(), sorted.end(), thr) - sorted.begin();
            count += j - sum(cut);                           // seen so far, minus those <= 2*nums[j]
            add(lower_bound(sorted.begin(), sorted.end(), (long long)nums[j]) - sorted.begin());
        }
        return (int)count;
    }
};

// ===== Approach 1: brute force. Time O(n^2), Space O(1). Dies at n = 5*10^4, kept as the reference
// the two fast versions are checked against.
class SolutionBrute {
public:
    int reversePairs(vector<int>& nums) {
        long long count = 0;
        for (int i = 0; i < (int)nums.size(); ++i)
            for (int j = i + 1; j < (int)nums.size(); ++j)
                if ((long long)nums[i] > 2LL * nums[j]) ++count;
        return (int)count;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    vector<int> a = nums, b = nums, c = nums;                // approach 2 sorts its input
    assert(Solution().reversePairs(a) == want);
    assert(SolutionBIT().reversePairs(b) == want);
    assert(SolutionBrute().reversePairs(c) == want);
}
int main() {
    check({1, 3, 2, 3, 1}, 2);                               // sample 1
    check({2, 4, 3, 5, 1}, 3);                               // sample 2
    check({1}, 0);                                           // single element
    check({5, 4, 3, 2, 1}, 4);                               // strictly descending
    check({1, 2, 3, 4, 5}, 0);                               // sorted: no reverse pair
    check({0, 0, 0, 0}, 0);                                  // zeros: 0 > 0 is false
    check({-1, -1, -1}, 3);                                  // negatives: -1 > -2 IS true, all 3 pairs
    check({-5, -3}, 1);
    check({INT_MAX, INT_MIN}, 1);                            // 2 * INT_MIN overflows int, must be 2LL
    check({INT_MIN, INT_MAX}, 0);
    check({INT_MAX, INT_MAX}, 0);                            // 2 * INT_MAX overflows the other way
    check({INT_MIN, INT_MIN}, 1);                            // INT_MIN > 2 * INT_MIN: a pair of equal
                                                             // negatives DOES count
    {                                                        // random cross-check against the brute
        mt19937 rng(7);
        uniform_int_distribution<int> small(-30, 30);
        for (int t = 0; t < 60; ++t) {
            vector<int> v(1 + t);
            for (int& x : v) x = small(rng);
            check(v, SolutionBrute().reversePairs(v));
        }
        uniform_int_distribution<int> wide(INT_MIN, INT_MAX);  // full range, overflow everywhere
        for (int t = 0; t < 20; ++t) {
            vector<int> v(120);
            for (int& x : v) x = wide(rng);
            check(v, SolutionBrute().reversePairs(v));
        }
    }
    {                                                        // stress at n = 5*10^4, brute would not finish
        int n = 50000;                                       // descending 49999..0 gives 25000^2 pairs
        vector<int> v(n);
        for (int i = 0; i < n; ++i) v[i] = n - 1 - i;
        vector<int> a = v, b = v;
        assert(Solution().reversePairs(a) == 625000000);
        assert(SolutionBIT().reversePairs(b) == 625000000);
    }
    puts("reverse-pairs: ok");
}
#endif
