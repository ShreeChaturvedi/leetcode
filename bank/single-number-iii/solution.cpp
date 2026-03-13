// single-number-iii | LC 260 | Medium | https://leetcode.com/problems/single-number-iii/
// Exactly two values appear once, everything else twice. Find both in O(n) time and O(1) space.
// Approaches: 1) hash map of counts, O(n) space, violates the stated space bound
//             2) XOR everything, split the array on one differing bit, XOR each half  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: XOR + partition on the lowest set bit. Time O(n), Space O(1). PRIMARY.
// XOR of the whole array cancels every pair and leaves x = a ^ b, the two singletons combined.
// a != b, so x != 0, so x has at least one set bit, and at any set bit of x exactly one of a and b
// has a 1. Pick one such bit (the lowest is cheapest) and it splits the array in two: every pair
// lands wholly in one side because equal values agree on every bit, while a and b land on opposite
// sides. XOR each side and the pairs cancel again, leaving a and b.
// Any set bit works; the lowest is just x & -x.
//
// THE trap is that x & -x on a signed int is undefined behaviour when x == INT_MIN, because -INT_MIN
// overflows. nums[i] ranges over the full int32 range, so nums = {INT_MIN, 0} is a legal input and
// produces exactly x = INT_MIN. Do the negation in unsigned, where wraparound is defined, and mask
// in unsigned too.
class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {
        unsigned x = 0;
        for (int v : nums) x ^= (unsigned)v;
        unsigned low = x & (0u - x);             // lowest set bit; safe even when x == 0x80000000
        unsigned a = 0, b = 0;
        for (int v : nums) {
            if ((unsigned)v & low) a ^= (unsigned)v;
            else b ^= (unsigned)v;
        }
        return {(int)a, (int)b};
    }
};

// ===== Approach 1: hash map of counts. Time O(n), Space O(n). Kept for the derivation.
// Correct and obvious, but the problem explicitly demands constant extra space, so this is the
// version the bit trick exists to replace.
class SolutionHash {
public:
    vector<int> singleNumber(vector<int>& nums) {
        unordered_map<int, int> cnt;
        for (int v : nums) ++cnt[v];
        vector<int> out;
        for (auto& [v, c] : cnt) if (c == 1) out.push_back(v);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> sorted2(vector<int> v) { sort(v.begin(), v.end()); return v; }

int main() {
    {   // sample 1. Answer is order-insensitive, so sort both sides.
        vector<int> a{1, 2, 1, 3, 2, 5};
        assert((sorted2(Solution().singleNumber(a)) == vector<int>{3, 5}));
        assert((sorted2(SolutionHash().singleNumber(a)) == vector<int>{3, 5}));
    }
    {   // sample 2: negatives, and the minimum legal size n = 2
        vector<int> a{-1, 0};
        assert((sorted2(Solution().singleNumber(a)) == vector<int>{-1, 0}));
    }
    {   // sample 3
        vector<int> a{0, 1};
        assert((sorted2(Solution().singleNumber(a)) == vector<int>{0, 1}));
    }
    {   // the UB case: x = a ^ b comes out as INT_MIN, so -x overflows if the negation is signed.
        vector<int> a{INT_MIN, 0, 7, 7};
        assert((sorted2(Solution().singleNumber(a)) == vector<int>{INT_MIN, 0}));
        assert((sorted2(SolutionHash().singleNumber(a)) == vector<int>{INT_MIN, 0}));
    }
    {   // both extremes at once: x = -1, so the lowest set bit is bit 0
        vector<int> a{INT_MIN, INT_MAX, 4, 4, -3, -3};
        assert((sorted2(Solution().singleNumber(a)) == vector<int>{INT_MIN, INT_MAX}));
    }
    {   // the two singletons differ in exactly one bit, and it is the high bit
        vector<int> a{0, INT_MIN, 5, 5};
        assert((sorted2(Solution().singleNumber(a)) == vector<int>{INT_MIN, 0}));
    }
    {   // the two singletons differ in exactly one LOW bit, with lots of shared high bits
        vector<int> a{1024, 1025, -6, -6, 99, 99};
        assert((sorted2(Solution().singleNumber(a)) == vector<int>{1024, 1025}));
    }
    {   // stress at the stated limit: n = 3*10^4, so 14999 pairs plus two singletons, shuffled
        vector<int> a;
        for (int i = 1; i <= 14999; ++i) { a.push_back(i); a.push_back(i); }
        a.push_back(-123456789);
        a.push_back(987654321);
        assert((int)a.size() == 30000);
        mt19937 rng(1);
        shuffle(a.begin(), a.end(), rng);
        assert((sorted2(Solution().singleNumber(a)) == vector<int>{-123456789, 987654321}));
        assert((sorted2(SolutionHash().singleNumber(a)) == vector<int>{-123456789, 987654321}));
    }
    puts("single-number-iii: ok");
}
#endif
