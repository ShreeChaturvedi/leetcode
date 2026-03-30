// last-stone-weight | LC 1046 | Easy | https://leetcode.com/problems/last-stone-weight/
// Approaches: 1) sort every turn O(n^2 log n)  2) max-heap O(n log n)  <- primary
//             3) counting sort over the value range, O(n + W) after the O(n) build
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: max-heap. Time O(n log n), Space O(n). PRIMARY.
// Each smash removes one stone permanently (x is always destroyed) and may push one back, so there
// are at most n - 1 rounds and 3 heap ops per round. The subtlety is that y - x can be 0, and
// pushing a 0 back would be wrong: a destroyed stone is gone, not a stone of weight 0. It would not
// change the final answer here (0 is never the max while any real stone is left, and the empty case
// already returns 0) but it breaks the "at most one stone left" invariant the problem states.
class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(), stones.end());  // heapify, O(n), not n pushes
        while (pq.size() > 1) {
            int y = pq.top(); pq.pop();
            int x = pq.top(); pq.pop();
            if (y != x) pq.push(y - x);
        }
        return pq.empty() ? 0 : pq.top();
    }
};

// ===== Approach 1: re-sort each turn. Time O(n^2 log n), Space O(1) extra. Kept for the derivation.
// The direct reading of the statement: find the two heaviest, smash, repeat. Sorting ascending puts
// them at the back, so the smash is two pop_backs and maybe one push_back. n <= 30 makes this
// perfectly fine in practice; the heap version exists because "repeatedly take the max of a
// changing multiset" is the heap's exact job description.
class SolutionSort {
public:
    int lastStoneWeight(vector<int> stones) {
        while (stones.size() > 1) {
            sort(stones.begin(), stones.end());
            int y = stones.back(); stones.pop_back();
            int x = stones.back(); stones.pop_back();
            if (y != x) stones.push_back(y - x);
        }
        return stones.empty() ? 0 : stones[0];
    }
};

// ===== Approach 3: counting sort. Time O(n + W) per pass, Space O(W) with W = 1001.
// Weights are bounded by 1000, so the multiset fits in a count array and "the two heaviest" is a
// downward scan. Included because it is the answer to "what if n were 10^6 instead of 30": the heap
// is O(n log n) but this is O(n + W), and W is fixed.
//
// The trap is assuming the smash result y - w can always be dropped back into cnt[y - w]. It cannot:
// the scan pointer w only moves down, so a result above w would be written into a bucket already
// passed and lost. y - w > w happens whenever the heavy stone is more than twice the next one,
// e.g. stones {1000,1,2,3}, where the first smash leaves 997 with the scan sitting at 3. But that
// case is easy: y - w > w means the result outweighs every stone still to come, so keep holding it
// instead of storing it. Only y - w <= w goes into a bucket, and that bucket is at or below w.
class SolutionCounting {
public:
    int lastStoneWeight(vector<int>& stones) {
        const int W = 1000;
        vector<int> cnt(W + 1, 0);
        for (int s : stones) cnt[s]++;
        int y = 0;                       // the pending heavy stone, 0 means "none in hand"
        for (int w = W; w >= 1; ) {
            if (cnt[w] == 0) { --w; continue; }
            cnt[w]--;
            if (y == 0) { y = w; continue; }
            // y >= w always: y came from a weight at or above the current scan position.
            int diff = y - w;
            if (diff > w) {
                y = diff;                // still the heaviest thing left, keep it in hand
            } else {
                y = 0;
                if (diff > 0) cnt[diff]++;   // at or below w, so the scan does not have to back up
            }
        }
        return y;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the sample
        vector<int> a{2,7,4,1,8,1};
        assert(Solution().lastStoneWeight(a) == 1);
        assert(SolutionSort().lastStoneWeight(a) == 1);
        vector<int> b = a; assert(SolutionCounting().lastStoneWeight(b) == 1);
    }
    {   // single stone: nothing to smash, the loop never runs
        vector<int> a{1};
        assert(Solution().lastStoneWeight(a) == 1);
        assert(SolutionSort().lastStoneWeight(a) == 1);
        vector<int> b = a; assert(SolutionCounting().lastStoneWeight(b) == 1);
    }
    {   // two equal stones annihilate: nothing left, return 0. Pushing y - x == 0 back would leave
        // a phantom stone in the heap.
        vector<int> a{3,3};
        assert(Solution().lastStoneWeight(a) == 0);
        assert(SolutionSort().lastStoneWeight(a) == 0);
        vector<int> b = a; assert(SolutionCounting().lastStoneWeight(b) == 0);
    }
    {   // all identical, even count: everything cancels
        vector<int> a(10, 7);
        assert(Solution().lastStoneWeight(a) == 0);
        vector<int> b = a; assert(SolutionCounting().lastStoneWeight(b) == 0);
    }
    {   // all identical, odd count: one survivor at full weight
        vector<int> a(9, 7);
        assert(Solution().lastStoneWeight(a) == 7);
        vector<int> b = a; assert(SolutionCounting().lastStoneWeight(b) == 7);
    }
    {   // one stone dwarfs the rest, so it survives every round and ends at 1000 - sum(others)
        vector<int> a{1000,1,2,3};
        assert(Solution().lastStoneWeight(a) == 994);
        assert(SolutionSort().lastStoneWeight(a) == 994);
        vector<int> b = a; assert(SolutionCounting().lastStoneWeight(b) == 994);
    }
    {   // boundary values at n = 30 (the stated max) and weight 1000 (also the max), alternating so
        // pairs cancel exactly
        vector<int> a;
        for (int i = 0; i < 15; i++) { a.push_back(1000); a.push_back(1000); }
        assert((int)a.size() == 30);
        assert(Solution().lastStoneWeight(a) == 0);
        vector<int> b = a; assert(SolutionCounting().lastStoneWeight(b) == 0);
    }
    {   // random cross-check: all three approaches must agree on every shape
        mt19937 rng(1046);
        for (int t = 0; t < 500; t++) {
            int n = 1 + (int)(rng() % 30);
            vector<int> a(n);
            for (int& v : a) v = 1 + (int)(rng() % 20);   // small range forces plenty of exact ties
            vector<int> b = a, c = a;
            int r = Solution().lastStoneWeight(a);
            assert(r == SolutionSort().lastStoneWeight(b));
            assert(r == SolutionCounting().lastStoneWeight(c));
        }
    }
    puts("last-stone-weight: ok");
}
#endif
