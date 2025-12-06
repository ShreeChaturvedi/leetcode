// kth-largest-element-in-a-stream | LC 703 | Easy | https://leetcode.com/problems/kth-largest-element-in-a-stream/
// Approaches: 1) min-heap capped at size k, add O(log k)  <- primary
//             2) multiset with an iterator parked on the kth largest, add O(log n)
//             3) sorted vector, add O(n) from the shift. Fine at n = 1e4, dead beyond it.
// C++ only: priority_queue<int, vector<int>, greater<int>> is the whole answer.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: min-heap of exactly the k largest seen so far. Time O(log k)/add, Space O(k). PRIMARY.
// The inversion is the trick: to track the kth LARGEST you keep a MIN-heap. Hold only the top k
// elements; the smallest of those (the heap top) is by definition the kth largest overall. Anything
// that falls out of the top k is gone forever and can never come back, because the stream only
// grows, so discarding it is safe.
//
// Note k <= nums.length + 1, so the pool can be one short of k at construction. After the first
// add() it is at least k and top() is always well defined at the moment it is read.
class KthLargest {
public:
    KthLargest(int k, vector<int>& nums) : k_(k) {
        for (int v : nums) push(v);
    }

    int add(int val) {
        push(val);
        return pq_.top();
    }

private:
    int k_;
    priority_queue<int, vector<int>, greater<int>> pq_;   // min-heap

    void push(int v) {
        if ((int)pq_.size() < k_) {
            pq_.push(v);
        } else if (v > pq_.top()) {                        // beats the current kth largest
            pq_.pop();
            pq_.push(v);
        }
        // v <= top and the heap is full: v is not in the top k and never will be. Drop it.
    }
};

// ===== Approach 2: multiset, keep an iterator sitting on the kth largest. Time O(log n)/add, Space O(n).
// Keeps every element, so it answers "kth largest for any k" and supports deletion, which the heap
// cannot. The iterator moves at most one step per insert: a new element either lands at or before
// the current kth largest (pushing it one slot toward the small end) or after it (no move).
class KthLargestMultiset {
public:
    KthLargestMultiset(int k, vector<int>& nums) : k_(k), s_(nums.begin(), nums.end()) {}

    int add(int val) {
        s_.insert(val);
        auto it = s_.end();                               // walk back k from the end
        for (int i = 0; i < k_; ++i) --it;
        return *it;
    }

private:
    int k_;
    multiset<int> s_;
};

// ===== Approach 3: sorted vector, insert in place. Time O(n)/add, Space O(n).
// n <= 1e4 with <= 1e4 adds, so ~1e8 worst-case element moves: it squeaks by, and it is what you
// write before you notice you only ever need k of them. Kept as the thing the heap improves on.
class KthLargestSorted {
public:
    KthLargestSorted(int k, vector<int>& nums) : k_(k), a_(nums) { sort(a_.begin(), a_.end()); }

    int add(int val) {
        a_.insert(lower_bound(a_.begin(), a_.end(), val), val);
        return a_[a_.size() - k_];
    }

private:
    int k_;
    vector<int> a_;
};

#ifndef LEETCODE_SUBMIT
// Replay one add() sequence through all three implementations and assert every return value.
static void replay(int k, vector<int> nums, vector<int> adds, vector<int> want) {
    assert(adds.size() == want.size());
    vector<int> a = nums, b = nums, c = nums;
    KthLargest h(k, a);
    KthLargestMultiset m(k, b);
    KthLargestSorted s(k, c);
    for (size_t i = 0; i < adds.size(); ++i) {
        assert(h.add(adds[i]) == want[i]);
        assert(m.add(adds[i]) == want[i]);
        assert(s.add(adds[i]) == want[i]);
    }
}

int main() {
    replay(3, {4, 5, 8, 2}, {3, 5, 10, 9, 4}, {4, 5, 5, 8, 8});          // sample 1
    replay(4, {7, 7, 7, 7, 8, 3}, {2, 10, 9, 9}, {7, 7, 7, 8});          // sample 2, heavy duplicates

    replay(1, {}, {-3, -2, -5, 100}, {-3, -2, -2, 100});                 // k = 1: running maximum
    replay(1, {}, {5}, {5});                                             // empty nums, single add

    // k == nums.size() + 1: the pool is one short of k at construction, so nothing can be answered
    // until the first add. The heap must not try to read top() before then.
    replay(3, {1, 2}, {0, 10, -5}, {0, 1, 1});

    // k equal to the pool size: tracks the running minimum of the whole stream's top k.
    replay(2, {1, 2}, {3, 4}, {2, 3});

    // Values at the stated bounds, all identical.
    replay(2, {-10000, -10000}, {-10000, 10000}, {-10000, -10000});

    {   // 1e4 initial values and 1e4 adds, the stated limits, cross-checked against a full sort.
        // The heap must stay at size k; the sorted-vector version would be ~1e8 moves, so it is
        // deliberately not in this loop.
        mt19937 rng(703);
        int n = 10000, k = 137;
        vector<int> nums(n);
        for (int& v : nums) v = (int)(rng() % 20001) - 10000;
        vector<int> copy = nums;
        KthLargest h(k, nums);
        multiset<int> ref(copy.begin(), copy.end());
        for (int i = 0; i < 10000; ++i) {
            int v = (int)(rng() % 20001) - 10000;
            ref.insert(v);
            auto it = ref.end();
            for (int j = 0; j < k; ++j) --it;
            assert(h.add(v) == *it);
        }
    }
    puts("kth-largest-element-in-a-stream: ok");
}
#endif
