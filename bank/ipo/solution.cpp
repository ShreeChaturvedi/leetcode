// ipo | LC 502 | Hard | https://leetcode.com/problems/ipo/
// Approaches: 1) sort by capital + max-heap of unlocked profits  <- primary
//             2) the same greedy with a min-heap on capital instead of a sort
//
// Greedy: capital never decreases (profits[i] >= 0), so the set of affordable projects only grows.
// At each of the k rounds, taking the most profitable currently-affordable project is safe -- any
// project it unlocks stays unlocked for every later round, so nothing is lost by taking the best
// one now. The two structures are just "unlock by capital" (sorted pointer or min-heap) and
// "take by profit" (max-heap).
//
// Two traps the samples happen to catch: re-checking affordability after every purchase (a single
// pass down profit-sorted projects returns 1 on sample 1, not 4), and honouring the "at most k"
// cap (taking everything affordable returns 6 on sample 1, not 4).
//
// Arithmetic: w <= 1e9 and sum(profits) <= 1e5 * 1e4 = 1e9, so a running total could reach 2e9 and
// overflow int in general. Here it cannot: profits are non-negative, so the running capital is
// non-decreasing and every intermediate value is <= the final answer, which the statement
// guarantees fits in a 32-bit signed integer. int is safe, but only for that reason.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort by capital, sweep a pointer, max-heap of profits. Time O(n log n + k log n),
// Space O(n). PRIMARY.
class Solution {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) { return capital[a] < capital[b]; });

        priority_queue<int> affordable;     // profits of everything already unlocked
        int i = 0;
        while (k--) {
            while (i < n && capital[order[i]] <= w) affordable.push(profits[order[i++]]);
            if (affordable.empty()) break;  // nothing affordable now, and w cannot grow any further
            w += affordable.top();
            affordable.pop();
        }
        return w;
    }
};

// ===== Approach 2: two heaps, no sort. Time O(n log n + k log n), Space O(n).
// A min-heap keyed on capital replaces the sorted order; useful when the projects arrive as a
// stream and cannot be sorted up front.
class SolutionTwoHeaps {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        int n = profits.size();
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> locked;  // (capital, profit)
        for (int i = 0; i < n; ++i) locked.push({capital[i], profits[i]});
        priority_queue<int> affordable;
        while (k--) {
            while (!locked.empty() && locked.top().first <= w) {
                affordable.push(locked.top().second);
                locked.pop();
            }
            if (affordable.empty()) break;
            w += affordable.top();
            affordable.pop();
        }
        return w;
    }
};

#ifndef LEETCODE_SUBMIT
static int run(int k, int w, vector<int> p, vector<int> c) {
    int a = Solution().findMaximizedCapital(k, w, p, c);
    int b = SolutionTwoHeaps().findMaximizedCapital(k, w, p, c);
    assert(a == b);
    return a;
}

int main() {
    // Sample 1: k = 2 of 3 projects, so the cap matters and the unlock order matters.
    assert(run(2, 0, {1,2,3}, {0,1,1}) == 4);
    // Sample 2: k >= n, take everything reachable.
    assert(run(3, 0, {1,2,3}, {0,1,2}) == 6);

    // Nothing affordable at all: the answer is the starting capital untouched, and the loop must
    // break instead of spinning k times.
    assert(run(100000, 0, {5,5,5}, {1,2,3}) == 0);
    // Exactly one affordable and it unlocks nothing further.
    assert(run(5, 1, {2,100}, {1,50}) == 3);

    // Single project, k = 1, zero profit: capital is unchanged but the code must not misfire.
    assert(run(1, 7, {0}, {0}) == 7);
    // k larger than n with a chain: each project pays for the next.
    { int n = 1000; vector<int> p(n, 1), c(n); iota(c.begin(), c.end(), 0);
      assert(run(n + 500, 0, p, c) == n); }

    // The greedy must re-evaluate after every purchase: here the cheap project is the only way in,
    // and only afterwards does the fat one become affordable.
    assert(run(2, 0, {1,10000}, {0,1}) == 10001);
    // ... and with k = 1 it must settle for the cheap one.
    assert(run(1, 0, {1,10000}, {0,1}) == 1);

    // Ties on capital, and duplicate profits.
    assert(run(3, 2, {4,4,4,4}, {2,2,2,2}) == 14);

    // n at the stated limit. All capital 0, so the answer is w plus the k largest profits.
    { int n = 100000, k = 40000;
      mt19937 rng(20260727);
      vector<int> p(n), c(n, 0);
      for (int& x : p) x = (int)(rng() % 10001);
      vector<int> sorted = p;
      sort(sorted.rbegin(), sorted.rend());
      long long want = 0;
      for (int i = 0; i < k; ++i) want += sorted[i];
      assert(want <= INT_MAX);
      assert(run(k, 0, p, c) == (int)want); }

    // Capital spread over the full 1e9 range with w = 1e9 so most are affordable at once, checked
    // against the O(n*k) "scan for the best affordable" reference. n is 2000 here because that
    // reference is quadratic; the size limit is exercised by the case above.
    { int n = 2000, k = 2000;
      mt19937 rng(4242);
      vector<int> p(n), c(n);
      for (int i = 0; i < n; ++i) { p[i] = (int)(rng() % 5001); c[i] = (int)(rng() % 1000000001u); }
      long long want = 1000000000LL;
      // reference: repeatedly take the best affordable, computed the slow but obvious way
      { vector<char> used(n, 0); long long w = 1000000000LL;
        for (int t = 0; t < k; ++t) {
            int best = -1;
            for (int i = 0; i < n; ++i)
                if (!used[i] && c[i] <= w && (best < 0 || p[i] > p[best])) best = i;
            if (best < 0) break;
            used[best] = 1; w += p[best];
        }
        want = w; }
      assert(want <= INT_MAX);
      assert(run(k, 1000000000, p, c) == (int)want); }

    puts("ipo: ok");
}
#endif
