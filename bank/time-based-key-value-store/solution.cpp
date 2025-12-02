// time-based-key-value-store | LC 981 | Medium | https://leetcode.com/problems/time-based-key-value-store/
// Approaches: 1) key -> sorted vector of (timestamp, value), binary search on get  <- primary
//             2) key -> std::map<int,string>, upper_bound on get
// C++ only: both are "hash of key to an ordered timeline"; nothing about the design changes elsewhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: vector per key + binary search. set O(1), get O(log n), Space O(n). PRIMARY.
// The constraint that does the work: timestamps passed to set are STRICTLY INCREASING, so each key's
// vector is already sorted by construction and set is a plain push_back, no insertion cost, no sort.
// get wants the largest timestamp <= t. upper_bound would need a dummy pair whose string also compares,
// so partition_point on the timestamp alone is cleaner. Land on begin() and every stored timestamp is
// greater than t, which is the "" case.
class TimeMap {
public:
    TimeMap() {}

    void set(string key, string value, int timestamp) {
        store[key].push_back({timestamp, move(value)});
    }

    string get(string key, int timestamp) {
        auto it = store.find(key);
        if (it == store.end()) return "";
        auto& v = it->second;
        // first position whose timestamp is > timestamp
        auto pos = partition_point(v.begin(), v.end(),
                                   [&](const pair<int, string>& p) { return p.first <= timestamp; });
        if (pos == v.begin()) return "";            // nothing at or before this timestamp
        return prev(pos)->second;
    }

private:
    unordered_map<string, vector<pair<int, string>>> store;
};

// ===== Approach 2: an ordered map per key. set O(log n), get O(log n), Space O(n).
// Does not lean on the increasing-timestamp guarantee, so it still works if sets arrive out of order.
// That robustness costs a tree insert on every set instead of an amortised push_back.
class TimeMapOrdered {
public:
    TimeMapOrdered() {}

    void set(string key, string value, int timestamp) {
        store[key][timestamp] = move(value);
    }

    string get(string key, int timestamp) {
        auto it = store.find(key);
        if (it == store.end()) return "";
        auto& m = it->second;
        auto pos = m.upper_bound(timestamp);        // first strictly greater
        if (pos == m.begin()) return "";
        return prev(pos)->second;
    }

private:
    unordered_map<string, map<int, string>> store;
};

/**
 * Your TimeMap object will be instantiated and called as such:
 * TimeMap* obj = new TimeMap();
 * obj->set(key,value,timestamp);
 * string param_2 = obj->get(key,timestamp);
 */

#ifndef LEETCODE_SUBMIT
// Design problem: replay the operation sequence from the statement and assert every return value.
template <class Map>
static void replay() {
    Map tm;                                         // ["TimeMap","set","get","get","set","get","get"]
    tm.set("foo", "bar", 1);
    assert(tm.get("foo", 1) == "bar");              // exact hit
    assert(tm.get("foo", 3) == "bar");              // falls back to timestamp 1
    tm.set("foo", "bar2", 4);
    assert(tm.get("foo", 4) == "bar2");             // exact hit on the newer value
    assert(tm.get("foo", 5) == "bar2");             // falls back to timestamp 4

    assert(tm.get("foo", 0) == "");                 // earlier than every set for this key
    assert(tm.get("missing", 100) == "");           // key was never set at all
    assert(tm.get("foo", 2) == "bar");              // between the two timestamps
    assert(tm.get("foo", 1000000) == "bar2");       // far past the last set

    Map keys;                                       // keys are independent timelines
    keys.set("a", "a1", 5);
    keys.set("b", "b1", 1);
    keys.set("a", "a2", 10);
    assert(keys.get("a", 7) == "a1");
    assert(keys.get("a", 10) == "a2");
    assert(keys.get("b", 7) == "b1");
    assert(keys.get("b", 0) == "");

    Map single;                                     // a single entry, both sides of it
    single.set("k", "v", 7);
    assert(single.get("k", 6) == "");
    assert(single.get("k", 7) == "v");
    assert(single.get("k", 8) == "v");

    Map bounds;                                     // stated timestamp range is 1 .. 10^7
    bounds.set("k", "lo", 1);
    bounds.set("k", "hi", 10000000);
    assert(bounds.get("k", 1) == "lo");
    assert(bounds.get("k", 9999999) == "lo");
    assert(bounds.get("k", 10000000) == "hi");
}

int main() {
    replay<TimeMap>();
    replay<TimeMapOrdered>();
    {                                               // 10^5 sets then 10^5 gets: O(log n) per get
        TimeMap tm;                                 // timestamps 2, 4, 6, ... so odd queries interpolate
        for (int i = 1; i <= 100000; ++i) tm.set("k", "v" + to_string(i), i * 2);
        assert(tm.get("k", 1) == "");
        for (int i = 1; i <= 100000; ++i) {
            assert(tm.get("k", i * 2) == "v" + to_string(i));           // exact
            assert(tm.get("k", i * 2 + 1) == "v" + to_string(i));       // rounds down
        }
        assert(tm.get("k", 10000000) == "v100000");
    }
    {                                               // brute-force cross-check on random timelines
        mt19937 rng(981);
        TimeMap fast;
        TimeMapOrdered slow;
        vector<pair<int, string>> log;              // (timestamp, value) in increasing timestamp order
        int t = 0;
        for (int i = 0; i < 500; ++i) {
            t += 1 + (int)(rng() % 5);
            string v = "v" + to_string(i);
            fast.set("k", v, t);
            slow.set("k", v, t);
            log.push_back({t, v});
            for (int q = 0; q < 5; ++q) {
                int query = (int)(rng() % (unsigned)(t + 3));
                string want;                        // linear scan for the last timestamp <= query
                for (auto& [ts, val] : log) if (ts <= query) want = val;
                assert(fast.get("k", query) == want);
                assert(slow.get("k", query) == want);
            }
        }
    }
    puts("time-based-key-value-store: ok");
}
#endif
