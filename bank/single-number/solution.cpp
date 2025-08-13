// single-number | LC 136 | Easy | https://leetcode.com/problems/single-number/
// Approaches: 1) hash set / count map O(n) space  2) XOR fold O(1) space  <- primary
// Constraints: 1 <= n <= 3e4, -3e4 <= nums[i] <= 3e4, every element appears twice except one.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: XOR fold. Time O(n), Space O(1). PRIMARY.
// x^x == 0 and x^0 == x, and XOR is commutative, so the pairs cancel in any order
// and the loner is what is left. This is the only approach that meets the O(1)-space follow-up.
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int acc = 0;
        for (int v : nums) acc ^= v;
        return acc;
    }
};

// ===== Approach 1: toggle a hash set. Time O(n), Space O(n). The obvious answer, fails the follow-up.
class SolutionSet {
public:
    int singleNumber(vector<int>& nums) {
        unordered_set<int> seen;
        for (int v : nums)
            if (!seen.insert(v).second) seen.erase(v);   // second occurrence removes the first
        return *seen.begin();
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().singleNumber(nums) == want);
    assert(SolutionSet().singleNumber(nums) == want);
}
int main() {
    check({2, 2, 1}, 1);                       // sample 1
    check({4, 1, 2, 1, 2}, 4);                 // sample 2
    check({1}, 1);                             // single element
    check({0, 1, 0}, 1);                       // the loner is 1, zeros cancel
    check({-30000, 5, 5}, -30000);             // negative loner: XOR works on the sign bit too
    check({7, -7, 7}, -7);                     // value and its negation are distinct, no cancellation
    {                                          // large: 30001 elements, loner in the middle
        vector<int> a;
        for (int i = 1; i <= 15000; ++i) { a.push_back(i); a.push_back(i); }
        a.insert(a.begin() + 15000, -12345);
        check(a, -12345);
    }
    puts("single-number: ok");
}
#endif
