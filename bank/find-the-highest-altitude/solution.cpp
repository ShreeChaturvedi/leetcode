// find-the-highest-altitude | LC 1732 | Easy | https://leetcode.com/problems/find-the-highest-altitude/
// Approaches: 1) running prefix sum, track the max O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: running prefix sum. Time O(n), Space O(1). PRIMARY.
// gain[i] is the DELTA from point i to i+1, not an altitude. Altitudes are the prefix sums, and
// point 0 is altitude 0, so the answer starts at 0 and can never be negative.
class Solution {
public:
    int largestAltitude(vector<int>& gain) {
        int cur = 0, best = 0;
        for (int g : gain) {
            cur += g;
            best = max(best, cur);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {
        vector<int> a{-5, 1, 5, 0, -7};
        assert(Solution().largestAltitude(a) == 1);                 // sample: altitudes 0,-5,-4,1,1,-6
    }
    {
        vector<int> a{-4, -3, -2, -1, 4, 3, 2};
        assert(Solution().largestAltitude(a) == 0);                 // sample 2: never rises above the start
    }
    {
        vector<int> a{-100};
        assert(Solution().largestAltitude(a) == 0);                 // single all-downhill step
    }
    {
        vector<int> a{100};
        assert(Solution().largestAltitude(a) == 100);               // single climb
    }
    {
        vector<int> a{50, -100, 60, 60};
        assert(Solution().largestAltitude(a) == 70);                // peak is at the END, after a dip
    }
    {
        vector<int> a(100, 100);                                    // n and values at the stated limits
        assert(Solution().largestAltitude(a) == 10000);
    }
    puts("find-the-highest-altitude: ok");
}
#endif
