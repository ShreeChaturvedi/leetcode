// minimum-element-after-replacement-with-digit-sum | LC 3300 | Easy | https://leetcode.com/problems/minimum-element-after-replacement-with-digit-sum/
// Approaches: 1) digit sum by repeated /10, take the min in one pass O(n log V)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one pass, arithmetic digit sum. Time O(n * digits), Space O(1). PRIMARY.
// No array has to be rebuilt: the minimum of the transformed values is just a running min over the
// digit sums. The only thing worth getting right is that digitSum is not monotone in the input
// (999 -> 27 but 1000 -> 1), so you cannot find the min first and then transform it.
class Solution {
public:
    int minElement(vector<int>& nums) {
        int best = INT_MAX;
        for (int x : nums) {
            int s = 0;
            for (; x > 0; x /= 10) s += x % 10;
            best = min(best, s);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{10, 12, 13, 14};   assert(Solution().minElement(a) == 1); }   // sample 1
    { vector<int> a{1, 2, 3, 4};       assert(Solution().minElement(a) == 1); }   // sample 2, already single digits
    { vector<int> a{999, 19, 199};     assert(Solution().minElement(a) == 10); }  // sample 3, min is not the smallest input
    { vector<int> a{10000};            assert(Solution().minElement(a) == 1); }   // single element at the upper bound
    { vector<int> a{9999};             assert(Solution().minElement(a) == 36); }  // the largest possible digit sum
    { vector<int> a{5};                assert(Solution().minElement(a) == 5); }   // n = 1, lower bound value
    { vector<int> a{100, 1000, 10000}; assert(Solution().minElement(a) == 1); }   // ties
    { vector<int> a{9, 18, 27, 36};    assert(Solution().minElement(a) == 9); }   // all digit sums equal

    // n at the stated limit, values at the stated limit, checked against a string-based reference.
    {
        vector<int> a(100);
        mt19937 rng(3300);
        int want = INT_MAX;
        for (int& x : a) {
            x = 1 + rng() % 10000;
            int s = 0;
            for (char c : to_string(x)) s += c - '0';
            want = min(want, s);
        }
        assert(Solution().minElement(a) == want);
    }
    puts("minimum-element-after-replacement-with-digit-sum: ok");
}
#endif
