// find-greatest-common-divisor-of-array | LC 1979 | Easy | https://leetcode.com/problems/find-greatest-common-divisor-of-array/
// Approaches: 1) one pass for min and max, then Euclid, O(n + log v)  <- primary
//             2) the hint's trial division downward from min, O(n + min)
//             3) gcd(first, last), the wrong one that passes all three samples
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: minmax in one pass, Euclid on the pair. Time O(n + log v), Space O(1). PRIMARY.
// Nothing between the min and the max matters. 1 <= nums[i] so min is never 0 and Euclid always
// terminates on a positive value; the "gcd(x, 0) = x" edge never comes up.
class Solution {
public:
    int findGCD(vector<int>& nums) {
        auto [lo, hi] = minmax_element(nums.begin(), nums.end());
        int a = *lo, b = *hi;
        while (a) { int t = b % a; b = a; a = t; }
        return b;
    }
};

// ===== Approach 2: the hint. Walk d down from min, first d dividing both wins. Time O(n + min), Space O(1).
// min <= 1000 so this is fine here, and it is worth keeping because it shows why the answer can
// never exceed the smallest element: a common divisor divides min, so it is at most min.
class SolutionTrial {
public:
    int findGCD(vector<int>& nums) {
        auto [lo, hi] = minmax_element(nums.begin(), nums.end());
        int mn = *lo, mx = *hi;
        for (int d = mn; d >= 1; --d)
            if (mn % d == 0 && mx % d == 0) return d;
        return 1;
    }
};

// ===== WRONG: gcd of the first and last elements instead of the min and the max.
// Kept because it passes every official sample: [2,5,6,9,10] has its min first and max last,
// [7,5,6,8,3] gives gcd(7,3) = 1 which is also the real answer, and [3,3] is trivially both.
// It only breaks when the extremes sit in the interior, e.g. [6,4,8].
class SolutionWrong {
public:
    int findGCD(vector<int>& nums) {
        int a = nums.front(), b = nums.back();
        while (a) { int t = b % a; b = a; a = t; }
        return b;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{2,5,6,9,10}; assert(Solution().findGCD(a) == 2); assert(SolutionTrial().findGCD(a) == 2); }
    { vector<int> a{7,5,6,8,3};  assert(Solution().findGCD(a) == 1); assert(SolutionTrial().findGCD(a) == 1); }
    { vector<int> a{3,3};        assert(Solution().findGCD(a) == 3); assert(SolutionTrial().findGCD(a) == 3); }

    // n = 2, the smallest allowed array, min dividing max exactly
    { vector<int> a{4,12}; assert(Solution().findGCD(a) == 4); assert(SolutionTrial().findGCD(a) == 4); }
    // reversed, to show order is irrelevant
    { vector<int> a{12,4}; assert(Solution().findGCD(a) == 4); }
    // a 1 anywhere forces the answer to 1
    { vector<int> a{1000,1,999}; assert(Solution().findGCD(a) == 1); assert(SolutionTrial().findGCD(a) == 1); }
    // both value bounds at once
    { vector<int> a{1000,1000}; assert(Solution().findGCD(a) == 1000); }
    // all equal: gcd(v, v) = v
    { vector<int> a(50, 42); assert(Solution().findGCD(a) == 42); assert(SolutionTrial().findGCD(a) == 42); }
    // coprime extremes with a common factor sitting in the middle, so gcd(all) != gcd(min, max)
    { vector<int> a{9,6,4}; assert(Solution().findGCD(a) == 1); }

    // the separating case for SolutionWrong: min and max are both in the interior
    { vector<int> a{6,4,8};
      assert(Solution().findGCD(a) == 4);
      assert(SolutionWrong().findGCD(a) == 2); }
    // and it agrees with the samples, which is why the samples cannot catch it
    { vector<int> s1{2,5,6,9,10}, s2{7,5,6,8,3}, s3{3,3};
      assert(SolutionWrong().findGCD(s1) == 2);
      assert(SolutionWrong().findGCD(s2) == 1);
      assert(SolutionWrong().findGCD(s3) == 3); }

    // n at the stated limit, every value present, so min = 1 and the answer is 1
    { vector<int> a(1000); for (int i = 0; i < 1000; ++i) a[i] = i + 1;
      assert(Solution().findGCD(a) == 1); assert(SolutionTrial().findGCD(a) == 1); }
    // n at the limit with a real common factor: multiples of 7 from 7 to 7000 capped by the
    // value bound, so use 7..994 repeated. min 7, max 994, gcd 7.
    { vector<int> a(1000); for (int i = 0; i < 1000; ++i) a[i] = 7 * (1 + i % 142);
      assert(Solution().findGCD(a) == 7); assert(SolutionTrial().findGCD(a) == 7); }

    // the two correct approaches agree on every pair in range
    for (int mn = 1; mn <= 60; ++mn)
        for (int mx = mn; mx <= 60; ++mx) {
            vector<int> a{mx, mn, (mn + mx) / 2};
            assert(Solution().findGCD(a) == SolutionTrial().findGCD(a));
            assert(Solution().findGCD(a) == (int)gcd(mn, mx));
        }

    puts("find-greatest-common-divisor-of-array: ok");
}
#endif
