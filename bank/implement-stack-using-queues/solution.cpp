// implement-stack-using-queues | LC 225 | Easy | https://leetcode.com/problems/implement-stack-using-queues/
// Approaches: 1) one queue, rotate on push, O(n) push / O(1) pop  <- primary  2) two queues, pop-heavy, O(1) push / O(n) pop
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: a single queue kept in stack order, rotated at push time. PRIMARY.
// push O(n), pop/top/empty O(1). Space O(n). This is the follow-up ("only one queue") answer.
//
// The invariant is the whole trick: the queue's front is always the top of the stack. Push x to
// the back, then move the other size-1 elements from front to back one at a time; x rotates
// around to the front and the previous elements keep their relative order behind it. No second
// container, no copy.
//
// Note the loop bound has to be captured before the push, or read as q.size()-1 after it. Writing
// `for (int i = 0; i < q.size(); ++i)` after pushing rotates one element too many and silently
// turns the stack back into a queue.
//
// Unlike implement-queue-using-stacks, this cost is NOT amortizable: every push does O(n) work no
// matter how the calls interleave, because the rotation is undone by the next push. n pushes cost
// Theta(n^2) whichever variant you pick. That is why both directions here are a real tradeoff and
// not a strictly-better/worse pair.
class MyStack {
public:
    MyStack() {}

    void push(int x) {
        size_t n = q.size();            // captured BEFORE the push
        q.push(x);
        for (size_t i = 0; i < n; ++i) { q.push(q.front()); q.pop(); ++moves; }
    }

    int pop() {
        int v = q.front();
        q.pop();
        return v;
    }

    int top() { return q.front(); }

    bool empty() { return q.empty(); }

    long long moves = 0;   // instrumentation for the cost test only; delete freely

private:
    queue<int> q;          // front is always the top of the stack
};

// ===== Approach 2: two queues, pay on pop instead. push O(1), pop/top O(n), empty O(1).
// Space O(n). Kept because it is the other half of the tradeoff: `main` holds insertion order,
// and a pop drains all but the last element into `spare`, returns that last element, then swaps
// the roles. Better when pushes dominate, worse when pops do.
//
// `top()` has to push the peeked value back (or cache it) rather than dropping it, which is the
// usual bug in this variant.
class MyStackTwoQueues {
public:
    void push(int x) { main_.push(x); }

    int pop() {
        int v = shiftAllButLast();
        swap(main_, spare_);
        return v;
    }

    int top() {
        int v = shiftAllButLast();
        spare_.push(v);            // the peeked element goes back on, still last
        swap(main_, spare_);
        return v;
    }

    bool empty() { return main_.empty(); }

    long long moves = 0;

private:
    queue<int> main_, spare_;

    // Move everything except the final element of main_ into spare_ and return that element.
    int shiftAllButLast() {
        while (main_.size() > 1) { spare_.push(main_.front()); main_.pop(); ++moves; }
        int v = main_.front();
        main_.pop();
        return v;
    }
};

#ifndef LEETCODE_SUBMIT
template <class S>
static void runSpec() {
    // The exact operation sequence from the statement, asserting every return value.
    S s;
    s.push(1);
    s.push(2);
    assert(s.top() == 2);
    assert(s.pop() == 2);
    assert(s.empty() == false);
}

template <class S>
static void runShared() {
    {   // a fresh object is empty, and stays usable after being drained to empty and refilled
        S s;
        assert(s.empty() == true);
        s.push(7);
        assert(s.top() == 7 && s.pop() == 7);
        assert(s.empty() == true);
        s.push(8);
        s.push(9);
        assert(s.pop() == 9 && s.pop() == 8 && s.empty());
    }
    {   // single element: top() must not consume it, so two tops then a pop all see the same value
        S s;
        s.push(5);
        assert(s.top() == 5);
        assert(s.top() == 5);
        assert(s.pop() == 5);
        assert(s.empty());
    }
    {   // all values equal, the whole legal range 1..9 exhausted in one stack, LIFO throughout
        S s;
        for (int i = 0; i < 4; ++i) s.push(3);
        for (int i = 0; i < 4; ++i) assert(s.pop() == 3);
        for (int x = 1; x <= 9; ++x) s.push(x);
        for (int x = 9; x >= 1; --x) { assert(s.top() == x); assert(s.pop() == x); }
        assert(s.empty());
    }
    {   // interleaved push/pop: the rotation invariant has to survive a push onto a partly
        // drained stack, which is where an off-by-one in the rotate count shows up
        S s;
        s.push(1); s.push(2); s.push(3);
        assert(s.pop() == 3);
        s.push(4);
        assert(s.top() == 4);
        assert(s.pop() == 4);
        assert(s.pop() == 2);
        s.push(5);
        assert(s.pop() == 5);
        assert(s.pop() == 1);
        assert(s.empty());
    }
    {   // randomized differential check against std::stack, values in the stated range 1..9,
        // pop/top only called when non-empty (the statement guarantees all calls are valid)
        mt19937 rng(225);
        S s;
        stack<int> ref;
        for (int t = 0; t < 20000; ++t) {
            if (ref.empty() || rng() % 3) {
                int x = 1 + (int)(rng() % 9);
                s.push(x); ref.push(x);
            } else if (rng() & 1) {
                assert(s.top() == ref.top());
            } else {
                assert(s.pop() == ref.top());
                ref.pop();
            }
            assert(s.empty() == ref.empty());
        }
        while (!ref.empty()) { assert(s.pop() == ref.top()); ref.pop(); }
        assert(s.empty());
    }
}

int main() {
    runSpec<MyStack>();
    runSpec<MyStackTwoQueues>();
    runShared<MyStack>();
    runShared<MyStackTwoQueues>();

    {   // The tradeoff, measured. The judge caps the input at 100 total calls with 1 <= x <= 9,
        // so on the real judge both variants do at most a few thousand element moves and the
        // difference is unmeasurable: the stated limit cannot exercise this at all. Drive it
        // with 2000 operations instead.
        const int n = 2000;

        // Push-heavy workload: n pushes, then n pops. Rotate-on-push pays n(n-1)/2 moves;
        // the two-queue variant pays nothing on push and n(n-1)/2 on the pops. Same total here,
        // which is the point: neither is asymptotically better on a full fill-then-drain.
        MyStack a;
        MyStackTwoQueues b;
        for (int i = 1; i <= n; ++i) { a.push(i); b.push(i); }
        assert(a.moves == 1LL * n * (n - 1) / 2);
        assert(b.moves == 0);
        for (int i = n; i >= 1; --i) { assert(a.pop() == i); assert(b.pop() == i); }
        assert(a.moves == 1LL * n * (n - 1) / 2);        // pops are free for the one-queue version
        assert(b.moves == 1LL * n * (n - 1) / 2);

        // Now the workload that separates them: hold n-1 elements and repeatedly push/pop the
        // top. Every push costs the one-queue version a full rotation; the two-queue version
        // pays the same on every pop. Still a wash, because each pair of calls touches all n.
        // The genuine asymmetry only appears when one operation is issued alone:
        MyStack c;
        MyStackTwoQueues d;
        for (int i = 0; i < n; ++i) { c.push(i); d.push(i); }
        long long cBefore = c.moves, dBefore = d.moves;
        for (int i = 0; i < 100; ++i) { assert(c.top() == n - 1); }   // top() is free for c ...
        assert(c.moves == cBefore);
        for (int i = 0; i < 100; ++i) { assert(d.top() == n - 1); }   // ... and O(n) each for d
        assert(d.moves == dBefore + 100LL * (n - 1));
    }

    puts("implement-stack-using-queues: ok");
}
#endif
