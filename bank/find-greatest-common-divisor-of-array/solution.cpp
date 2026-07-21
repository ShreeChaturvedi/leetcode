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
