// sum-of-gcd-of-formed-pairs | LC 3867 | Medium | https://leetcode.com/problems/sum-of-gcd-of-formed-pairs/
// Approaches: 1) build prefixGcd in one pass, sort, pair with two pointers. O(n log n) <- primary
//             2) same but with a counting sort on the distinct prefixGcd values, O(n log V + V)
//                on the divisor spread, kept only to show the sort is not the interesting part.
//
// Read the construction carefully: prefixGcd[i] = gcd(nums[i], max of the prefix), not a running
// gcd. The prefix maximum only ever grows, so one scalar carries it; there is no need to keep the
// prefix around. Because mx_i >= nums[i], prefixGcd[i] is a divisor of nums[i] and in particular
// prefixGcd[0] = gcd(nums[0], nums[0]) = nums[0].
//
// The pairing is smallest-with-largest on the sorted array, which after sorting is just i against
// n-1-i for i < n/2. Odd n drops the exact middle element; with the two-pointer loop written as
// `lo < hi` that falls out with no special case.
//
// Sizes: n <= 10^5 and nums[i] <= 10^9, so every gcd fits in int and the sum fits in long long
// only in the sense that 5*10^4 pairs times 10^9 is 5*10^13. int would overflow, long long is the
// declared return type, and the accumulator must be long long, not int.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: prefix max, sort, two pointers. Time O(n log n), Space O(n). PRIMARY.
class Solution {
public:
    long long gcdSum(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> pg(n);
        int mx = 0;
        for (int i = 0; i < n; ++i) {
            mx = max(mx, nums[i]);
            pg[i] = (int)gcd(nums[i], mx);
        }
        sort(pg.begin(), pg.end());
        long long total = 0;
        for (int lo = 0, hi = n - 1; lo < hi; ++lo, --hi) total += gcd(pg[lo], pg[hi]);
        return total;
    }
};

// ===== Approach 2: counting sort over the value range actually used. Time O(n log V + V).
// Every prefixGcd divides some nums[i] <= 10^9, so a raw bucket array is out of the question;
// bucket over the sorted distinct values instead. This is only a demonstration that the O(n log n)
// sort is not the bottleneck, the gcd calls are.
class SolutionCounting {
public:
    long long gcdSum(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> pg(n);
        int mx = 0;
        for (int i = 0; i < n; ++i) {
            mx = max(mx, nums[i]);
            pg[i] = (int)gcd(nums[i], mx);
        }
        vector<int> vals(pg);
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        vector<int> cnt(vals.size(), 0);
        for (int v : pg) ++cnt[lower_bound(vals.begin(), vals.end(), v) - vals.begin()];

        vector<int> order;                      // rebuilt sorted array, straight from the counts
        order.reserve(n);
        for (size_t k = 0; k < vals.size(); ++k) order.insert(order.end(), cnt[k], vals[k]);
        long long total = 0;
        for (int lo = 0, hi = n - 1; lo < hi; ++lo, --hi) total += gcd(order[lo], order[hi]);
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
// Literal transcription of the statement, used as the oracle.
static long long naive(vector<int> nums) {
    int n = (int)nums.size();
    vector<int> pg;
    int mx = INT_MIN;
    for (int i = 0; i < n; ++i) {
        mx = max(mx, nums[i]);
        pg.push_back((int)__gcd(nums[i], mx));
    }
    sort(pg.begin(), pg.end());
    deque<int> d(pg.begin(), pg.end());
    long long s = 0;
    while (d.size() >= 2) {
        int a = d.front(); d.pop_front();
        int b = d.back();  d.pop_back();
        s += __gcd(a, b);
    }
    return s;                                   // a lone middle element is left in d and ignored
}

int main() {
    {  // the two samples
        vector<int> a{2, 6, 4};                 // prefixGcd 2,6,2 -> sorted 2,2,6 -> gcd(2,6)=2
        assert(Solution().gcdSum(a) == 2);
        assert(SolutionCounting().gcdSum(a) == 2);
        vector<int> b{3, 6, 2, 8};              // 3,6,2,8 -> gcd(2,8)+gcd(3,6) = 2+3 = 5
        assert(Solution().gcdSum(b) == 5);
        assert(SolutionCounting().gcdSum(b) == 5);
    }
    {  // n == 1: no pair can be formed at all
        vector<int> one{1000000000};
        assert(Solution().gcdSum(one) == 0);
        assert(SolutionCounting().gcdSum(one) == 0);
    }
    {  // prefixGcd uses the prefix maximum, not a running gcd and not nums[i] itself.
        // [3,6,4]: maxima 3,6,6 -> prefixGcd 3,6,2 -> sorted 2,3,6 -> gcd(2,6) = 2, middle 3 gone.
        // A running gcd gives 3,3,1 -> gcd(1,3) = 1; ignoring mx gives 3,4,6 -> gcd(3,6) = 3.
        vector<int> v{3, 6, 4};
        assert(naive(v) == 2);
        assert(Solution().gcdSum(v) == 2);
        assert(SolutionCounting().gcdSum(v) == 2);
    }
    {  // all equal: prefixGcd is the value everywhere, every pair contributes it
        vector<int> same(9, 12);                // 4 pairs of 12, middle element dropped
        assert(Solution().gcdSum(same) == 48);
        assert(SolutionCounting().gcdSum(same) == 48);
    }
    {  // strictly decreasing, so the prefix max is nums[0] the whole way
        vector<int> dec{100, 75, 50, 25};       // pg 100,25,50,25 -> sorted 25,25,50,100
        assert(Solution().gcdSum(dec) == 25 + 25);   // gcd(25,100)=25, gcd(25,50)=25
        assert(naive(dec) == 50);
    }
    {  // random against the literal oracle, both approaches, odd and even n
        mt19937 rng(3867);
        for (int t = 0; t < 800; ++t) {
            int n = (int)(rng() % 12) + 1;
            vector<int> v(n);
            for (int& x : v) x = (int)(rng() % 60) + 1;
            long long want = naive(v);
            assert(Solution().gcdSum(v) == want);
            assert(SolutionCounting().gcdSum(v) == want);
        }
    }
    {  // n and nums[i] at the stated limits, and a sum that overflows a 32-bit accumulator:
        // 10^5 copies of 10^9 gives 5*10^4 pairs each worth 10^9, i.e. 5*10^13.
        vector<int> big(100000, 1000000000);
        assert(Solution().gcdSum(big) == 50000LL * 1000000000LL);
        vector<int> mixed(100000);
        mt19937 rng(1);
        for (int& x : mixed) x = (int)(rng() % 1000000000) + 1;
        long long r = Solution().gcdSum(mixed);
        assert(r == SolutionCounting().gcdSum(mixed));
        assert(r > 0);
    }
    puts("sum-of-gcd-of-formed-pairs: ok");
}
#endif
