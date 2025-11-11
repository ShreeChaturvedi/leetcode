// 3sum-closest | LC 16 | Medium | https://leetcode.com/problems/3sum-closest/
// Approaches: 1) sort + two pointers O(n^2)  <- primary  2) brute force over every triple O(n^3)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort, then fix i and squeeze two pointers. Time O(n^2), Space O(1). PRIMARY.
// Sorting makes the sum monotone in each pointer, so a sum below target can only be improved by
// moving l right and one above target by moving r left. An exact hit is optimal, so return early.
// nums[i] is within +-1000 and there are 3 terms, so the sum fits in int, but target - sum is
// compared with abs() and never accumulated, so no widening is needed.
class Solution {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), best = nums[0] + nums[1] + nums[2];
        for (int i = 0; i + 2 < n; ++i) {
            int l = i + 1, r = n - 1;
            while (l < r) {
                int sum = nums[i] + nums[l] + nums[r];
                if (abs(sum - target) < abs(best - target)) best = sum;
                if (sum == target) return sum;             // cannot do better
                if (sum < target) ++l;
                else --r;
            }
        }
        return best;
    }
};

// ===== Approach 2: every triple. Time O(n^3), Space O(1). n <= 500 makes this 2*10^7 and it passes,
// but it is the baseline the two-pointer scan replaces: sorting turns the inner O(n^2) pair search
// into one O(n) squeeze.
class SolutionBrute {
public:
    int threeSumClosest(vector<int>& nums, int target) {
        int n = nums.size(), best = nums[0] + nums[1] + nums[2];
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                for (int k = j + 1; k < n; ++k) {
                    int s = nums[i] + nums[j] + nums[k];
                    if (abs(s - target) < abs(best - target)) best = s;
                }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{-1,2,1,-4};  assert(Solution().threeSumClosest(a, 1) == 2); }      // sample
    { vector<int> a{0,0,0};      assert(Solution().threeSumClosest(a, 1) == 0); }      // sample, n = 3
    { vector<int> a{1,1,1,0};    assert(Solution().threeSumClosest(a, -100) == 2); }   // target far below range
    { vector<int> a{1,1,1,0};    assert(Solution().threeSumClosest(a, 100) == 3); }    // target far above range
    { vector<int> a{-1000,-1000,-1000,1000,1000,1000}; assert(Solution().threeSumClosest(a, 0) == -1000); }  // tie, either sign
    { vector<int> a{4,0,5,-5,3,3,0,-4,-5}; assert(Solution().threeSumClosest(a, -2) == -2); }  // exact hit
    {   // n at the stated limit, checked against the O(n^3) definition on a smaller random array
        mt19937 rng(11);
        for (int t = 0; t < 30; ++t) {
            int n = 3 + rng() % 12, target = (int)(rng() % 41) - 20;
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 41) - 20;
            vector<int> copy = a;
            int got = Solution().threeSumClosest(copy, target);
            int want = SolutionBrute().threeSumClosest(a, target);
            assert(abs(got - target) == abs(want - target));      // a tie can pick either sum
        }
        vector<int> big(500);                                 // values -1000, -996, ..., 996
        for (int i = 0; i < 500; ++i) big[i] = i * 4 - 1000;
        assert(Solution().threeSumClosest(big, 10000) == 996 + 992 + 988);   // target out of reach
        assert(Solution().threeSumClosest(big, 0) == 0);
    }
    puts("3sum-closest: ok");
}
#endif
