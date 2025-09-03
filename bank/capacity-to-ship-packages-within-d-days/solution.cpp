// capacity-to-ship-packages-within-d-days | LC 1011 | Medium | https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/
// Approaches: 1) binary search on the capacity O(n log sum)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search the answer. Time O(n log(sum)), Space O(1). PRIMARY.
// feasible(c) = "capacity c ships everything in <= days days" is monotone: if c works, c+1 works.
// So binary search the smallest feasible c. The low bound is max(weights) (a package must fit in one
// day, packages are never split); the high bound is sum(weights) (one day for everything).
class Solution {
public:
    int shipWithinDays(vector<int>& weights, int days) {
        int lo = *max_element(weights.begin(), weights.end());
        int hi = accumulate(weights.begin(), weights.end(), 0);
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (daysNeeded(weights, mid) <= days) hi = mid;   // feasible, keep it and go smaller
            else lo = mid + 1;
        }
        return lo;
    }

private:
    // Greedy: load the belt in order until the next package overflows, then start a new day.
    int daysNeeded(const vector<int>& w, int cap) {
        int d = 1, load = 0;
        for (int x : w) {
            if (load + x > cap) { ++d; load = 0; }
            load += x;
        }
        return d;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> w{1,2,3,4,5,6,7,8,9,10}; assert(Solution().shipWithinDays(w, 5) == 15); }  // sample
    { vector<int> w{3,2,2,4,1,4};          assert(Solution().shipWithinDays(w, 3) == 6); }   // sample
    { vector<int> w{1,2,3,1,1};            assert(Solution().shipWithinDays(w, 4) == 3); }   // sample: 1+2 | 3 | 1+1
    { vector<int> w{500};                  assert(Solution().shipWithinDays(w, 1) == 500); } // single package
    { vector<int> w{1,2,3,4,5};            assert(Solution().shipWithinDays(w, 5) == 5); }   // days == n: answer is max
    { vector<int> w{1,2,3,4,5};            assert(Solution().shipWithinDays(w, 1) == 15); }  // one day: answer is sum
    {                                                                                        // n at the stated limit
        vector<int> w(50000, 500);
        assert(Solution().shipWithinDays(w, 50000) == 500);
        assert(Solution().shipWithinDays(w, 1) == 25000000);
    }
    puts("capacity-to-ship-packages-within-d-days: ok");
}
#endif
