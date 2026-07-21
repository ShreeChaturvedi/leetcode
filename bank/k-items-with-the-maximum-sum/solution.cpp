// k-items-with-the-maximum-sum | LC 2600 | Easy | https://leetcode.com/problems/k-items-with-the-maximum-sum/
// Approaches: 1) greedy through the three buckets in value order, O(1)  <- primary
//             2) min(k, numOnes), the wrong one that passes both samples
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: drain the buckets 1, then 0, then -1. Time O(1), Space O(1). PRIMARY.
// Every item is worth 1, 0, or -1 and they are interchangeable within a bucket, so the best k
// items are just the k largest: all the 1s you can, then 0s to pad, then -1s only when forced.
// Three things to get right:
//   * Clamp each take. numOnes can exceed k (sample 1, k = 2 < 3 ones), in which case nothing
//     else is touched.
//   * The zeros contribute nothing to the sum but they absorb the leftover count, which is the
//     only reason they matter. Sample 2 is exactly that: 3 ones plus 1 zero, not 3 ones plus a -1.
//   * The leftover after ones and zeros is forced onto -1s and subtracts. The answer goes
//     negative when the bag is mostly -1s, so it is not a max(0, ...) quantity. With
//     numOnes = numZeros = 0 the answer is -k.
// The constraint k <= numOnes + numZeros + numNegOnes guarantees rem <= numNegOnes at the end, so
// there is no "not enough items" case to handle.
class Solution {
public:
    int kItemsWithMaximumSum(int numOnes, int numZeros, int numNegOnes, int k) {
        int ones = min(k, numOnes);
        int rem = k - ones;
        int zeros = min(rem, numZeros);
        rem -= zeros;
        return ones - rem;               // rem is what must come from the -1 bucket
    }
};

// ===== WRONG: take as many 1s as k allows and stop. Kept because it passes both official samples:
// numNegOnes is 0 in each of them, and k never exceeds numOnes + numZeros there, so the forced -1s
// never appear. It breaks the moment the ones and zeros run out, e.g. a bag of nothing but -1s.
class SolutionWrong {
public:
    int kItemsWithMaximumSum(int numOnes, int numZeros, int numNegOnes, int k) {
        return min(k, numOnes);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().kItemsWithMaximumSum(3, 2, 0, 2) == 2);
    assert(Solution().kItemsWithMaximumSum(3, 2, 0, 4) == 3);

    // the separating case for SolutionWrong: only -1s in the bag, so the answer is negative
    assert(Solution().kItemsWithMaximumSum(0, 0, 3, 3) == -3);
    assert(SolutionWrong().kItemsWithMaximumSum(0, 0, 3, 3) == 0);
    // and it does pass both samples, which is why the case above is needed
    assert(SolutionWrong().kItemsWithMaximumSum(3, 2, 0, 2) == 2);
    assert(SolutionWrong().kItemsWithMaximumSum(3, 2, 0, 4) == 3);

    // k = 0: pick nothing, sum 0, whatever the bag holds
    assert(Solution().kItemsWithMaximumSum(0, 0, 0, 0) == 0);
    assert(Solution().kItemsWithMaximumSum(50, 50, 50, 0) == 0);
    // k exactly the number of ones: the boundary where the zeros start mattering
    assert(Solution().kItemsWithMaximumSum(5, 3, 2, 5) == 5);
    // one past it: a zero, not a -1
    assert(Solution().kItemsWithMaximumSum(5, 3, 2, 6) == 5);
    // k exactly ones + zeros: the last point before the sum starts dropping
    assert(Solution().kItemsWithMaximumSum(5, 3, 2, 8) == 5);
    // one past that: the first forced -1
    assert(Solution().kItemsWithMaximumSum(5, 3, 2, 9) == 4);
    // k = everything: sum is numOnes - numNegOnes
    assert(Solution().kItemsWithMaximumSum(5, 3, 2, 10) == 3);
    assert(Solution().kItemsWithMaximumSum(2, 3, 7, 12) == -5);
    // no zeros to cushion, so the drop starts immediately after the ones
    assert(Solution().kItemsWithMaximumSum(3, 0, 4, 5) == 1);
    // only zeros
    assert(Solution().kItemsWithMaximumSum(0, 6, 0, 4) == 0);
    // zeros absorb the whole leftover, -1s stay untouched
    assert(Solution().kItemsWithMaximumSum(1, 50, 50, 20) == 1);
    // all three counts at the stated limit of 50
    assert(Solution().kItemsWithMaximumSum(50, 50, 50, 150) == 0);
    assert(Solution().kItemsWithMaximumSum(50, 50, 50, 101) == 49);
    assert(Solution().kItemsWithMaximumSum(50, 50, 50, 50) == 50);

    // exhaustive cross-check against picking the k largest items from the explicit multiset
    for (int a = 0; a <= 12; ++a)
      for (int b = 0; b <= 12; ++b)
        for (int c = 0; c <= 12; ++c) {
            vector<int> bag;
            bag.insert(bag.end(), a, 1);
            bag.insert(bag.end(), b, 0);
            bag.insert(bag.end(), c, -1);
            sort(bag.rbegin(), bag.rend());
            int run = 0;
            for (int k = 0; k <= a + b + c; ++k) {
                assert(Solution().kItemsWithMaximumSum(a, b, c, k) == run);
                if (k < (int)bag.size()) run += bag[k];
            }
        }

    puts("k-items-with-the-maximum-sum: ok");
}
#endif
