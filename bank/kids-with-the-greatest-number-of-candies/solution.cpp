// kids-with-the-greatest-number-of-candies | LC 1431 | Easy | https://leetcode.com/problems/kids-with-the-greatest-number-of-candies/
// Approaches: 1) one pass for the max, one pass to compare O(n) <- primary
//             2) O(n^2) recompute the max of the others for each kid, kept to show it is the same answer
// The subtlety is what "greatest" compares against: the OTHER kids' current counts, not their
// counts after they also get the extras. So the bar is max(candies), fixed, and the test is
// candies[i] + extra >= max. Ties count, hence >= and not >.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: precompute the max. Time O(n), Space O(1) beyond the output. PRIMARY.
class Solution {
public:
    vector<bool> kidsWithCandies(vector<int>& candies, int extraCandies) {
        int best = *max_element(candies.begin(), candies.end());
        vector<bool> res(candies.size());
        for (size_t i = 0; i < candies.size(); ++i) res[i] = candies[i] + extraCandies >= best;
        return res;
    }
};

// ===== Approach 2: for each kid, take the max over everyone else. Time O(n^2), Space O(1).
// Worth writing once to see it agrees: giving kid i the extras cannot lower anyone else, so
// "max over the others" and "max over everyone" pick out the same kids.
class SolutionBrute {
public:
    vector<bool> kidsWithCandies(vector<int>& candies, int extraCandies) {
        int n = candies.size();
        vector<bool> res(n);
        for (int i = 0; i < n; ++i) {
            int other = 0;
            for (int j = 0; j < n; ++j)
                if (j != i) other = max(other, candies[j]);
            res[i] = candies[i] + extraCandies >= other;
        }
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> a{2, 3, 5, 1, 3};
        assert((Solution().kidsWithCandies(a, 3) == vector<bool>{true, true, true, false, true}));
        assert((SolutionBrute().kidsWithCandies(a, 3) == vector<bool>{true, true, true, false, true}));
    }
    {   // sample 2: only the current leader qualifies
        vector<int> a{4, 2, 1, 1, 2};
        assert((Solution().kidsWithCandies(a, 1) == vector<bool>{true, false, false, false, false}));
    }
    {   // sample 3: a tie at the top, both stay true
        vector<int> a{12, 1, 12};
        assert((Solution().kidsWithCandies(a, 10) == vector<bool>{true, false, true}));
    }
    {   // n == 2, the stated minimum; the leader plus extras still leads
        vector<int> a{1, 100};
        assert((Solution().kidsWithCandies(a, 50) == vector<bool>{false, true}));
    }
    {   // all equal: everyone is already at the max, so every answer is true even with extra 1
        vector<int> a(100, 7);
        assert(Solution().kidsWithCandies(a, 1) == vector<bool>(100, true));
    }
    {   // extras big enough to lift the worst kid to the leader exactly: >= not >
        vector<int> a{50, 100};
        assert((Solution().kidsWithCandies(a, 50) == vector<bool>{true, true}));
    }
    {   // n at the stated limit, brute agrees with the linear pass
        mt19937 rng(1431);
        vector<int> a(100);
        for (int& x : a) x = (int)(rng() % 100) + 1;
        int extra = (int)(rng() % 50) + 1;
        assert(Solution().kidsWithCandies(a, extra) == SolutionBrute().kidsWithCandies(a, extra));
    }
    puts("kids-with-the-greatest-number-of-candies: ok");
}
#endif
