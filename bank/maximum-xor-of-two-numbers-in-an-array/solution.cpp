// maximum-xor-of-two-numbers-in-an-array | LC 421 | Medium |
// https://leetcode.com/problems/maximum-xor-of-two-numbers-in-an-array/
// Approaches: 1) binary trie, walk each number against the opposite bit O(31n)  <- primary
//             2) greedy prefix set, build the answer one bit at a time O(31n)
//             3) brute force over every pair O(n^2), kept as the test oracle
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// Bit width: nums[i] <= 2^31 - 1, so the highest set bit is bit 30 and the numbers are 31 bits
// wide, not 32. Iterating bits 31 or 63 downward is harmless but wasteful; iterating 30 downward is
// exactly right. Every XOR of two values in [0, 2^31 - 1] stays in [0, 2^31 - 1], so the int return
// type never overflows and no unsigned juggling is needed.
static constexpr int HIGH_BIT = 30;

// ===== Approach 1: binary trie of the 31-bit patterns. Time O(31n), Space O(31n). PRIMARY.
// Insert every number as a root-to-leaf path of bits, most significant first. Then for each number
// walk the trie taking the OPPOSITE bit whenever that child exists, since a differing bit at
// position b is worth 2^b, more than every lower bit combined. The greedy is safe for that reason.
// Pairing a number with itself yields 0, which is a legal answer (i <= j), so a single-element
// array correctly returns 0.
// Node budget: at most 31n + 1 nodes for n = 2e5, so the arena is sized rather than grown one
// push_back at a time.
class Solution {
public:
    int findMaximumXOR(vector<int>& nums) {
        int n = nums.size();
        vector<array<int, 2>> trie;
        trie.reserve((size_t)n * (HIGH_BIT + 1) + 1);
        trie.push_back({-1, -1});                       // node 0 is the root
        for (int x : nums) {
            int cur = 0;
            for (int b = HIGH_BIT; b >= 0; --b) {
                int bit = (x >> b) & 1;
                if (trie[cur][bit] == -1) {
                    trie.push_back({-1, -1});
                    trie[cur][bit] = (int)trie.size() - 1;
                }
                cur = trie[cur][bit];
            }
        }
        int best = 0;
        for (int x : nums) {
            int cur = 0, acc = 0;
            for (int b = HIGH_BIT; b >= 0; --b) {
                int bit = (x >> b) & 1;
                int want = bit ^ 1;                     // the bit that would make this position 1
                if (trie[cur][want] != -1) { acc |= 1 << b; cur = trie[cur][want]; }
                else                        cur = trie[cur][bit];   // forced, must exist
            }
            best = max(best, acc);
        }
        return best;
    }
};

// ===== Approach 2: greedy prefix set. Time O(31n), Space O(n).
// Build the answer from the top bit down. Suppose the best answer's top bits are `best` so far;
// try to also set bit b. If some pair of prefixes p, q (both masked to the bits down to b) satisfy
// p ^ q == candidate, then that candidate is achievable, and p ^ q == candidate is the same as
// q == p ^ candidate, so one hash set lookup per element settles it. Uses O(n) memory instead of
// the trie's O(31n), at the cost of rebuilding the set 31 times.
class SolutionPrefixSet {
public:
    int findMaximumXOR(vector<int>& nums) {
        int best = 0, mask = 0;
        unordered_set<int> prefixes;
        prefixes.reserve(nums.size() * 2);
        for (int b = HIGH_BIT; b >= 0; --b) {
            mask |= 1 << b;
            prefixes.clear();
            for (int x : nums) prefixes.insert(x & mask);
            int candidate = best | (1 << b);
            for (int p : prefixes)
                if (prefixes.count(p ^ candidate)) { best = candidate; break; }
        }
        return best;
    }
};

// ===== Approach 3: every pair. Time O(n^2), Space O(1). Test oracle only.
// 2e5 elements means 2e10 pairs, so this is not a submission; it is the definition of the answer
// and it shares nothing with the other two, which makes it a real cross-check.
class SolutionBrute {
public:
    int findMaximumXOR(vector<int>& nums) {
        int best = 0;
        for (size_t i = 0; i < nums.size(); ++i)
            for (size_t j = i; j < nums.size(); ++j)
                best = max(best, nums[i] ^ nums[j]);
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().findMaximumXOR(nums) == want);
    assert(SolutionPrefixSet().findMaximumXOR(nums) == want);
    assert(SolutionBrute().findMaximumXOR(nums) == want);
}

int main() {
    check({3, 10, 5, 25, 2, 8}, 28);                        // sample 1: 5 ^ 25
    check({14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70}, 127);   // sample 2
    check({0}, 0);                                          // n = 1, only the i == j pair
    check({2147483647}, 0);                                 // n = 1 at the top of the value range
    check({8, 8, 8, 8}, 0);                                 // all equal, duplicates allowed
    check({0, 2147483647}, 2147483647);                     // the largest possible answer, bit 30 set
    check({0, 0}, 0);                                       // the smallest value twice
    check({1, 2, 3, 4, 5, 6, 7}, 7);                        // 1 ^ 6 == 7
    check({2147483647, 2147483646}, 1);                     // adjacent top-range values differ in bit 0
    check({1073741824, 1073741823}, 2147483647);            // 2^30 ^ (2^30 - 1), all 31 bits
    {   // randomized cross-check of both fast solutions against the pairwise definition
        mt19937 rng(421);
        for (int trial = 0; trial < 300; ++trial) {
            int n = 1 + (int)(rng() % 40);
            vector<int> a(n);
            int cap = trial % 3 == 0 ? 16 : (trial % 3 == 1 ? 1024 : 0);  // clustered and wide runs
            for (int& x : a) x = cap ? (int)(rng() % cap) : (int)(rng() & 0x7fffffff);
            int want = SolutionBrute().findMaximumXOR(a);
            assert(Solution().findMaximumXOR(a) == want);
            assert(SolutionPrefixSet().findMaximumXOR(a) == want);
        }
    }
    {   // n at the stated 2e5 limit. Values are random 31-bit, plus a planted pair whose XOR is
        // INT_MAX, so the expected answer is known without running the O(n^2) oracle.
        mt19937 rng(9421);
        vector<int> big(200000);
        for (int& x : big) x = (int)(rng() & 0x7fffffff);
        big[12345] = 0;
        big[199999] = 2147483647;
        assert(Solution().findMaximumXOR(big) == 2147483647);
        assert(SolutionPrefixSet().findMaximumXOR(big) == 2147483647);
    }
    {   // 2e5 identical values: the trie degenerates to one path, answer 0
        vector<int> same(200000, 123456789);
        assert(Solution().findMaximumXOR(same) == 0);
        assert(SolutionPrefixSet().findMaximumXOR(same) == 0);
    }
    puts("maximum-xor-of-two-numbers-in-an-array: ok");
}
#endif
