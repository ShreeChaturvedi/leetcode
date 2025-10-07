// lru-cache | LC 146 | Medium | https://leetcode.com/problems/lru-cache/
// Approaches: 1) hand-rolled doubly linked list + hash map  <- primary  2) std::list + iterator map
// 1 <= capacity <= 3000, 0 <= key <= 1e4, 0 <= value <= 1e5, up to 2e5 calls. get and put must both
// be O(1) average, which rules out any structure that has to scan for the least-recently-used entry.
// Both get AND put count as a use: a put on an existing key refreshes it, it does not just overwrite.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: intrusive doubly linked list, most recent at the head. Time O(1), Space O(capacity). PRIMARY.
// The map holds key -> node*; the list holds recency order. Two sentinels (head, tail) remove every
// null check from unlink/insert, which is where hand-rolled versions usually break.
class LRUCache {
    struct Node {
        int key, val;
        Node *prev = nullptr, *next = nullptr;
        Node(int k, int v) : key(k), val(v) {}
    };
    int cap;
    Node *head, *tail;                       // head->next is most recent, tail->prev least recent
    unordered_map<int, Node*> map;

    void unlink(Node* n) {
        n->prev->next = n->next;
        n->next->prev = n->prev;
    }
    void pushFront(Node* n) {
        n->next = head->next;
        n->prev = head;
        head->next->prev = n;
        head->next = n;
    }

public:
    LRUCache(int capacity) : cap(capacity) {
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->prev = head;
        map.reserve(capacity * 2);
    }
    ~LRUCache() {
        for (Node* n = head; n;) { Node* nx = n->next; delete n; n = nx; }
    }
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;

    int get(int key) {
        auto it = map.find(key);
        if (it == map.end()) return -1;
        unlink(it->second);
        pushFront(it->second);               // a read counts as a use
        return it->second->val;
    }

    void put(int key, int value) {
        auto it = map.find(key);
        if (it != map.end()) {               // existing key: update and refresh, no eviction
            it->second->val = value;
            unlink(it->second);
            pushFront(it->second);
            return;
        }
        if ((int)map.size() == cap) {        // full: evict the tail BEFORE inserting
            Node* lru = tail->prev;
            unlink(lru);
            map.erase(lru->key);
            delete lru;
        }
        Node* n = new Node(key, value);
        map[key] = n;
        pushFront(n);
    }
};

// ===== Approach 2: std::list<pair<int,int>> plus key -> list iterator. Same complexity, no manual memory.
// splice moves a node between lists (or within one) without invalidating its iterator, which is the
// one property that makes this work: the map's stored iterator stays valid after every reorder.
class LRUCacheList {
    int cap;
    list<pair<int, int>> order;                          // front = most recent
    unordered_map<int, list<pair<int, int>>::iterator> map;

public:
    LRUCacheList(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = map.find(key);
        if (it == map.end()) return -1;
        order.splice(order.begin(), order, it->second);  // move to front, iterator stays valid
        return it->second->second;
    }

    void put(int key, int value) {
        auto it = map.find(key);
        if (it != map.end()) {
            it->second->second = value;
            order.splice(order.begin(), order, it->second);
            return;
        }
        if ((int)map.size() == cap) {
            map.erase(order.back().first);
            order.pop_back();
        }
        order.push_front({key, value});
        map[key] = order.begin();
    }
};

#ifndef LEETCODE_SUBMIT
template <class C>
static void runAll() {
    {   // the exact sequence from the problem statement
        C c(2);                              // ["LRUCache","put","put","get","put","get","put","get","get","get"]
        c.put(1, 1);                         // [[2],[1,1],[2,2],[1],[3,3],[2],[4,4],[1],[3],[4]]
        c.put(2, 2);                         // -> [null,null,null,1,null,-1,null,-1,3,4]
        assert(c.get(1) == 1);
        c.put(3, 3);                         // evicts key 2 (key 1 was just read)
        assert(c.get(2) == -1);
        c.put(4, 4);                         // evicts key 1
        assert(c.get(1) == -1);
        assert(c.get(3) == 3);
        assert(c.get(4) == 4);
    }
    {   // capacity 1: every put evicts
        C c(1);
        c.put(1, 1);
        assert(c.get(1) == 1);
        c.put(2, 2);
        assert(c.get(1) == -1);
        assert(c.get(2) == 2);
        c.put(2, 20);                        // overwrite, not an insert: nothing is evicted
        assert(c.get(2) == 20);
    }
    {   // a put on an existing key must refresh recency, not just overwrite the value
        C c(2);
        c.put(1, 1);
        c.put(2, 2);
        c.put(1, 10);                        // key 1 is now the most recent
        c.put(3, 3);                         // so key 2 is evicted, not key 1
        assert(c.get(2) == -1);
        assert(c.get(1) == 10);
        assert(c.get(3) == 3);
    }
    {   // a get must refresh recency too, and a MISSED get must not
        C c(2);
        c.put(1, 1);
        c.put(2, 2);
        assert(c.get(99) == -1);             // miss changes nothing
        assert(c.get(1) == 1);               // hit refreshes key 1
        c.put(3, 3);
        assert(c.get(2) == -1);              // key 2 evicted
        assert(c.get(1) == 1);
    }
    {   // value bounds, and re-inserting an evicted key
        C c(2);
        c.put(0, 0);
        c.put(10000, 100000);
        assert(c.get(0) == 0 && c.get(10000) == 100000);
        c.put(5, 5);                         // evicts key 0 (10000 was read last)
        assert(c.get(0) == -1);
        c.put(0, 7);                         // key 0 comes back as a fresh insert
        assert(c.get(0) == 7);
    }
    {   // eviction stress: 20000 random ops against a reference model that recomputes the LRU order
        // the slow way. The key space (1000) is well above the capacity (300), so evictions dominate.
        const int cap = 300, ops = 20000;
        C c(cap);
        unordered_map<int, int> ref;         // key -> value
        vector<int> recency;                 // most recent LAST
        auto touch = [&](int k) {
            recency.erase(remove(recency.begin(), recency.end(), k), recency.end());
            recency.push_back(k);
        };
        mt19937 rng(42);
        for (int i = 0; i < ops; ++i) {
            int k = (int)(rng() % 1000);
            if (rng() % 2) {
                int v = (int)(rng() % 100000);
                if (!ref.count(k) && (int)ref.size() == cap) {
                    ref.erase(recency.front());
                    recency.erase(recency.begin());
                }
                ref[k] = v;
                touch(k);
                c.put(k, v);
            } else {
                int want = ref.count(k) ? ref[k] : -1;
                assert(c.get(k) == want);
                if (want != -1) touch(k);
            }
        }
        for (int k = 0; k < 1000; ++k)
            assert(c.get(k) == (ref.count(k) ? ref[k] : -1));
    }
}

int main() {
    runAll<LRUCache>();
    runAll<LRUCacheList>();
    puts("lru-cache: ok");
}
#endif
