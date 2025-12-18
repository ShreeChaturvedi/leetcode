// sorted-gcd-pair-queries | LC 3312 | Hard | https://leetcode.com/problems/sorted-gcd-pair-queries/
// Approaches: 1) divisor-count sieve + inclusion-exclusion downward, prefix sums, binary search
//                per query  <- primary
//             2) brute force over all n^2/2 pairs, sort, index. Only viable for the tests.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: counting sieve. Time O(M log M + n + q log M), Space O(M) with M = max(nums).
// PRIMARY.
// gcdPairs has up to n(n-1)/2 = ~5e9 entries, so it can never be built. But it is sorted, and its
// values are bounded by M <= 5e4, so what a query really needs is the COUNT of pairs at each gcd
// value, then a prefix sum, then a binary search for the first value whose cumulative count
// exceeds the query index.
//
// Counting pairs with gcd exactly g directly is hard; counting pairs whose gcd is a MULTIPLE of g
// is easy. Let cnt[v] be how many nums equal v, and mult[g] = sum of cnt[g], cnt[2g], cnt[3g], ...
// the count of elements divisible by g. Every pair drawn from those elements has a gcd divisible
// by g, so
//     atLeast[g] = mult[g] * (mult[g] - 1) / 2      pairs whose gcd is a multiple of g
//     exact[g]   = atLeast[g] - sum over k >= 2 of exact[k*g]
// Computing exact[] from g = M down to 1 makes every exact[k*g] on the right already final. Both
// the mult and the subtraction loops are harmonic, M/1 + M/2 + ... = O(M log M), about 5.5e5
// operations at M = 5e4.
//
// The counts are pair counts up to ~5e9, so exact[], the prefix sums, and the query values are all
// long long. That overflow is the one real trap here: mult[g] fits in int, mult*(mult-1)/2 does not.
class Solution {
public:
    vector<int> gcdValues(vector<int>& nums, vector<long long>& queries) {
        int M = *max_element(nums.begin(), nums.end());
        vector<int> cnt(M + 1, 0);
        for (int x : nums) ++cnt[x];

        vector<long long> exact(M + 1, 0);
        for (int g = M; g >= 1; --g) {
            long long mult = 0;
            for (int v = g; v <= M; v += g) mult += cnt[v];          // elements divisible by g
            exact[g] = mult * (mult - 1) / 2;                        // pairs with gcd a multiple of g
            for (int k = 2LL * g; k <= M; k += g) exact[g] -= exact[k];   // strip the multiples
        }

        // prefix[g] = number of pairs with gcd <= g. Non-decreasing, so upper_bound finds the
        // smallest g with prefix[g] > index, which is the value sitting at that index.
        vector<long long> prefix(M + 1, 0);
        for (int g = 1; g <= M; ++g) prefix[g] = prefix[g - 1] + exact[g];

        vector<int> answer;
        answer.reserve(queries.size());
        for (long long q : queries) {
            int g = (int)(upper_bound(prefix.begin(), prefix.end(), q) - prefix.begin());
            answer.push_back(g);
        }
        return answer;
    }
};

// ===== Approach 2: every pair, sort, index. Time O(n^2 log n), Space O(n^2). At n = 1e5 that is
// 5e9 gcds and 40 GB of storage, so it exists only to check approach 1 on small inputs.
class SolutionBrute {
public:
    vector<int> gcdValues(vector<int>& nums, vector<long long>& queries) {
        vector<int> pairs;
        for (size_t i = 0; i < nums.size(); ++i)
            for (size_t j = i + 1; j < nums.size(); ++j) pairs.push_back((int)gcd(nums[i], nums[j]));
        sort(pairs.begin(), pairs.end());
        vector<int> answer;
        for (long long q : queries) answer.push_back(pairs[(size_t)q]);
        return answer;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: gcdPairs sorted is [1,1,2]
        vector<int> nums{2, 3, 4};
        vector<long long> q{0, 2, 2};
        assert((Solution().gcdValues(nums, q) == vector<int>{1, 2, 2}));
    }
    {   // sample 2: gcdPairs sorted is [1,1,1,2,2,4]
        vector<int> nums{4, 4, 2, 1};
        vector<long long> q{5, 3, 1, 0};
        assert((Solution().gcdValues(nums, q) == vector<int>{4, 2, 1, 1}));
    }
    {   // sample 3: n = 2, the stated minimum. One pair, both queries hit index 0.
        vector<int> nums{2, 2};
        vector<long long> q{0, 0};
        assert((Solution().gcdValues(nums, q) == vector<int>{2, 2}));
    }
    {   // all values equal to the maximum 5e4: every gcd is 5e4, and exact[] must not double count
        vector<int> nums(50, 50000);
        vector<long long> q{0, 1224};                 // 50*49/2 = 1225 pairs, last index is 1224
        assert((Solution().gcdValues(nums, q) == vector<int>{50000, 50000}));
    }
    {   // all ones: every gcd is 1, the smallest possible value
        vector<int> nums(10, 1);
        vector<long long> q{0, 44};
        assert((Solution().gcdValues(nums, q) == vector<int>{1, 1}));
    }
    {   // coprime values, so every pair has gcd 1 and the answer never leaves 1
        vector<int> nums{2, 3, 5, 7, 11};
        vector<long long> q{0, 9};
        assert((Solution().gcdValues(nums, q) == vector<int>{1, 1}));
    }
    {   // randomized cross-check against the brute force
        mt19937 rng(20260726);
        for (int t = 0; t < 400; ++t) {
            int n = uniform_int_distribution<int>(2, 12)(rng);
            int hi = uniform_int_distribution<int>(1, 60)(rng);
            vector<int> nums(n);
            for (int& x : nums) x = uniform_int_distribution<int>(1, hi)(rng);
            long long total = (long long)n * (n - 1) / 2;
            vector<long long> q;
            for (long long k = 0; k < total; ++k) q.push_back(k);      // every index, in order
            assert(Solution().gcdValues(nums, q) == SolutionBrute().gcdValues(nums, q));
        }
    }
    {   // stress at the stated limits: n = 1e5 values up to 5e4, 1e5 queries. Pair counts here run
        // to ~5e9, past int, so this also exercises the long long arithmetic.
        const int n = 100000;
        mt19937 rng(99);
        vector<int> nums(n);
        for (int& x : nums) x = uniform_int_distribution<int>(1, 50000)(rng);
        long long total = (long long)n * (n - 1) / 2;
        assert(total > INT_MAX);                      // 4999950000, the overflow the ints would hit
        vector<long long> q;
        for (int i = 0; i < 100000; ++i)
            q.push_back(uniform_int_distribution<long long>(0, total - 1)(rng));
        q.push_back(0);
        q.push_back(total - 1);                       // the extreme indices
        vector<int> got = Solution().gcdValues(nums, q);
        assert(got.size() == q.size());
        assert(got[got.size() - 2] == 1);             // index 0: random values, plenty of coprimes
        for (int g : got) assert(g >= 1 && g <= 50000);
        // Sanity: the answer is monotone in the query index, so sorted queries give sorted answers.
        vector<long long> sortedQ = q;
        sort(sortedQ.begin(), sortedQ.end());
        vector<int> sortedGot = Solution().gcdValues(nums, sortedQ);
        assert(is_sorted(sortedGot.begin(), sortedGot.end()));
    }
    puts("sorted-gcd-pair-queries: ok");
}
#endif
