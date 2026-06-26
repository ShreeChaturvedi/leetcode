// number-of-unique-xor-triplets-ii | LC 3514 | Medium
// https://leetcode.com/problems/number-of-unique-xor-triplets-ii/
// Approaches: 1) reachable pair-XOR set, then one more XOR pass, O(d^2 + B*d) <- primary
//             2) literal O(n^3) enumeration, kept as the oracle
// This is the SAME statement as part I (LC 3513) with one constraint removed, and the removal is the
// entire problem. In part I nums is a permutation of 1..n, so the available multiset is exactly
// {1..n} and the answer collapses to a closed form: the smallest power of two greater than n. Here
// nums is arbitrary (duplicates allowed, values need not cover a range), so no closed form exists and
// the reachable set has to be built. Part I's formula gives 8 on sample 2 against a true answer of
// 4 (it happens to tie on sample 1), which is asserted below.
//
// What makes it tractable is the small VALUE bound rather than the small n: 1 <= nums[i] <= 1500 and
// 1500 < 2048, so every element fits in 11 bits and every XOR of three of them lies in [0, 2047].
// Call B = 2048. Then:
//   - i <= j <= k only asks for MULTISETS of three indices, because XOR is commutative. Any unordered
//     choice of three indices with repetition sorts into a valid (i, j, k), so the constraint is not
//     a constraint at all; it is just saying "repeats allowed".
//   - i == j is therefore legal, which puts 0 in the pair set, which in turn makes every single
//     element value v reachable as v ^ x ^ x. Dropping i == j is the natural misreading and it breaks
//     n == 1 (answer 0 instead of 1) even though both samples survive it.
// Dedupe first: only distinct VALUES matter, and there are at most 1500 of them, so the pair pass is
// at most 1500^2 = 2.25e6 and the triple pass at most 2048 * 1500 = 3.1e6.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: pair set then triple set over an 11-bit universe. Time O(d^2 + B*d), Space O(B).
// PRIMARY.
class Solution {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        const int B = 2048;                              // 2^11 > 1500 >= every nums[i]
        vector<int> vals(nums.begin(), nums.end());
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        vector<char> pairSeen(B, 0);
        pairSeen[0] = 1;                                 // i == j is allowed, so 0 is always a pair
        for (size_t i = 0; i < vals.size(); ++i)
            for (size_t j = i + 1; j < vals.size(); ++j) pairSeen[vals[i] ^ vals[j]] = 1;

        vector<char> tripleSeen(B, 0);
        for (int p = 0; p < B; ++p)
            if (pairSeen[p])
                for (int v : vals) tripleSeen[p ^ v] = 1;

        return (int)count(tripleSeen.begin(), tripleSeen.end(), (char)1);
    }
};

// ===== Approach 2: enumerate every multiset. Time O(n^3), Space O(B). Oracle only.
// The definition, written out. At n = 1500 that is 5.6e8 triples with a set write on each, which is
// what approach 1 exists to avoid, but it is the ground truth on small inputs.
class SolutionBrute {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        vector<char> seen(4096, 0);
        int n = (int)nums.size();
        for (int i = 0; i < n; ++i)
            for (int j = i; j < n; ++j)
                for (int k = j; k < n; ++k) seen[nums[i] ^ nums[j] ^ nums[k]] = 1;
        return (int)count(seen.begin(), seen.end(), (char)1);
    }
};

// ===== WRONG on purpose: part I's closed form, applied where nums is not a permutation.
// Kept because reaching for it is the obvious move once you have solved 3513, and because both of
// this problem's samples already separate it, which the asserts below record.
class SolutionWrongClosedForm {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        int n = (int)nums.size();
        if (n < 3) return n;
        int b = 1;
        while (b <= n) b <<= 1;
        return b;
    }
};

// ===== WRONG on purpose: pair set built from i < j only, so 0 is missing unless nums has a duplicate.
// Both samples survive it. The separator is any single-element array: {v, v, v} = v is the only
// triplet, answer 1, but with no pair at all the reachable set is empty and it answers 0.
class SolutionWrongStrictPairs {
public:
    int uniqueXorTriplets(vector<int>& nums) {
        const int B = 2048;
        vector<int> vals(nums.begin(), nums.end());
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        vector<char> pairSeen(B, 0), tripleSeen(B, 0);
        for (size_t i = 0; i < vals.size(); ++i)
            for (size_t j = i + 1; j < vals.size(); ++j) pairSeen[vals[i] ^ vals[j]] = 1;
        for (int p = 0; p < B; ++p)
            if (pairSeen[p])
                for (int v : vals) tripleSeen[p ^ v] = 1;
        return (int)count(tripleSeen.begin(), tripleSeen.end(), (char)1);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution sol;
    SolutionBrute brute;

    {   vector<int> a{1, 3};          assert(sol.uniqueXorTriplets(a) == 2); }   // sample 1
    {   vector<int> a{6, 7, 8, 9};    assert(sol.uniqueXorTriplets(a) == 4); }   // sample 2
    {   vector<int> a{1, 3};          assert(brute.uniqueXorTriplets(a) == 2); }
    {   vector<int> a{6, 7, 8, 9};    assert(brute.uniqueXorTriplets(a) == 4); }

    // n == 1: the only triplet is (0,0,0), value nums[0].
    {   vector<int> a{1};             assert(sol.uniqueXorTriplets(a) == 1); }
    {   vector<int> a{1500};          assert(sol.uniqueXorTriplets(a) == 1); }
    // All elements equal: the reachable values are {v, v^v^v} = {v}, so still 1.
    {   vector<int> a(20, 7);         assert(sol.uniqueXorTriplets(a) == 1); }
    // Two distinct values: {a, b} gives {a, b} exactly, as sample 1 shows in miniature.
    {   vector<int> a{4, 4, 9, 9};    assert(sol.uniqueXorTriplets(a) == 2); }

    // Part I's closed form is separated by both official samples, no extra input needed.
    {
        SolutionWrongClosedForm bad;
        vector<int> a{1, 3};
        assert(bad.uniqueXorTriplets(a) == 2 && sol.uniqueXorTriplets(a) == 2);   // sample 1 ties
        vector<int> b{6, 7, 8, 9};
        assert(bad.uniqueXorTriplets(b) == 8 && sol.uniqueXorTriplets(b) == 4);   // sample 2 splits
    }
    // Dropping i == j survives both samples, so it needs a constructed separator: n == 1.
    {
        SolutionWrongStrictPairs bad;
        vector<int> s1{1, 3}, s2{6, 7, 8, 9};
        assert(bad.uniqueXorTriplets(s1) == 2);                                   // sample 1 passes
        assert(bad.uniqueXorTriplets(s2) == 4);                                   // sample 2 passes
        vector<int> sep{5};
        assert(sol.uniqueXorTriplets(sep) == 1 && bad.uniqueXorTriplets(sep) == 0);
    }

    // Values that XOR above the input maximum: {6,7,8,9} reaches only {6,7,8,9}, but {1,2,4} reaches
    // 7, which is larger than any element. Sizing arrays by max(nums) instead of the next power of
    // two is the bug this pins.
    {   vector<int> a{1, 2, 4};       assert(sol.uniqueXorTriplets(a) == 4); }    // {1,2,4,7}
    {   vector<int> a{1024, 1500};    assert(sol.uniqueXorTriplets(a) == 2); }

    // Randomized against the O(n^3) oracle: small n, small alphabet (so duplicates are common), plus
    // values pushed to the 1500 ceiling.
    {
        mt19937 rng(3514);
        for (int trial = 0; trial < 600; ++trial) {
            int n = 1 + (int)(rng() % 14);
            int hi = (int)(1 + rng() % 40);
            vector<int> a(n);
            for (int &x : a) x = 1 + (int)(rng() % hi);
            vector<int> b = a;
            assert(sol.uniqueXorTriplets(a) == brute.uniqueXorTriplets(b));
        }
        for (int trial = 0; trial < 200; ++trial) {
            int n = 1 + (int)(rng() % 10);
            vector<int> a(n);
            for (int &x : a) x = 1 + (int)(rng() % 1500);
            vector<int> b = a;
            assert(sol.uniqueXorTriplets(a) == brute.uniqueXorTriplets(b));
        }
    }

    // A dense prefix 1..n behaves like part I, so the closed form and the general algorithm agree
    // there. This is the check that approach 1 generalizes rather than contradicts 3513.
    {
        for (int n = 3; n <= 150; ++n) {
            vector<int> a(n);
            iota(a.begin(), a.end(), 1);
            int b = 1;
            while (b <= n) b <<= 1;
            assert(sol.uniqueXorTriplets(a) == b);
        }
    }

    // n and the values both at the stated limit: 1500 elements drawn from 1..1500. The answer must
    // be 2048 (everything in [0, 2047] is reachable) and it must run instantly.
    {
        vector<int> a(1500);
        iota(a.begin(), a.end(), 1);
        assert(sol.uniqueXorTriplets(a) == 2048);
    }
    // 1500 elements that are all the same value: worst case for a solution that forgets to dedupe.
    {
        vector<int> a(1500, 1234);
        assert(sol.uniqueXorTriplets(a) == 1);
    }
    // 1500 elements over a narrow band, so dedupe leaves many distinct values but not a full range.
    {
        vector<int> a(1500);
        for (int i = 0; i < 1500; ++i) a[i] = 1024 + (i % 400);
        int got = sol.uniqueXorTriplets(a);
        assert(got > 0 && got <= 2048);
        vector<int> small(a.begin(), a.begin() + 12);
        vector<int> copy_ = small;
        assert(sol.uniqueXorTriplets(small) == brute.uniqueXorTriplets(copy_));
    }

    puts("number-of-unique-xor-triplets-ii: ok");
}
#endif
