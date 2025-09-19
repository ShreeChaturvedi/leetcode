// insert-delete-getrandom-o1 | LC 380 | Medium | https://leetcode.com/problems/insert-delete-getrandom-o1/
// Approaches: 1) hash set alone: O(1) insert/remove but O(n) getRandom  2) vector + hash map of
//             value -> index, remove by swapping with the back  <- primary
// C++ only: the trick is the data-structure pairing, not the syntax.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: vector + index map. Time O(1) average for all three, Space O(n). PRIMARY.
// getRandom needs contiguous storage (pick an index); remove needs O(1) deletion, which a vector
// does not have in the middle. Swapping the doomed element with the BACK gives both: the vector
// stays dense, and only one other element's index changes, which the map absorbs in O(1).
class RandomizedSet {
    vector<int> vals;
    unordered_map<int, int> idx;                       // value -> its position in vals
    mt19937 rng{random_device{}()};
public:
    RandomizedSet() {}

    bool insert(int val) {
        if (idx.count(val)) return false;
        idx[val] = vals.size();
        vals.push_back(val);
        return true;
    }

    bool remove(int val) {
        auto it = idx.find(val);
        if (it == idx.end()) return false;
        int i = it->second, last = vals.back();
        vals[i] = last;                                // overwrite the hole with the back element
        idx[last] = i;                                 // ... and tell the map where it moved
        vals.pop_back();
        idx.erase(val);                                // erase LAST: if val was the back element,
        return true;                                   // idx[last] just rewrote val's own entry
    }

    int getRandom() {
        return vals[uniform_int_distribution<int>(0, vals.size() - 1)(rng)];
    }
};

// ===== Approach 1: hash set only. insert/remove O(1), getRandom O(n) because an unordered_set has
// no random access: you have to walk the bucket chain. Kept to show what the vector buys.
class RandomizedSetSlow {
    unordered_set<int> s;
    mt19937 rng{random_device{}()};
public:
    bool insert(int val) { return s.insert(val).second; }
    bool remove(int val) { return s.erase(val) > 0; }
    int getRandom() {
        auto it = s.begin();
        advance(it, uniform_int_distribution<int>(0, s.size() - 1)(rng));
        return *it;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {                                                  // the operation sequence from the statement
        RandomizedSet r;
        assert(r.insert(1) == true);                   // 1 was not present
        assert(r.remove(2) == false);                  // 2 does not exist
        assert(r.insert(2) == true);                   // set is {1, 2}
        int x = r.getRandom();
        assert(x == 1 || x == 2);
        assert(r.remove(1) == true);                   // set is {2}
        assert(r.insert(2) == false);                  // already present
        assert(r.getRandom() == 2);                    // only one element left
    }
    {                                                  // removing the BACK element: the aliasing case
        RandomizedSet r;                               // where idx[last] rewrites val's own entry
        r.insert(1); r.insert(2); r.insert(3);
        assert(r.remove(3) == true);
        for (int i = 0; i < 100; ++i) { int v = r.getRandom(); assert(v == 1 || v == 2); }
        assert(r.remove(3) == false);                  // gone for good
        assert(r.insert(3) == true);                   // and re-insertable
    }
    {                                                  // insert-remove-insert churn keeps the map honest
        RandomizedSet r;
        for (int round = 0; round < 3; ++round) {
            for (int v = 0; v < 50; ++v) assert(r.insert(v) == true);
            for (int v = 0; v < 50; ++v) assert(r.remove(v) == true);
        }
        assert(r.insert(7) == true);
        assert(r.getRandom() == 7);
    }
    {                                                  // distribution: everything inserted is reachable,
        RandomizedSet r;                               // everything removed is not
        set<int> live;
        for (int v = 0; v < 200; ++v) { r.insert(v); live.insert(v); }
        for (int v = 0; v < 200; v += 2) { assert(r.remove(v)); live.erase(v); }   // drop the evens
        set<int> seen;
        for (int i = 0; i < 40000; ++i) {
            int v = r.getRandom();
            assert(live.count(v));                     // never returns a removed value
            seen.insert(v);
        }
        assert(seen == live);                          // every survivor comes up (P(miss) < 1e-80)
    }
    {                                                  // roughly uniform over 2 elements
        RandomizedSet r;
        r.insert(10); r.insert(20);
        int ones = 0, n = 20000;
        for (int i = 0; i < n; ++i) ones += r.getRandom() == 10;
        assert(ones > n * 0.4 && ones < n * 0.6);      // a constant-value getRandom fails this
    }
    {                                                  // the slow variant answers the same sequence
        RandomizedSetSlow r;
        assert(r.insert(1) == true);
        assert(r.remove(2) == false);
        assert(r.insert(2) == true);
        assert(r.remove(1) == true);
        assert(r.insert(2) == false);
        assert(r.getRandom() == 2);
    }
    {                                                  // stress: 2*10^5 operations, the stated cap
        RandomizedSet r;
        for (int v = 0; v < 100000; ++v) assert(r.insert(v));
        for (int v = 0; v < 100000; v += 3) assert(r.remove(v));
        for (int i = 0; i < 1000; ++i) assert(r.getRandom() % 3 != 0);
    }
    puts("insert-delete-getrandom-o1: ok");
}
#endif
