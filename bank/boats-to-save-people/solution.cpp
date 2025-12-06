// boats-to-save-people | LC 881 | Medium | https://leetcode.com/problems/boats-to-save-people/
// Approaches: 1) sort + two pointers, pair heaviest with lightest O(n log n)  <- primary
//             2) counting sort on the weights, O(n + limit), since people[i] <= limit <= 3e4
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort, then two pointers from both ends. Time O(n log n), Space O(1). PRIMARY.
// The constraint that makes this easy and that people skim past: a boat carries AT MOST TWO people.
// Without that cap this is bin packing and NP-hard. With it, the answer is a greedy matching.
//
// Claim: it is always optimal to try to pair the heaviest remaining person with the lightest
// remaining person. Take the heaviest person h. h needs a boat regardless. If h can share with
// anybody, he can share with the lightest person l, because l is the easiest partner there is. And
// giving l to h costs nothing: l is the cheapest passenger to give away, so any solution that pairs
// h with someone else can be rewritten to pair h with l without getting worse (swap the partners).
// If h cannot even fit with l, then h fits with nobody and sails alone.
//
// So: if people[lo] + people[hi] <= limit, both board and lo advances. Otherwise only hi boards.
// Either way hi decreases and one boat is used, giving at most n iterations.
//
// Note people[i] <= limit is guaranteed, so nobody is unliftable and the loop always terminates.
class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        sort(people.begin(), people.end());
        int lo = 0, hi = (int)people.size() - 1, boats = 0;
        while (lo <= hi) {
            if (people[lo] + people[hi] <= limit) ++lo;   // lightest rides along for free
            --hi;                                          // heaviest always boards
            ++boats;
        }
        return boats;
    }
};

// ===== Approach 2: counting sort. Time O(n + limit), Space O(limit).
// Weights are bounded by limit <= 3e4 while n can be 5e4, so bucketing beats comparison sorting and
// the two-pointer walk runs over the weight axis instead of the person axis. Same greedy, different
// sort. Worth keeping because "the values are small integers" is the standard escape from an
// O(n log n) lower bound.
class SolutionCounting {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        vector<int> cnt(limit + 1, 0);
        for (int w : people) ++cnt[w];
        int lo = 1, hi = limit, boats = 0;
        while (lo <= hi) {
            while (lo <= hi && cnt[lo] == 0) ++lo;
            while (lo <= hi && cnt[hi] == 0) --hi;
            if (lo > hi) break;
            --cnt[hi];                                     // heaviest boards
            if (lo <= hi && lo + hi <= limit && cnt[lo] > 0) --cnt[lo];
            ++boats;
        }
        return boats;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> p{1, 2};
        assert(Solution().numRescueBoats(p, 3) == 1);
    }
    {   // sample 2
        vector<int> p{3, 2, 2, 1};
        assert(Solution().numRescueBoats(p, 3) == 3);
    }
    {   // sample 3: nobody can share
        vector<int> p{3, 5, 3, 4};
        assert(Solution().numRescueBoats(p, 5) == 4);
    }
    {   // n == 1, the stated minimum
        vector<int> p{7};
        assert(Solution().numRescueBoats(p, 7) == 1);
    }
    {   // everyone identical and pairable: exactly n/2 boats, odd n rounds up
        vector<int> p(7, 2);
        assert(Solution().numRescueBoats(p, 4) == 4);
    }
    {   // the case a "pair adjacent after sorting" greedy gets wrong.
        // sorted: 1 1 4 4, limit 5. Pairing adjacents gives (1,1) and (4,4) -> 4,4 does not fit,
        // so that greedy needs 3 boats. Lightest-with-heaviest gives (1,4) and (1,4) -> 2 boats.
        vector<int> p{4, 1, 4, 1};
        assert(Solution().numRescueBoats(p, 5) == 2);
        vector<int> q{4, 1, 4, 1};
        assert(SolutionCounting().numRescueBoats(q, 5) == 2);
    }
    {   // boundary weights: everyone at exactly limit, nobody shares
        vector<int> p{30000, 30000, 30000};
        assert(Solution().numRescueBoats(p, 30000) == 3);
    }
    {   // randomized cross-check of the two sorts against a brute-force optimum.
        // With a 2-seat cap the optimum equals a maximum matching in the "sum <= limit" graph, and
        // for tiny n a bitmask DP over subsets settles it independently of the greedy argument.
        auto optimal = [](vector<int> w, int limit) {
            int n = w.size();
            vector<int> dp(1 << n, INT_MAX);
            dp[0] = 0;
            for (int mask = 0; mask < (1 << n); ++mask) {
                if (dp[mask] == INT_MAX) continue;
                int i = 0;
                while (i < n && (mask >> i & 1)) ++i;       // first unseated person
                if (i == n) continue;
                int m1 = mask | (1 << i);
                dp[m1] = min(dp[m1], dp[mask] + 1);          // sails alone
                for (int j = i + 1; j < n; ++j)
                    if (!(mask >> j & 1) && w[i] + w[j] <= limit)
                        dp[m1 | (1 << j)] = min(dp[m1 | (1 << j)], dp[mask] + 1);
            }
            return dp[(1 << n) - 1];
        };
        mt19937 rng(881);
        for (int t = 0; t < 400; ++t) {
            int limit = 3 + rng() % 8;
            int n = 1 + rng() % 9;
            vector<int> w(n);
            for (int& v : w) v = 1 + rng() % limit;
            vector<int> a = w, b = w;
            int want = optimal(w, limit);
            assert(Solution().numRescueBoats(a, limit) == want);
            assert(SolutionCounting().numRescueBoats(b, limit) == want);
        }
    }
    {   // stress at the stated limits: n = 5e4, limit = 3e4
        int n = 50000, limit = 30000;
        vector<int> p(n);
        mt19937 rng(3);
        for (int& v : p) v = 1 + rng() % limit;
        vector<int> q = p;
        int a = Solution().numRescueBoats(p, limit);
        int b = SolutionCounting().numRescueBoats(q, limit);
        assert(a == b);
        assert(a >= (n + 1) / 2 && a <= n);
    }
    puts("boats-to-save-people: ok");
}
#endif
