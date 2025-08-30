// design-hit-counter | LC 362 | Medium | https://leetcode.com/problems/design-hit-counter/
// PREMIUM: the LeetCode page is subscriber-only and returned 403. Statement and the example operation
// sequence below were reconstructed from mirrors (leetcode.ca/all/362.html, neetcode.io, algo.monster),
// which agree on all of it. Signature: HitCounter(), void hit(int), int getHits(int).
//
// Count hits in the past 5 minutes (300 seconds). Timestamps are seconds and arrive in non-decreasing
// order. "Past 300 seconds" at time t is the window (t-300, t], i.e. a hit at s counts iff t - s < 300.
// A hit at 300 still counts at getHits(300+299) = 599 but not at 600.
// Constraints: 1 <= timestamp <= 2*10^9, calls are chronological, at most 300 calls to hit and getHits.
//
// Approaches: 1) queue of raw timestamps, O(1) hit amortized  2) 300-slot circular buffer <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: circular buffer of 300 (second, count) slots. hit O(1), getHits O(300). Space O(1). PRIMARY.
// Slot i owns every timestamp congruent to i mod 300. Only one such second can be inside the window at
// a time, so a slot whose stored second is stale is simply overwritten with a fresh count of 1. This is
// the answer to the stated follow-up ("what if hits per second are very large"): memory stops depending
// on the hit rate, since a whole second collapses to one integer.
class HitCounter {
public:
    HitCounter() : second(300, 0), count(300, 0) {}

    void hit(int timestamp) {
        int i = timestamp % 300;
        if (second[i] != timestamp) { second[i] = timestamp; count[i] = 1; }   // stale slot, recycle it
        else ++count[i];
    }

    int getHits(int timestamp) {
        int total = 0;
        for (int i = 0; i < 300; ++i)
            if (timestamp - second[i] < 300) total += count[i];                // stale slots hold count 0
        return total;
    }

private:
    vector<int> second, count;                            // second[i] = which second slot i holds
};

// ===== Approach 1: FIFO queue of timestamps. hit O(1), getHits O(evicted) amortized, Space O(hits in window).
// Obvious and correct, but memory grows with the hit rate, which is exactly what the follow-up attacks.
class HitCounterQueue {
public:
    void hit(int timestamp) { q.push(timestamp); }

    int getHits(int timestamp) {
        while (!q.empty() && timestamp - q.front() >= 300) q.pop();
        return q.size();
    }

private:
    queue<int> q;
};
