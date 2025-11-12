// find-numbers-with-even-number-of-digits | LC 1295 | Easy | https://leetcode.com/problems/find-numbers-with-even-number-of-digits/
// Approaches: 1) divide by 10 and count digits  2) range test, no loop per number  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: range test. Time O(n), Space O(1). PRIMARY.
// 1 <= nums[i] <= 1e5, so a value has an even digit count exactly when it lands in
// [10,99] (2 digits) or [1000,9999] (4 digits). 100000 has 6 digits, so it counts too.
class Solution {
public:
    int findNumbers(vector<int>& nums) {
        int c = 0;
        for (int x : nums)
            if ((x >= 10 && x <= 99) || (x >= 1000 && x <= 9999) || x == 100000) ++c;
        return c;
    }
};

// ===== Approach 1: count digits by repeated division. Time O(n log v), Space O(1).
// The general version; it does not bake in the 1e5 bound, which is why it is kept.
class SolutionDivide {
public:
    int findNumbers(vector<int>& nums) {
        int c = 0;
        for (int x : nums) {
            int d = 0;
            while (x > 0) { x /= 10; ++d; }
            if (d % 2 == 0) ++c;
        }
        return c;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{12,345,2,6,7896}; assert(Solution().findNumbers(a) == 2);
                                      assert(SolutionDivide().findNumbers(a) == 2); }
    { vector<int> a{555,901,482,1771}; assert(Solution().findNumbers(a) == 1);
                                       assert(SolutionDivide().findNumbers(a) == 1); }
    // every digit-count boundary in the allowed range, 1 through 100000
    { vector<int> a{1,9,10,99,100,999,1000,9999,10000,99999,100000};
      assert(Solution().findNumbers(a) == 5);          // 10,99,1000,9999,100000
      assert(SolutionDivide().findNumbers(a) == 5); }
    // none qualify
    { vector<int> a{1,2,3}; assert(Solution().findNumbers(a) == 0);
                            assert(SolutionDivide().findNumbers(a) == 0); }
    // all qualify, n at the stated limit
    { vector<int> a(500, 42); assert(Solution().findNumbers(a) == 500);
                              assert(SolutionDivide().findNumbers(a) == 500); }
    // the two agree on every legal value
    { for (int v = 1; v <= 100000; ++v) {
        vector<int> a{v};
        assert(Solution().findNumbers(a) == SolutionDivide().findNumbers(a));
      } }
    puts("find-numbers-with-even-number-of-digits: ok");
}
#endif
