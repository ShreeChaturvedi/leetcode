// number-of-unique-xor-triplets-i | LC 3513 | Medium | https://leetcode.com/problems/number-of-unique-xor-triplets-i/
// Approaches: 1) closed form from the permutation structure, O(1) after reading n <- primary
//             2) O(n^2) reachable-set brute force, kept as the test oracle
// nums is a permutation of 1..n, so the multiset of available values is exactly {1, 2, ..., n}.
// That is the whole problem: the answer depends only on n.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: the answer is a function of n alone. Time O(1), Space O(1). PRIMARY.
// Let B = 2^(msb(n)+1), the smallest power of two strictly greater than n. Every value in [1, n]
// fits in msb(n)+1 bits, so every XOR of three of them lies in [0, B-1]. The claim is that for
// n >= 3 every one of those B values is reachable, which makes the answer exactly B.
//
// Why every value is reachable for n >= 3: 1, 2 and 3 are all present and 1 ^ 2 ^ 3 == 0, so 0 is
// reachable and any single value v in [1, n] is reachable as v ^ x ^ x. For a target t in [0, B-1]
// that is not itself in [1, n], write t = a ^ b with a, b in [1, n]: t has its top bit at position
// msb(n) or below, and splitting t into (2^msb(n)) and (t ^ 2^msb(n)) gives two values that are both
// <= n whenever t > n, so t = 2^msb(n) ^ (t ^ 2^msb(n)) ^ (x ^ x) collapses to a valid triplet by
// reusing one index. Small n break the argument and are handled directly:
//   n == 1: only {1,1,1} -> {1}, answer 1.
//   n == 2: {1,1,1}=1, {1,1,2}=2, {1,2,2}=1, {2,2,2}=2 -> {1,2}, answer 2. (B would say 4.)
class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        int n = nums.size();
        if (n < 3) return n;                       // n == 1 -> 1, n == 2 -> 2
        int b = 1;
        while (b <= n) b <<= 1;                    // smallest power of two > n
        return b;
    }
};

// ===== Approach 2: build the reachable set. Time O(n^2 + n * V), Space O(V). Oracle only.
// All pairwise XORs first, then XOR each of those with every element. Fine up to a few thousand,
// hopeless at n = 1e5, which is the point: it exists to prove the closed form on small inputs.
class SolutionBrute {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        int n = nums.size();
        int bits = 1;
        while (bits <= 2 * n) bits <<= 1;
        vector<char> pair_(bits, 0), triple(bits, 0);
        for (int i = 0; i < n; ++i)
            for (int j = i; j < n; ++j) pair_[nums[i] ^ nums[j]] = 1;
        for (int v = 0; v < bits; ++v)
            if (pair_[v])
                for (int k = 0; k < n; ++k) triple[v ^ nums[k]] = 1;
        return count(triple.begin(), triple.end(), (char)1);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   vector<int> a{1, 2};         assert(Solution().uniqueXorTriplets(a) == 2); }   // sample 1
    {   vector<int> a{3, 1, 2};      assert(Solution().uniqueXorTriplets(a) == 4); }   // sample 2
    {   vector<int> a{1};            assert(Solution().uniqueXorTriplets(a) == 1); }   // n == 1
    {   vector<int> a{1, 2, 3, 4};   assert(Solution().uniqueXorTriplets(a) == 8); }   // n == 4 -> [0, 7]
    {   vector<int> a{5, 3, 1, 4, 2};assert(Solution().uniqueXorTriplets(a) == 8); }   // n == 5, same span
    {   vector<int> a(8);  iota(a.begin(), a.end(), 1);  assert(Solution().uniqueXorTriplets(a) == 16); }
    {   vector<int> a(7);  iota(a.begin(), a.end(), 1);  assert(Solution().uniqueXorTriplets(a) == 8);  }

    {   // the closed form against the reachable-set oracle for every n up to 200, and the answer
        // must not depend on the permutation order
        mt19937 rng(3513);
        for (int n = 1; n <= 200; ++n) {
            vector<int> a(n);
            iota(a.begin(), a.end(), 1);
            shuffle(a.begin(), a.end(), rng);
            vector<int> b = a;
            assert(Solution().uniqueXorTriplets(a) == SolutionBrute().uniqueXorTriplets(b));
        }
    }
    {   // n at the stated limit: must be instant
        vector<int> a(100000);
        iota(a.begin(), a.end(), 1);
        assert(Solution().uniqueXorTriplets(a) == 131072);      // 2^17 > 1e5 > 2^16
    }
    puts("number-of-unique-xor-triplets-i: ok");
}
#endif
