// max-consecutive-ones | LC 485 | Easy | https://leetcode.com/problems/max-consecutive-ones/
// Approaches: 1) single pass, reset the run on a zero O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one pass, running run-length. Time O(n), Space O(1). PRIMARY.
// The only trap is taking the max only when a zero arrives: a trailing run of ones never sees
// one, so the answer is short by that run. Take the max on every element instead.
class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int best = 0, run = 0;
        for (int x : nums) {
            run = x ? run + 1 : 0;
            best = max(best, run);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {
        vector<int> a{1, 1, 0, 1, 1, 1};
        assert(Solution().findMaxConsecutiveOnes(a) == 3);          // sample
    }
    {
        vector<int> a{1, 0, 1, 1, 0, 1};
        assert(Solution().findMaxConsecutiveOnes(a) == 2);          // sample 2
    }
    {
        vector<int> a{0};
        assert(Solution().findMaxConsecutiveOnes(a) == 0);          // no ones at all
    }
    {
        vector<int> a{1};
        assert(Solution().findMaxConsecutiveOnes(a) == 1);          // single one
    }
    {
        vector<int> a{0, 0, 1, 1, 1};
        assert(Solution().findMaxConsecutiveOnes(a) == 3);          // best run is at the END
    }
    {
        vector<int> a(100000, 1);                                   // n at the stated limit
        assert(Solution().findMaxConsecutiveOnes(a) == 100000);
    }
    puts("max-consecutive-ones: ok");
}
#endif
