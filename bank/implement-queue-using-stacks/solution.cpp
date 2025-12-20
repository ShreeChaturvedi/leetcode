// implement-queue-using-stacks | LC 232 | Easy | https://leetcode.com/problems/implement-queue-using-stacks/
// Approaches: 1) costly push, O(n) push / O(1) pop  2) two stacks with lazy transfer, amortized O(1)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: in/out stacks, transfer only when `out` runs dry. Amortized O(1) per
// operation, Space O(n). PRIMARY.
// Amortization argument: an element enters `in` exactly once (one push), is moved to `out`
// exactly once (one pop from `in` plus one push to `out`), and leaves `out` exactly once
// (one pop). Nothing is ever moved back. So an element costs at most 4 stack operations over
// its whole life no matter how the calls interleave, and m operations do O(m) stack work in
// total. One individual pop can still cost O(n): the bound is amortized, not worst case.
// A transfer is only correct when `out` is empty. Transferring into a non-empty `out` would
// bury the older elements under the newer ones and break FIFO order.
class MyQueue {
public:
    MyQueue() {}

    void push(int x) { in.push(x); }

    int pop() {
        shift();
        int v = out.top();
        out.pop();
        return v;
    }

    int peek() {
        shift();
        return out.top();
    }

    bool empty() { return in.empty() && out.empty(); }

    long long transfers = 0;   // instrumentation for the amortized-cost test only; delete freely

private:
    stack<int> in, out;
    void shift() {
        if (!out.empty()) return;
        while (!in.empty()) { out.push(in.top()); in.pop(); ++transfers; }
    }
};

// ===== Approach 1: keep the queue order materialized in one stack, paying on push.
// push O(n), pop/peek/empty O(1). Space O(n). Kept for the derivation: it is the obvious
// first answer, and it is fast enough for this problem's stated limit of 100 total calls,
// but it is O(n) per push forever, so it never reaches the follow-up's amortized O(1).
class MyQueuePushHeavy {
public:
    void push(int x) {
        stack<int> tmp;
        while (!main_.empty()) { tmp.push(main_.top()); main_.pop(); }
        main_.push(x);
        while (!tmp.empty()) { main_.push(tmp.top()); tmp.pop(); }
    }
    int pop() { int v = main_.top(); main_.pop(); return v; }
    int peek() { return main_.top(); }
    bool empty() { return main_.empty(); }

private:
    stack<int> main_;   // top is always the front of the queue
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the operation sequence from the statement, asserting every return value
        MyQueue q;
        q.push(1);
        q.push(2);
        assert(q.peek() == 1);
        assert(q.pop() == 1);
        assert(q.empty() == false);
        assert(q.pop() == 2);
        assert(q.empty() == true);
    }
    {   // fresh queue is empty; the same sequence through the costly-push variant
        MyQueuePushHeavy q;
        assert(q.empty() == true);
        q.push(1);
        q.push(2);
        assert(q.peek() == 1);
        assert(q.pop() == 1);
        assert(q.empty() == false);
    }
    {   // drain, refill, drain: the refill must not be buried under a stale `out`
        MyQueue q;
        for (int x = 1; x <= 3; ++x) q.push(x);
        assert(q.pop() == 1);
        q.push(4);           // pushed while `out` still holds 2 and 3
        assert(q.pop() == 2);
        assert(q.pop() == 3);
        assert(q.pop() == 4);
        assert(q.empty());
        q.push(9);           // reuse after full drain
        assert(q.peek() == 9 && q.pop() == 9 && q.empty());
    }
    {   // randomized differential check against std::queue, values in the stated range 1..9
        mt19937 rng(232);
        MyQueue q;
        MyQueuePushHeavy h;
        queue<int> ref;
        for (int t = 0; t < 20000; ++t) {
            if (ref.empty() || rng() % 3) {
                int x = 1 + (int)(rng() % 9);
                q.push(x); h.push(x); ref.push(x);
            } else if (rng() & 1) {
                assert(q.peek() == ref.front());
                assert(h.peek() == ref.front());
            } else {
                int want = ref.front(); ref.pop();
                assert(q.pop() == want);
                assert(h.pop() == want);
            }
            assert(q.empty() == ref.empty());
        }
    }
    {   // the amortization itself. The judge caps the input at 100 calls, which is far too
        // small to show anything, so this drives 200k operations in the pattern that is worst
        // for a naive "transfer on every access" design: push, then peek+pop, repeatedly.
        // Each element must be transferred exactly once, so transfers == number of pushes.
        const int n = 100000;
        MyQueue q;
        for (int i = 0; i < n; ++i) {
            q.push(i);
            assert(q.peek() == i);
            assert(q.pop() == i);
        }
        assert(q.transfers == n);

        // Interleaved bursts: 1000 blocks of 100 pushes then 100 pops, still one move each.
        MyQueue b;
        long long pushed = 0;
        for (int blk = 0; blk < 1000; ++blk) {
            for (int i = 0; i < 100; ++i) { b.push(blk * 100 + i); ++pushed; }
            for (int i = 0; i < 100; ++i) assert(b.pop() == blk * 100 + i);
        }
        assert(b.transfers == pushed);
    }
    puts("implement-queue-using-stacks: ok");
}
#endif
