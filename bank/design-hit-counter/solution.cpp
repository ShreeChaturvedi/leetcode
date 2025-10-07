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

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the example sequence from the statement, both implementations, step for step
        HitCounter c;
        HitCounterQueue q;
        c.hit(1);   q.hit(1);
        c.hit(2);   q.hit(2);
        c.hit(3);   q.hit(3);
        assert(c.getHits(4) == 3 && q.getHits(4) == 3);
        c.hit(300); q.hit(300);
        assert(c.getHits(300) == 4 && q.getHits(300) == 4);   // 1,2,3 are all still within 300 seconds
        assert(c.getHits(301) == 3 && q.getHits(301) == 3);   // the hit at 1 falls out: 301 - 1 == 300
    }
    {   // window edges: a hit at t counts through t+299 and drops at t+300
        HitCounter c;
        c.hit(1);
        assert(c.getHits(300) == 1);
        assert(c.getHits(301) == 0);
    }
    {   // several hits in the same second collapse into one slot
        HitCounter c;
        for (int i = 0; i < 50; ++i) c.hit(7);
        assert(c.getHits(7) == 50);
        assert(c.getHits(306) == 50);
        assert(c.getHits(307) == 0);
    }
    {   // slot recycling: 5 and 305 land on the same index mod 300. By the time 305 arrives the hit at 5
        // is exactly out of the window (305 - 5 == 300), so overwriting the slot loses nothing.
        HitCounter c;
        HitCounterQueue q;
        c.hit(5);   q.hit(5);
        c.hit(305); q.hit(305);
        assert(c.getHits(305) == 1 && q.getHits(305) == 1);
        assert(c.getHits(604) == 1 && q.getHits(604) == 1);
        assert(c.getHits(605) == 0 && q.getHits(605) == 0);
    }
    {   // the near miss: 5 and 304 are different slots and both sit inside the window at 304
        HitCounter c;
        HitCounterQueue q;
        c.hit(5);   q.hit(5);
        c.hit(304); q.hit(304);
        assert(c.getHits(304) == 2 && q.getHits(304) == 2);
        assert(c.getHits(305) == 1 && q.getHits(305) == 1);   // 305 - 5 == 300, the older hit drops
    }
    {   // no hits at all, and a query far in the future
        HitCounter c;
        assert(c.getHits(1) == 0);
        assert(c.getHits(2000000000) == 0);
    }
    {   // timestamps at the stated maximum, where t % 300 wraps and int arithmetic could overflow
        HitCounter c;
        HitCounterQueue q;
        c.hit(2000000000); q.hit(2000000000);
        assert(c.getHits(2000000000) == 1 && q.getHits(2000000000) == 1);
        assert(c.getHits(2000000299) == 1 && q.getHits(2000000299) == 1);
        assert(c.getHits(2000000300) == 0 && q.getHits(2000000300) == 0);
    }
    {   // randomized stream, chronological, cross-checked against the queue version
        mt19937 rng(362362);
        HitCounter c;
        HitCounterQueue q;
        int t = 1;
        for (int op = 0; op < 5000; ++op) {
            t += rng() % 7;
            if (rng() % 2) { c.hit(t); q.hit(t); }
            else assert(c.getHits(t) == q.getHits(t));
        }
    }
    puts("design-hit-counter: ok");
}
#endif
