// single-number-ii | LC 137 | Medium | https://leetcode.com/problems/single-number-ii/
// Approaches: 1) hash map count O(n) space  2) per-bit count mod 3  3) ones/twos state machine <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: two-variable state machine. Time O(n), Space O(1). PRIMARY.
// Each bit is a mod-3 counter held in two bits: `twos:ones` cycles 00 -> 01 -> 10 -> 00.
// `ones` takes the xor then clears any bit already at count 2; `twos` does the same with the
// freshly updated `ones`. After the loop the leftover count-1 bits sit in `ones`.
// Order matters: update ones first, then twos with the new ones.
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ones = 0, twos = 0;
        for (int x : nums) {
            ones = (ones ^ x) & ~twos;
            twos = (twos ^ x) & ~ones;
        }
        return ones;
    }
};

// ===== Approach 2: count each bit, keep it if the count is not a multiple of 3.
// Time O(32n), Space O(1). The derivation the state machine compresses.
// Work in unsigned: 1 << 31 overflows a signed int, and >> on a negative int is not portable.
class SolutionBits {
public:
    int singleNumber(vector<int>& nums) {
        unsigned res = 0;
        for (int b = 0; b < 32; ++b) {
            int cnt = 0;
            for (int x : nums) cnt += (static_cast<unsigned>(x) >> b) & 1u;
            if (cnt % 3) res |= 1u << b;
        }
        return static_cast<int>(res);
    }
};

// ===== Approach 1: hash map. Time O(n), Space O(n). Fails the constant-space requirement.
class SolutionMap {
public:
    int singleNumber(vector<int>& nums) {
        unordered_map<int, int> cnt;
        for (int x : nums) ++cnt[x];
        for (auto& [v, c] : cnt) if (c == 1) return v;
        return 0;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().singleNumber(nums) == want);
    assert(SolutionBits().singleNumber(nums) == want);
    assert(SolutionMap().singleNumber(nums) == want);
}
int main() {
    check({2, 2, 3, 2}, 3);                       // sample 1
    check({0, 1, 0, 1, 0, 1, 99}, 99);            // sample 2
    check({7}, 7);                                // single element
    check({-2, -2, 1, -2}, 1);                    // the loner is positive, the triples negative
    check({-2, 1, 1, 1}, -2);                     // the loner is negative: sign bit must survive
    check({INT_MIN, INT_MIN, INT_MIN, INT_MAX}, INT_MAX);
    check({INT_MAX, INT_MAX, INT_MAX, INT_MIN}, INT_MIN);   // bit 31 alone
    check({0, 0, 0, -1}, -1);                     // all 32 bits set
    {                                             // stress at the stated limit: 3*10^4 elements
        mt19937 rng(137);
        vector<int> a;
        for (int i = 0; i < 9999; ++i) {
            int v = (int)rng() ;                  // full 32-bit range, negatives included
            a.insert(a.end(), {v, v, v});
        }
        a.push_back(424242);
        shuffle(a.begin(), a.end(), rng);
        assert(Solution().singleNumber(a) == 424242);
        assert(SolutionBits().singleNumber(a) == 424242);
    }
    puts("single-number-ii: ok");
}
#endif
