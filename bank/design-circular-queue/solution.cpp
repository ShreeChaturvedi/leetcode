// design-circular-queue | LC 622 | Medium | https://leetcode.com/problems/design-circular-queue/
// Approaches: 1) fixed array + head index + count <- primary  2) k+1 slots with head/tail and no count
// Every operation is O(1) and the storage never grows past k. Front() and Rear() return -1 when empty.
// The whole design question is how to tell "full" from "empty" when head == tail: store a count, or
// waste one slot so the two states can never collide.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: array of k slots, head index, live count. All ops O(1), Space O(k). PRIMARY.
// Rear lives at (head + count - 1) % k. The count settles full-vs-empty with no wasted slot.
class MyCircularQueue {
public:
    MyCircularQueue(int k) : buf(k), cap(k) {}

    bool enQueue(int value) {
        if (isFull()) return false;
        buf[(head + count) % cap] = value;
        ++count;
        return true;
    }
    bool deQueue() {
        if (isEmpty()) return false;
        head = (head + 1) % cap;               // advance, do not shift the array
        --count;
        return true;
    }
    int Front() { return isEmpty() ? -1 : buf[head]; }
    int Rear() { return isEmpty() ? -1 : buf[(head + count - 1) % cap]; }
    bool isEmpty() { return count == 0; }
    bool isFull() { return count == cap; }

private:
    vector<int> buf;
    int cap, head = 0, count = 0;
};

// ===== Approach 2: k+1 slots, head and tail only. All ops O(1), Space O(k+1).
// The sacrificial slot is what keeps head == tail meaning "empty" and never "full". Full is
// (tail + 1) % (k+1) == head. No counter to keep in sync, one int of memory more.
class MyCircularQueueSentinel {
public:
    MyCircularQueueSentinel(int k) : buf(k + 1), cap(k + 1) {}

    bool enQueue(int value) {
        if (isFull()) return false;
        buf[tail] = value;
        tail = (tail + 1) % cap;
        return true;
    }
    bool deQueue() {
        if (isEmpty()) return false;
        head = (head + 1) % cap;
        return true;
    }
    int Front() { return isEmpty() ? -1 : buf[head]; }
    int Rear() { return isEmpty() ? -1 : buf[(tail - 1 + cap) % cap]; }   // +cap: tail can be 0
    bool isEmpty() { return head == tail; }
    bool isFull() { return (tail + 1) % cap == head; }

private:
    vector<int> buf;
    int cap, head = 0, tail = 0;
};

#ifndef LEETCODE_SUBMIT
template <class Q>
static void replay() {
    {                                          // the sample from the problem statement
        Q q(3);
        assert(q.enQueue(1) == true);
        assert(q.enQueue(2) == true);
        assert(q.enQueue(3) == true);
        assert(q.enQueue(4) == false);         // full
        assert(q.Rear() == 3);
        assert(q.isFull() == true);
        assert(q.deQueue() == true);
        assert(q.enQueue(4) == true);          // reuses the freed slot, wrapping around
        assert(q.Rear() == 4);
        assert(q.Front() == 2);
    }
    {                                          // k = 1, the degenerate capacity
        Q q(1);
        assert(q.isEmpty() && !q.isFull());
        assert(q.Front() == -1 && q.Rear() == -1);
        assert(q.enQueue(7));
        assert(q.isFull() && !q.isEmpty());
        assert(q.Front() == 7 && q.Rear() == 7);
        assert(!q.enQueue(8));
        assert(q.deQueue());
        assert(q.isEmpty());
        assert(!q.deQueue());                  // popping an empty queue reports false, does not crash
        assert(q.Front() == -1 && q.Rear() == -1);
    }
    {                                          // drain to empty, then refill: indices must wrap cleanly
        Q q(3);
        for (int round = 0; round < 4; ++round) {
            for (int i = 1; i <= 3; ++i) assert(q.enQueue(round * 10 + i));
            assert(q.Front() == round * 10 + 1 && q.Rear() == round * 10 + 3);
            for (int i = 1; i <= 3; ++i) assert(q.deQueue());
            assert(q.isEmpty() && q.Front() == -1);
        }
    }
    {                                          // 1000 slots and 3000 ops, the stated limits, vs std::deque
        Q q(1000);
        deque<int> ref;
        mt19937 rng(11);
        for (int i = 0; i < 3000; ++i) {
            if (rng() % 2) {
                int v = (int)(rng() % 1001);
                bool ok = q.enQueue(v);
                assert(ok == (ref.size() < 1000));
                if (ok) ref.push_back(v);
            } else {
                bool ok = q.deQueue();
                assert(ok == !ref.empty());
                if (ok) ref.pop_front();
            }
            assert(q.isEmpty() == ref.empty());
            assert(q.isFull() == (ref.size() == 1000));
            assert(q.Front() == (ref.empty() ? -1 : ref.front()));
            assert(q.Rear() == (ref.empty() ? -1 : ref.back()));
        }
    }
}
int main() {
    replay<MyCircularQueue>();
    replay<MyCircularQueueSentinel>();
    puts("design-circular-queue: ok");
}
#endif
