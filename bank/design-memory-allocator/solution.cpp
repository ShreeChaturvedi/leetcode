// design-memory-allocator | LC 2502 | Medium | https://leetcode.com/problems/design-memory-allocator/
// Approaches: 1) flat array of owner ids, scan for the leftmost run  <- primary
//             2) sorted list of allocated intervals, walk the gaps; mID -> its intervals
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one int per unit, linear scan. allocate O(n), freeMemory O(n), Space O(n).
// PRIMARY. n <= 1000 and at most 1000 calls, so 1e6 unit touches total. Simulating the memory
// array literally is both the intended answer and the fastest thing to write correctly.
//
// mem[i] is the mID that owns unit i, or 0 for free. mID >= 1 by the constraints, so 0 is a safe
// sentinel and no separate "free" bitmap is needed. allocate keeps a running count of consecutive
// free units and commits as soon as that count reaches `size`, which is exactly "leftmost". The
// block starts at i - size + 1, not at i.
class Allocator {
    vector<int> mem;                                  // mem[i] = owning mID, 0 = free
public:
    Allocator(int n) : mem(n, 0) {}

    int allocate(int size, int mID) {
        int run = 0;
        for (int i = 0; i < (int)mem.size(); ++i) {
            run = mem[i] == 0 ? run + 1 : 0;
            if (run == size) {                        // first index where a size-long run completes
                int start = i - size + 1;
                fill(mem.begin() + start, mem.begin() + start + size, mID);
                return start;
            }
        }
        return -1;
    }

    int freeMemory(int mID) {
        int freed = 0;
        for (int& u : mem)
            if (u == mID) { u = 0; ++freed; }         // every block with this id, not just one
        return freed;
    }
};

// ===== Approach 2: allocated intervals in a sorted map, plus mID -> the intervals it owns.
// allocate O(k) over k live blocks, freeMemory O(k_mID * log k). Space O(k). This is the version
// that survives n = 1e9 with few allocations, since it never materializes the array. Gaps are read
// off between consecutive allocated intervals, with the head gap [0, first) and the tail gap
// [last_end, n) handled by the same loop via a running `cursor`.
class AllocatorIntervals {
    int n;
    map<int, int> blocks;                             // start -> end (exclusive), allocated, disjoint
    unordered_map<int, vector<int>> owned;            // mID -> starts it owns
public:
    AllocatorIntervals(int n) : n(n) {}

    int allocate(int size, int mID) {
        int cursor = 0;
        for (auto& [s, e] : blocks) {
            if (s - cursor >= size) break;            // gap [cursor, s) is big enough
            cursor = max(cursor, e);
        }
        if (cursor + size > n) return -1;             // covers the tail gap too
        blocks[cursor] = cursor + size;
        owned[mID].push_back(cursor);
        return cursor;
    }

    int freeMemory(int mID) {
        auto it = owned.find(mID);
        if (it == owned.end()) return 0;
        int freed = 0;
        for (int s : it->second) {
            auto b = blocks.find(s);
            if (b == blocks.end()) continue;
            freed += b->second - b->first;
            blocks.erase(b);
        }
        owned.erase(it);
        return freed;
    }
};

#ifndef LEETCODE_SUBMIT
// The exact operation sequence from the statement, replayed against whichever class is passed in.
template <class A>
static void sample() {
    A loc(10);
    assert(loc.allocate(1, 1) == 0);
    assert(loc.allocate(1, 2) == 1);
    assert(loc.allocate(1, 3) == 2);
    assert(loc.freeMemory(2) == 1);
    assert(loc.allocate(3, 4) == 3);
    assert(loc.allocate(1, 1) == 1);                  // reuses the hole freed by mID 2
    assert(loc.allocate(1, 1) == 6);                  // same mID, a second disjoint block
    assert(loc.freeMemory(1) == 3);                   // frees all three units of mID 1
    assert(loc.allocate(10, 2) == -1);                // no run of 10 left
    assert(loc.freeMemory(7) == 0);                   // an id that never allocated
}

template <class A>
static void edges() {
    {   // n = 1, the stated minimum
        A a(1);
        assert(a.allocate(2, 5) == -1);
        assert(a.allocate(1, 5) == 0);
        assert(a.allocate(1, 6) == -1);
        assert(a.freeMemory(5) == 1);
        assert(a.allocate(1, 6) == 0);
    }
    {   // exact fit of the whole array, then refill after a free
        A a(4);
        assert(a.allocate(4, 1) == 0);
        assert(a.allocate(1, 2) == -1);
        assert(a.freeMemory(1) == 4);
        assert(a.allocate(4, 2) == 0);
    }
    {   // fragmentation: two 1-unit holes cannot serve a request for 2
        A a(5);
        assert(a.allocate(1, 1) == 0);
        assert(a.allocate(1, 2) == 1);
        assert(a.allocate(1, 3) == 2);
        assert(a.allocate(1, 4) == 3);
        assert(a.allocate(1, 5) == 4);
        assert(a.freeMemory(2) == 1);                 // hole at 1
        assert(a.freeMemory(4) == 1);                 // hole at 3
        assert(a.allocate(2, 9) == -1);               // holes are not adjacent
        assert(a.freeMemory(3) == 1);                 // now 1,2,3 are free and contiguous
        assert(a.allocate(2, 9) == 1);                // leftmost of the merged run
    }
    {   // one mID with several blocks scattered around; freeMemory returns the total unit count
        A a(10);
        assert(a.allocate(2, 1) == 0);
        assert(a.allocate(3, 2) == 2);
        assert(a.allocate(2, 1) == 5);
        assert(a.freeMemory(1) == 4);                 // 2 + 2 across two blocks
        assert(a.freeMemory(1) == 0);                 // already gone, idempotent
    }
    {   // n at the stated limit with the call budget: 1000 units, alternate fill and free
        A a(1000);
        for (int i = 0; i < 100; ++i) assert(a.allocate(10, i + 1) == i * 10);
        assert(a.allocate(1, 999) == -1);             // completely full
        assert(a.freeMemory(50) == 10);
        assert(a.allocate(10, 999) == 49 * 10);       // the single freed slot, leftmost
        assert(a.allocate(1, 998) == -1);
    }
}

int main() {
    sample<Allocator>();
    sample<AllocatorIntervals>();
    edges<Allocator>();
    edges<AllocatorIntervals>();

    {   // randomized cross-check: the two implementations must agree call for call
        mt19937 rng(20260726);
        for (int t = 0; t < 200; ++t) {
            int n = uniform_int_distribution<int>(1, 40)(rng);
            Allocator a(n);
            AllocatorIntervals b(n);
            for (int op = 0; op < 60; ++op) {
                if (uniform_int_distribution<int>(0, 2)(rng)) {
                    int sz = uniform_int_distribution<int>(1, 8)(rng);
                    int id = uniform_int_distribution<int>(1, 5)(rng);
                    assert(a.allocate(sz, id) == b.allocate(sz, id));
                } else {
                    int id = uniform_int_distribution<int>(1, 6)(rng);
                    assert(a.freeMemory(id) == b.freeMemory(id));
                }
            }
        }
    }
    puts("design-memory-allocator: ok");
}
#endif
