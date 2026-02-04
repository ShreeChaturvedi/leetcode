// first-unique-number | LC 1429 | Medium (Premium) | https://leetcode.com/problems/first-unique-number/
// Approaches: 1) scan the queue on every showFirstUnique O(n) per call
//             2) counts + a lazy queue, amortized O(1)
//             3) linked list of uniques + iterator map, worst-case O(1)  <- primary
//
// Two facts do all the work. A value that stops being unique never becomes unique again, since add
// only ever raises its count. And "first" means first by insertion time, not smallest, so the
// uniques have to be kept in arrival order.
//
// So maintain the uniques as a list in arrival order and index it by value. add(v) is one of three
// cases: never seen (append, record the iterator), currently unique (unlink it, it is now a
// duplicate), already a duplicate (nothing to do). showFirstUnique is the head of the list. Every
// op is O(1) worst case, which matters here because the constructor alone is 1e5 values on top of
// 50000 later calls.
//
// The lazy-queue variant below is the same idea with the unlinking deferred: never delete, and let
// showFirstUnique pop stale heads. Amortized O(1), and each value is pushed at most once, so the
// queue never exceeds the number of distinct values. The trap in that version is pushing on every
// add rather than only on the first sighting, which lets a value that is already a duplicate sit
// in the queue twice and get reported as unique.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 3: linked list of uniques + value -> iterator map. All ops O(1). PRIMARY.
class FirstUnique {
    list<int> uniques;                              // arrival order, uniques only
    unordered_map<int, list<int>::iterator> where;  // value -> its node, only while unique
    unordered_set<int> seen;                        // every value ever inserted

public:
    FirstUnique(vector<int>& nums) {
        for (int v : nums) add(v);
    }

    int showFirstUnique() { return uniques.empty() ? -1 : uniques.front(); }

    void add(int value) {
        if (seen.insert(value).second) {  // first sighting: it is unique for now
            uniques.push_back(value);
            where[value] = prev(uniques.end());
            return;
        }
        auto it = where.find(value);
        if (it != where.end()) {  // second sighting: demote it
            uniques.erase(it->second);
            where.erase(it);
        }
        // third and later sightings: already demoted, nothing to do
    }
};

// ===== Approach 2: counts + a lazy queue. Amortized O(1) per op, Space O(distinct values).
class FirstUniqueLazyQueue {
    unordered_map<int, int> cnt;
    queue<int> q;

public:
    FirstUniqueLazyQueue(vector<int>& nums) {
        for (int v : nums) add(v);
    }

    int showFirstUnique() {
        while (!q.empty() && cnt[q.front()] > 1) q.pop();
        return q.empty() ? -1 : q.front();
    }

    void add(int value) {
        if (++cnt[value] == 1) q.push(value);  // push only on the first sighting
    }
};

// ===== Approach 1: keep the raw queue, count on demand. add O(1), showFirstUnique O(n).
// 50000 calls over a 1.5e5-element queue is 7.5e9 comparisons, so this is the version the other
// two exist to replace. Kept as the ground truth in the stress test.
class FirstUniqueScan {
    vector<int> all;

public:
    FirstUniqueScan(vector<int>& nums) : all(nums) {}

    int showFirstUnique() {
        unordered_map<int, int> cnt;
        for (int v : all) ++cnt[v];
        for (int v : all)
            if (cnt[v] == 1) return v;
        return -1;
    }

    void add(int value) { all.push_back(value); }
};

#ifndef LEETCODE_SUBMIT
template <class T>
static void runSamples() {
    {  // sample 1
        vector<int> nums{2, 3, 5};
        T fu(nums);
        assert(fu.showFirstUnique() == 2);
        fu.add(5);
        assert(fu.showFirstUnique() == 2);
        fu.add(2);
        assert(fu.showFirstUnique() == 3);
        fu.add(3);
        assert(fu.showFirstUnique() == -1);
    }
    {  // sample 2: the constructor already contains a value six times, so it must never be
        // reported; a value added a third and fourth time must not resurface either
        vector<int> nums{7, 7, 7, 7, 7, 7};
        T fu(nums);
        assert(fu.showFirstUnique() == -1);
        fu.add(7);
        fu.add(3);
        fu.add(3);
        fu.add(7);
        fu.add(17);
        assert(fu.showFirstUnique() == 17);
    }
    {  // sample 3: single element, then its duplicate
        vector<int> nums{809};
        T fu(nums);
        assert(fu.showFirstUnique() == 809);
        fu.add(809);
        assert(fu.showFirstUnique() == -1);
    }
    {  // the head is demoted and the answer must fall through to a later element, in order
        vector<int> nums{1, 2, 3};
        T fu(nums);
        fu.add(1);
        assert(fu.showFirstUnique() == 2);
        fu.add(2);
        assert(fu.showFirstUnique() == 3);
        fu.add(4);  // a brand new value goes behind 3, not in front of it
        assert(fu.showFirstUnique() == 3);
        fu.add(3);
        assert(fu.showFirstUnique() == 4);
    }
    {  // a value added many times after already being a duplicate stays gone
        vector<int> nums{5, 5};
        T fu(nums);
        assert(fu.showFirstUnique() == -1);
        for (int i = 0; i < 10; ++i) fu.add(5);
        assert(fu.showFirstUnique() == -1);
        fu.add(100000000);  // the stated max value
        assert(fu.showFirstUnique() == 100000000);
    }
}

int main() {
    runSamples<FirstUnique>();
    runSamples<FirstUniqueLazyQueue>();
    runSamples<FirstUniqueScan>();

    {  // randomized cross-check of all three against each other
        mt19937 rng(1429);
        for (int t = 0; t < 200; ++t) {
            vector<int> init(1 + rng() % 6);
            for (int& x : init) x = 1 + rng() % 5;
            vector<int> a = init, b = init, c = init;
            FirstUnique f1(a);
            FirstUniqueLazyQueue f2(b);
            FirstUniqueScan f3(c);
            for (int op = 0; op < 40; ++op) {
                if (rng() % 2) {
                    int v = 1 + rng() % 5;
                    f1.add(v);
                    f2.add(v);
                    f3.add(v);
                } else {
                    int want = f3.showFirstUnique();
                    assert(f1.showFirstUnique() == want);
                    assert(f2.showFirstUnique() == want);
                }
            }
        }
    }
    {  // stress at the stated limits: 1e5 in the constructor plus 50000 mixed calls.
        // Values 1..1e8 are wide enough that most stay unique, so the list stays long and an
        // O(n)-per-query implementation would crawl.
        mt19937 rng(7);
        int n = 100000;
        vector<int> nums(n);
        for (int i = 0; i < n; ++i) nums[i] = 1 + (int)(rng() % 100000000u);
        FirstUnique fu(nums);
        FirstUniqueLazyQueue lq(nums);
        assert(fu.showFirstUnique() == lq.showFirstUnique());
        for (int i = 0; i < 25000; ++i) {
            fu.add(nums[i]);  // demote the first quarter, in order
            lq.add(nums[i]);
        }
        for (int i = 0; i < 25000; ++i) assert(fu.showFirstUnique() == lq.showFirstUnique());
        // after demoting nums[0..24999] the head is the first still-unique element at index >= 25000
        assert(fu.showFirstUnique() != -1);
    }
    {  // draining every unique: the answer must end at -1, not crash on an empty list
        vector<int> nums;
        for (int i = 1; i <= 1000; ++i) nums.push_back(i);
        FirstUnique fu(nums);
        for (int i = 1; i <= 1000; ++i) {
            assert(fu.showFirstUnique() == i);
            fu.add(i);
        }
        assert(fu.showFirstUnique() == -1);
    }
    puts("first-unique-number: ok");
}
#endif
