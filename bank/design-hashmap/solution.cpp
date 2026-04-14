// design-hashmap | LC 706 | Easy | https://leetcode.com/problems/design-hashmap/
// Approaches: 1) separate chaining, splitmix64 hash, load factor 0.75 with doubling  <- primary
//             2) direct address table over the whole key range
// Constraints: 0 <= key, value <= 10^6, at most 10^4 calls total. No built-in hash table allowed,
// so unordered_map/map/set are out; vector is not a hash table and is fine.
//
// Two things the constraints decide:
//   - Values are NON-NEGATIVE, so -1 is a safe "absent" sentinel for get(). If values could be
//     negative, get() would have to distinguish "stored -1" from "missing" some other way.
//   - key <= 10^6, which is small enough that approach 2 (one int per possible key, 4 MB) is a
//     legitimate answer and is what a lot of accepted submissions do. It is not a hash map
//     though: it does not generalize to 64-bit or string keys, so approach 1 is the primary.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: separate chaining. Time O(1) expected per op, O(n) worst case. Space O(n). PRIMARY.
//
// COLLISION STRATEGY: separate chaining. Each bucket owns a vector of (key, value) pairs and a
// collision appends to that vector. Chosen over open addressing because remove() is trivial:
// erase from the vector and the bucket is consistent. Open addressing (linear probing) would
// need tombstones, since blanking a slot breaks the probe chain of every key that hopped over
// it, and tombstone cleanup is the part people get wrong under a delete-heavy workload.
//
// LOAD FACTOR: 0.75, i.e. rehash into twice as many buckets once size > 0.75 * buckets, starting
// from 16. That keeps the expected chain length under 1 and the total rehash work amortized O(1)
// per insert (doubling means each element is moved O(1) times on average). Without resizing, the
// stated 10^4 puts into a fixed 16 buckets would give chains of ~625 and turn get() into a scan.
//
// HASH: the bucket count is a power of two so the index is a mask, not a modulo. That makes a
// weak hash dangerous: with `key & (cap-1)` alone, keys that are all multiples of 1024 (a
// perfectly ordinary pattern: ids, timestamps, addresses) collapse into one bucket. splitmix64's
// finalizer mixes the high bits down before the mask, which costs three multiplies and removes
// that failure mode. The alternative is a prime bucket count with a real `%`, which costs a
// division on every lookup.
class MyHashMap {
    vector<vector<pair<int, int>>> buckets;
    size_t count = 0;                                    // live entries, for the load factor

    static size_t hashKey(int key) {                     // splitmix64 finalizer
        uint64_t x = (uint64_t)(uint32_t)key + 0x9E3779B97F4A7C15ULL;
        x ^= x >> 30; x *= 0xBF58476D1CE4E5B9ULL;
        x ^= x >> 27; x *= 0x94D049BB133111EBULL;
        x ^= x >> 31;
        return (size_t)x;
    }
    size_t indexOf(int key) const { return hashKey(key) & (buckets.size() - 1); }

    void rehash() {
        vector<vector<pair<int, int>>> old(buckets.size() * 2);
        buckets.swap(old);                               // buckets is now the new, empty table
        for (auto& b : old)
            for (auto& kv : b)
                buckets[indexOf(kv.first)].push_back(kv);   // indexOf sees the NEW size
    }

public:
    MyHashMap() : buckets(16) {}

    void put(int key, int value) {
        auto& b = buckets[indexOf(key)];
        for (auto& kv : b)
            if (kv.first == key) { kv.second = value; return; }   // update, do not append a twin
        b.emplace_back(key, value);
        if (++count > buckets.size() * 3 / 4) rehash();           // load factor 0.75
    }

    int get(int key) {
        for (auto& kv : buckets[indexOf(key)])
            if (kv.first == key) return kv.second;
        return -1;                                                // values are >= 0, so -1 is free
    }

    void remove(int key) {
        auto& b = buckets[indexOf(key)];
        for (size_t i = 0; i < b.size(); ++i)
            if (b[i].first == key) {
                b[i] = b.back();                                  // swap-and-pop: order is irrelevant
                b.pop_back();
                --count;
                return;
            }
    }
};

// ===== Approach 2: direct address table. Time O(1) worst case, Space O(max key) = 4 MB.
// Legal only because key <= 10^6 is stated. Every operation is one array write, there are no
// collisions to resolve and no hash function at all, so it is strictly faster here. It stops
// being an option the moment the key range is not tiny, which is the entire reason hash maps
// exist; keep it as the "read the constraints" answer, not as the lesson.
class MyHashMapDirect {
    static constexpr int MAXK = 1000000;
    vector<int> slot;
public:
    MyHashMapDirect() : slot(MAXK + 1, -1) {}
    void put(int key, int value) { slot[key] = value; }
    int get(int key) { return slot[key]; }
    void remove(int key) { slot[key] = -1; }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the exact operation sequence from Example 1, asserting every returned value
        MyHashMap m;
        m.put(1, 1);
        m.put(2, 2);
        assert(m.get(1) == 1);
        assert(m.get(3) == -1);          // absent key
        m.put(2, 1);                     // update, not insert
        assert(m.get(2) == 1);
        m.remove(2);
        assert(m.get(2) == -1);
        assert(m.get(1) == 1);           // removing 2 must not disturb 1
    }
    {   // same sequence against the direct-address version
        MyHashMapDirect m;
        m.put(1, 1); m.put(2, 2);
        assert(m.get(1) == 1 && m.get(3) == -1);
        m.put(2, 1);
        assert(m.get(2) == 1);
        m.remove(2);
        assert(m.get(2) == -1);
    }
    {   // boundary keys and values, plus remove of a key that was never inserted
        MyHashMap m;
        m.remove(42);                    // must be a no-op, not a crash or a negative count
        m.put(0, 0);                     // both at the low bound; value 0 must not read as absent
        m.put(1000000, 1000000);         // both at the high bound
        assert(m.get(0) == 0);
        assert(m.get(1000000) == 1000000);
        m.remove(0);
        assert(m.get(0) == -1);
        m.put(0, 7);                     // reinsert after removal
        assert(m.get(0) == 7);
    }
    {   // forced collisions: with 16 buckets, 200 keys share ~13 buckets each before any resize,
        // and every one must still be found. Also checks that resizing preserves entries.
        MyHashMap m;
        for (int k = 0; k < 200; ++k) m.put(k, k * 3);
        for (int k = 0; k < 200; ++k) assert(m.get(k) == k * 3);
        for (int k = 0; k < 200; k += 2) m.remove(k);
        for (int k = 0; k < 200; ++k) assert(m.get(k) == (k % 2 ? k * 3 : -1));
    }
    {   // keys that are all multiples of a large power of two: the pattern that makes a raw
        // `key & (cap-1)` degenerate into a single bucket.
        MyHashMap m;
        for (int i = 1; i <= 900; ++i) m.put(i * 1024, i);
        for (int i = 1; i <= 900; ++i) assert(m.get(i * 1024) == i);
        assert(m.get(1023) == -1);
    }
    {   // 10^4 mixed operations, the stated call limit, replayed against a sorted reference.
        // std::map is used only as the oracle here; it is not part of any solution.
        MyHashMap m;
        MyHashMapDirect d;
        map<int, int> ref;
        unsigned seed = 12345;
        auto rnd = [&seed]() { seed = seed * 1103515245u + 12345u; return (seed >> 16) & 0x7fff; };
        for (int op = 0; op < 10000; ++op) {
            int key = rnd() % 500;                    // small key space: lots of updates and hits
            int val = rnd() % 1000001;                // full stated value range
            switch (rnd() % 3) {
                case 0: m.put(key, val); d.put(key, val); ref[key] = val; break;
                case 1: {
                    auto it = ref.find(key);
                    int want = it == ref.end() ? -1 : it->second;
                    assert(m.get(key) == want);
                    assert(d.get(key) == want);
                    break;
                }
                default: m.remove(key); d.remove(key); ref.erase(key); break;
            }
        }
        for (int key = 0; key < 500; ++key) {
            auto it = ref.find(key);
            assert(m.get(key) == (it == ref.end() ? -1 : it->second));
        }
    }
    puts("design-hashmap: ok");
}
#endif
