// count-of-range-sum | LC 327 | Hard | https://leetcode.com/problems/count-of-range-sum/
// Approaches: 1) merge sort over the prefix sums, counting cross pairs with two moving pointers.
//                O(n log n) time, O(n) space <- primary
//             2) BIT over the coordinate-compressed prefix sums, same complexity, different shape
//             3) O(n^2) accumulation, the oracle
//
// Rewrite the condition first. With S[0] = 0 and S[j] = nums[0] + ... + nums[j-1], the range sum
// over [i, j] is S[j+1] - S[i], so the answer is the number of pairs p < q in [0, n] with
//     lower <= S[q] - S[p] <= upper,  i.e.  S[q] - upper <= S[p] <= S[q] - lower.
// There are n+1 prefix sums, not n, and forgetting S[0] loses every range that starts at index 0.
//
// Overflow is real here and is not a stylistic long long: nums[i] spans the full int range down to
// -2^31, and 10^5 of them sum to 2.1*10^14, which is 17 bits past what int holds. The prefix array
// must be long long. So must S[q] - upper and S[q] - lower, which can run off either end. The
// running count also wants long long even though the statement promises the answer fits in int:
// nothing stops an intermediate subproblem from being large, and the cast belongs at the return.
//
// Why merge sort. Sorting the prefix sums outright destroys the p < q constraint. Merge sort keeps
// it: when the two halves are each sorted, every p in the left half genuinely precedes every q in
// the right half by index, so counting the left-half values landing in [S[q]-upper, S[q]-lower] is
// exactly the cross contribution, and both window ends advance monotonically as S[q] grows. Two
// pointers, not two binary searches, so the merge step stays linear.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: merge sort on the prefix sums. Time O(n log n), Space O(n). PRIMARY.
class Solution {
    vector<long long> s, tmp;
    long long lo_, up_;

    long long go(int lo, int hi) {                    // half-open [lo, hi) over s
        if (hi - lo <= 1) return 0;
        int mid = lo + (hi - lo) / 2;
        long long cnt = go(lo, mid) + go(mid, hi);
        // both halves are sorted now; for each left value count the right values in window
        int j = mid, k = mid;
        for (int i = lo; i < mid; ++i) {
            while (j < hi && s[j] - s[i] < lo_) ++j;   // first q with S[q] - S[p] >= lower
            while (k < hi && s[k] - s[i] <= up_) ++k;  // first q past upper
            cnt += k - j;                              // j and k only move right as s[i] grows
        }
        merge(s.begin() + lo, s.begin() + mid, s.begin() + mid, s.begin() + hi, tmp.begin() + lo);
        copy(tmp.begin() + lo, tmp.begin() + hi, s.begin() + lo);
        return cnt;
    }
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = (int)nums.size();
        s.assign(n + 1, 0);
        for (int i = 0; i < n; ++i) s[i + 1] = s[i] + nums[i];   // long long accumulation
        tmp.assign(n + 1, 0);
        lo_ = lower;
        up_ = upper;
        return (int)go(0, n + 1);
    }
};

// ===== Approach 2: BIT over compressed prefix sums. Time O(n log n), Space O(n).
// Sweep q left to right; the tree holds exactly the S[p] with p < q, so a range query answers the
// rewritten condition directly. Only values that actually occur in S are ever inserted, so the
// query bounds S[q]-upper and S[q]-lower are resolved by binary search into the same sorted
// distinct array rather than needing their own coordinates.
class SolutionBIT {
    vector<int> bit;
    void add(int i) { for (++i; i < (int)bit.size(); i += i & -i) ++bit[i]; }
    int qry(int i) { int t = 0; for (++i; i > 0; i -= i & -i) t += bit[i]; return t; }  // [0, i]
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = (int)nums.size();
        vector<long long> s(n + 1, 0);
        for (int i = 0; i < n; ++i) s[i + 1] = s[i] + nums[i];
        vector<long long> vals(s);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        bit.assign(vals.size() + 1, 0);

        long long cnt = 0;
        for (int q = 0; q <= n; ++q) {
            long long lo = s[q] - upper, hi = s[q] - lower;      // both can leave the value range
            int a = (int)(lower_bound(vals.begin(), vals.end(), lo) - vals.begin());
            int b = (int)(upper_bound(vals.begin(), vals.end(), hi) - vals.begin()) - 1;
            if (a <= b) cnt += qry(b) - (a > 0 ? qry(a - 1) : 0);
            add((int)(lower_bound(vals.begin(), vals.end(), s[q]) - vals.begin()));
        }
        return (int)cnt;
    }
};

// ===== Approach 3: every (i, j) with a running sum. Time O(n^2), Space O(1). Oracle.
class SolutionBrute {
public:
    int countRangeSum(vector<int>& nums, int lower, int upper) {
        int n = (int)nums.size();
        long long cnt = 0;
        for (int i = 0; i < n; ++i) {
            long long sum = 0;
            for (int j = i; j < n; ++j) {
                sum += nums[j];
                if (sum >= lower && sum <= upper) ++cnt;
            }
        }
        return (int)cnt;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int lower, int upper, int want) {
    auto a = nums, b = nums, c = nums;
    assert(Solution().countRangeSum(a, lower, upper) == want);
    assert(SolutionBIT().countRangeSum(b, lower, upper) == want);
    assert(SolutionBrute().countRangeSum(c, lower, upper) == want);
}

int main() {
    {  // the two samples
        check({-2, 5, -1}, -2, 2, 3);                    // [0,0], [2,2], [0,2]
        check({0}, 0, 0, 1);
    }
    {  // single element, in and out of range; n == 1 is the stated minimum
        check({5}, 0, 4, 0);
        check({5}, 5, 5, 1);
        check({-5}, -5, -5, 1);
    }
    {  // all zeros with a window containing 0: every one of the n(n+1)/2 subarrays counts, which
        // is what breaks a solution that forgets S[0] or that dedupes equal prefix sums
        check({0, 0, 0, 0}, 0, 0, 10);
        check({0, 0, 0, 0}, 1, 2, 0);
    }
    {  // ranges that start at index 0 only exist because S[0] = 0 is in the multiset
        check({1, 2, 3}, 6, 6, 1);                       // only the whole array
        check({1, 2, 3}, 1, 1, 1);
        check({-1, -1, -1}, -3, -3, 1);
    }
    {  // the int-overflow case: 10^5 copies of INT_MAX. True prefix sums reach 2.1*10^14, every
        // range sum is at least 2^31, and the window is tiny, so the answer is 0. Accumulate the
        // prefix sums in int and they wrap into the window and report thousands of hits.
        vector<int> big(100000, INT_MAX);
        auto a = big, b = big;
        assert(Solution().countRangeSum(a, -100000, 100000) == 0);
        assert(SolutionBIT().countRangeSum(b, -100000, 100000) == 0);
        vector<int> small(100000, INT_MIN);              // -2^31 is a legal value, |INT_MIN| is not
        auto c = small, d = small;
        assert(Solution().countRangeSum(c, -100000, 100000) == 0);
        assert(SolutionBIT().countRangeSum(d, -100000, 100000) == 0);
    }
    {  // extreme values that cancel: S alternates 0, 2^31-1, -1, 2^31-2, -2, ... so the negative
        // prefixes are one apart and land inside a narrow window
        vector<int> alt;
        for (int i = 0; i < 2000; ++i) { alt.push_back(INT_MAX); alt.push_back(INT_MIN); }
        auto a = alt, b = alt, c = alt;
        int want = SolutionBrute().countRangeSum(c, -3, 3);
        assert(Solution().countRangeSum(a, -3, 3) == want);
        assert(SolutionBIT().countRangeSum(b, -3, 3) == want);
        assert(want > 0);
    }
    {  // random against the oracle: small arrays, negatives, duplicates, empty and inverted windows
        mt19937 rng(327);
        for (int t = 0; t < 600; ++t) {
            int n = (int)(rng() % 25) + 1;
            vector<int> v(n);
            for (int& x : v) x = (int)(rng() % 21) - 10;
            int lo = (int)(rng() % 21) - 10, up = lo + (int)(rng() % 8);
            check(v, lo, up, SolutionBrute().countRangeSum(v, lo, up));
        }
    }
    {  // random with the full int value range, still checked against the oracle at n = 1500
        mt19937 rng(1);
        vector<int> v(1500);
        for (int& x : v) x = (int)(rng() - 2147483648u);
        auto a = v, b = v, c = v;
        int want = SolutionBrute().countRangeSum(c, -50000, 50000);
        assert(Solution().countRangeSum(a, -50000, 50000) == want);
        assert(SolutionBIT().countRangeSum(b, -50000, 50000) == want);
    }
    {  // n at the stated limit: the O(n^2) oracle would be 10^10 additions, these are O(n log n).
        // Values are small and the window is wide, so the count is genuinely large.
        int n = 100000;
        mt19937 rng(2);
        vector<int> v(n);
        for (int& x : v) x = (int)(rng() % 2001) - 1000;
        auto a = v, b = v;
        int r1 = Solution().countRangeSum(a, -100, 100);
        int r2 = SolutionBIT().countRangeSum(b, -100, 100);
        assert(r1 == r2);
        assert(r1 > 0);
    }
    puts("count-of-range-sum: ok");
}
#endif
