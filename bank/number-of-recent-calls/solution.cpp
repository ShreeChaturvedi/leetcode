// number-of-recent-calls | LC 933 | Easy | https://leetcode.com/problems/number-of-recent-calls/
// Approaches: 1) queue, pop from the front while stale O(1) amortized  <- primary
//             2) growing vector + a left index that only moves right, O(1) amortized, no dequeue
//             3) vector + binary search for t - 3000, O(log n) per ping
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: queue. Time O(1) amortized per ping, Space O(window). PRIMARY.
// The guarantee that t strictly increases is what makes this a queue problem and not a range-count
// problem: pings arrive in sorted order, so the answer is always a contiguous suffix of the history.
// Every ping evicts the pings that fell out of [t - 3000, t] from the front, and they can never
// come back, so each timestamp is pushed once and popped once. The answer is then just the size.
//
// The comparison must be `front() < t - 3000`, strictly. The range is INCLUSIVE at both ends, so a
// ping at exactly t - 3000 still counts: ping(3001) after 1 returns 3, not 2, and that is the one
// line of the sample that distinguishes the two.
//
// t goes up to 1e9, so t - 3000 cannot overflow int (it stays well inside), but note that writing
// the same test as `front() + 3000 < t` is what a habit of avoiding subtraction gives you, and that
// form is the one that would overflow if the bound were near INT_MAX. Subtract, do not add.
class RecentCounter {
public:
    RecentCounter() {}

    int ping(int t) {
        q.push(t);
        while (q.front() < t - 3000) q.pop();
        return (int)q.size();
    }

private:
    queue<int> q;
};

// ===== Approach 2: vector + left pointer. Time O(1) amortized, Space O(total pings).
// Same algorithm without the dequeue: keep every ping and slide a left index. Costs O(n) memory
// instead of O(window) because nothing is ever released, which is why the queue is primary, but it
// keeps the whole history around, which is what you want the moment the class also has to answer
// "how many pings in [a, b]" for some earlier window.
class RecentCounterVec {
public:
    int ping(int t) {
        ts.push_back(t);
        while (ts[lo] < t - 3000) ++lo;
        return (int)ts.size() - lo;
    }

private:
    vector<int> ts;
    size_t lo = 0;
};

// ===== Approach 3: vector + binary search. Time O(log n) per ping, Space O(n).
// Strictly worse here, and kept for exactly that reason: the sorted-array reflex is to binary search
// for the window start, and it is asymptotically slower than the pointer that never moves backwards.
// lower_bound gives the first index with ts[i] >= t - 3000, which is the inclusive lower edge.
class RecentCounterBS {
public:
    int ping(int t) {
        ts.push_back(t);
        auto it = lower_bound(ts.begin(), ts.end(), t - 3000);
        return (int)(ts.end() - it);
    }

private:
    vector<int> ts;
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the exact operation sequence from the statement
        RecentCounter c;
        assert(c.ping(1) == 1);       // window [-2999, 1]
        assert(c.ping(100) == 2);     // window [-2900, 100]
        assert(c.ping(3001) == 3);    // window [1, 3001], the ping at exactly 1 still counts
        assert(c.ping(3002) == 3);    // window [2, 3002], the ping at 1 has just fallen out
    }
    {   // the same sequence through the other two implementations
        RecentCounterVec v; RecentCounterBS b;
        int seq[] = {1, 100, 3001, 3002}, want[] = {1, 2, 3, 3};
        for (int i = 0; i < 4; i++) { assert(v.ping(seq[i]) == want[i]); assert(b.ping(seq[i]) == want[i]); }
    }
    {   // inclusive boundary, isolated: 3001 - 3000 == 1, so both pings are in range
        RecentCounter c;
        assert(c.ping(1) == 1);
        assert(c.ping(3001) == 2);
    }
    {   // one millisecond past the boundary: 3002 - 3000 == 2 > 1, so the first ping is out
        RecentCounter c;
        assert(c.ping(1) == 1);
        assert(c.ping(3002) == 1);
    }
    {   // t at the stated maximum of 1e9. Nine-digit timestamps, and the far-past ping at 1 must be
        // evicted, not kept by an off-by-a-lot.
        RecentCounter c;
        assert(c.ping(1) == 1);
        assert(c.ping(999999999) == 1);
        assert(c.ping(1000000000) == 2);   // 1ms apart, both inside the window
    }
    {   // dense burst: 3001 consecutive milliseconds all land in one window, so the count grows to
        // 3001 and then stalls there
        RecentCounter c;
        int last = 0;
        for (int t = 1; t <= 3001; t++) last = c.ping(t);
        assert(last == 3001);
        assert(c.ping(3002) == 3001);   // 1 falls out as 3002 comes in
        assert(c.ping(9000) == 1);      // huge gap flushes everything
    }
    {   // stress at the stated limit of 1e4 pings, spaced 1ms apart, cross-checking all three.
        // The window holds 3001 pings once it fills.
        RecentCounter a; RecentCounterVec b; RecentCounterBS c;
        for (int t = 1; t <= 10000; t++) {
            int r = a.ping(t);
            assert(r == b.ping(t) && r == c.ping(t));
            assert(r == min(t, 3001));
        }
    }
    {   // randomized strictly-increasing timestamps, all three must agree
        mt19937 rng(933);
        RecentCounter a; RecentCounterVec b; RecentCounterBS c;
        long long t = 0;
        for (int i = 0; i < 10000; i++) {
            t += 1 + rng() % 2000;                     // gaps straddle the 3000ms window
            int ti = (int)t;
            int r = a.ping(ti);
            assert(r == b.ping(ti) && r == c.ping(ti));
        }
    }
    puts("number-of-recent-calls: ok");
}
#endif
