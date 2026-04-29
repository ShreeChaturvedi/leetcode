// best-sightseeing-pair | LC 1014 | Medium | https://leetcode.com/problems/best-sightseeing-pair/
// Approaches: 1) one pass, carry the best (values[i] + i) seen so far, O(n)  <- primary
//             2) brute force over every pair, O(n^2), kept for the derivation
// The whole trick is splitting the score by index. values[i] + values[j] + i - j is
// (values[i] + i) + (values[j] - j): the two halves share no variable, so for a fixed j the best
// partner is whichever i < j maximizes values[i] + i, and that is a running maximum.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: running max of the left half. Time O(n), Space O(1). PRIMARY.
// `best` holds max over i < j of (values[i] + i). Update it only AFTER scoring j, otherwise j
// pairs with itself and the answer becomes 2*values[j], which is not a legal pair (i < j is
// strict). Sample 1 catches exactly that bug: [8,1,5,2,6] would return 16 instead of 11.
// No overflow anywhere: values[i] <= 1000 and n <= 5*10^4, so values[i] + i <= 50999 and the
// score stays under ~52000. int is plenty; long long would be cargo cult here.
class Solution {
public:
    int maxScoreSightseeingPair(vector<int>& values) {
        int best = values[0] + 0;                      // i = 0 is the only candidate before j = 1
        int ans = INT_MIN;
        for (int j = 1; j < (int)values.size(); ++j) {
            ans = max(ans, best + values[j] - j);      // score with the best left partner so far
            best = max(best, values[j] + j);           // only now may j serve as a left endpoint
        }
        return ans;
    }
};

// ===== Approach 2: every pair. Time O(n^2), Space O(1). Kept for the derivation.
// n <= 5*10^4 makes this 1.25e9 pair evaluations, so it is a reference implementation for the
// tests, not a submission.
class SolutionBrute {
public:
    int maxScoreSightseeingPair(vector<int>& values) {
        int n = values.size(), ans = INT_MIN;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                ans = max(ans, values[i] + values[j] + i - j);
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: i = 0, j = 2 -> 8 + 5 + 0 - 2 = 11
        vector<int> v{8, 1, 5, 2, 6};
        assert(Solution().maxScoreSightseeingPair(v) == 11);
        assert(SolutionBrute().maxScoreSightseeingPair(v) == 11);
    }
    {   // sample 2 and the minimum length n = 2: the only pair is (0, 1)
        vector<int> v{1, 2};
        assert(Solution().maxScoreSightseeingPair(v) == 2);
        assert(SolutionBrute().maxScoreSightseeingPair(v) == 2);
    }
    {   // all equal: distance is pure loss, so adjacent is optimal -> 7 + 7 - 1 = 13
        vector<int> v(50, 7);
        assert(Solution().maxScoreSightseeingPair(v) == 13);
        assert(SolutionBrute().maxScoreSightseeingPair(v) == 13);
    }
    {   // the best pair is not the two largest values. The two 1000s sit 40 apart and score
        // 1000 + 1000 + 0 - 40 = 1960; the adjacent 990s score 990 + 990 + 20 - 21 = 1979.
        vector<int> v(41, 1);
        v[0] = 1000; v[40] = 1000; v[20] = 990; v[21] = 990;
        assert(Solution().maxScoreSightseeingPair(v) == 1979);
        assert(SolutionBrute().maxScoreSightseeingPair(v) == 1979);
    }
    {   // strictly decreasing: every extra step costs 1 and values drop too, so take (0, 1)
        vector<int> v{1000, 999, 998, 997};
        assert(Solution().maxScoreSightseeingPair(v) == 1000 + 999 - 1);
    }
    {   // minimum possible answer: all values 1, so the best is 1 + 1 - 1 = 1
        vector<int> v{1, 1};
        assert(Solution().maxScoreSightseeingPair(v) == 1);
    }
    {   // randomized differential check against the O(n^2) reference, values in the stated 1..1000
        mt19937 rng(1014);
        for (int t = 0; t < 300; ++t) {
            int n = 2 + rng() % 60;
            vector<int> v(n);
            for (int &x : v) x = 1 + rng() % 1000;
            assert(Solution().maxScoreSightseeingPair(v) ==
                   SolutionBrute().maxScoreSightseeingPair(v));
        }
    }
    {   // n at the stated limit of 5*10^4: the one-pass version must stay linear
        const int n = 50000;
        vector<int> v(n);
        mt19937 rng(7);
        for (int &x : v) x = 1 + rng() % 1000;
        v[n - 2] = 1000; v[n - 1] = 1000;              // planted optimum: 1000 + 1000 - 1
        assert(Solution().maxScoreSightseeingPair(v) == 1999);
    }
    puts("best-sightseeing-pair: ok");
}
#endif
