// design-task-manager | LC 3408 | Medium | https://leetcode.com/problems/design-task-manager/
// Approaches: 1) ordered set of (priority, taskId) + taskId -> (userId, priority)  <- primary
//             2) lazy-deletion max-heap, same map, pop stale entries at execTop
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: std::set as an ordered index. add/edit/rmv/execTop all O(log n). Space O(n).
// PRIMARY.
// The ordering rule is "highest priority, ties broken by highest taskId", which is exactly the
// lexicographic order on the pair (priority, taskId). Put those pairs in a set and the top task is
// always `*s.rbegin()`. The set alone cannot answer "what is task 42's priority", so a second map
// taskId -> (userId, priority) carries the payload and, more importantly, tells edit and rmv the
// OLD key to erase. Forgetting that erase is the bug: a set keyed on a value you mutate elsewhere
// silently keeps the stale entry, and execTop then hands back a priority that no longer exists.
//
// edit is erase-then-insert, not an in-place update, because a set element's key is immutable.
class TaskManager {
    set<pair<int, int>> byPriority;                   // (priority, taskId), max at rbegin()
    unordered_map<int, pair<int, int>> info;          // taskId -> (userId, priority)
public:
    TaskManager(vector<vector<int>>& tasks) {
        info.reserve(tasks.size() * 2);
        for (auto& t : tasks) add(t[0], t[1], t[2]);
    }

    void add(int userId, int taskId, int priority) {
        info[taskId] = {userId, priority};
        byPriority.insert({priority, taskId});
    }

    void edit(int taskId, int newPriority) {
        auto& [userId, priority] = info[taskId];
        byPriority.erase({priority, taskId});         // drop the stale key first
        priority = newPriority;
        byPriority.insert({newPriority, taskId});
    }

    void rmv(int taskId) {
        auto it = info.find(taskId);
        if (it == info.end()) return;
        byPriority.erase({it->second.second, taskId});
        info.erase(it);
    }

    int execTop() {
        if (byPriority.empty()) return -1;
        auto [priority, taskId] = *byPriority.rbegin();
        int userId = info[taskId].first;
        byPriority.erase({priority, taskId});
        info.erase(taskId);
        return userId;
    }
};

// ===== Approach 2: max-heap with lazy deletion. add/edit O(log n) amortized, execTop amortized
// O(log n) but O(k log n) on a single call after k stale pushes. Space O(total pushes).
// A binary heap cannot erase an interior element, so edit pushes a NEW (priority, taskId) and
// leaves the old one to rot. execTop pops until the top agrees with `info`: same taskId present,
// same priority recorded. rmv just deletes from `info`, which invalidates every heap copy of that
// task at once. Total pushes are bounded by the call count (2e5), so the heap stays linear.
//
// This is the version to reach for in a language without an ordered set (Python's heapq, Java's
// PriorityQueue used without a handle map).
class TaskManagerHeap {
    priority_queue<pair<int, int>> heap;              // (priority, taskId), stale entries allowed
    unordered_map<int, pair<int, int>> info;          // taskId -> (userId, priority), the truth
public:
    TaskManagerHeap(vector<vector<int>>& tasks) {
        for (auto& t : tasks) add(t[0], t[1], t[2]);
    }
    void add(int userId, int taskId, int priority) {
        info[taskId] = {userId, priority};
        heap.push({priority, taskId});
    }
    void edit(int taskId, int newPriority) {
        info[taskId].second = newPriority;
        heap.push({newPriority, taskId});             // the old entry is now stale
    }
    void rmv(int taskId) { info.erase(taskId); }
    int execTop() {
        while (!heap.empty()) {
            auto [priority, taskId] = heap.top();
            auto it = info.find(taskId);
            if (it == info.end() || it->second.second != priority) { heap.pop(); continue; }
            heap.pop();
            int userId = it->second.first;
            info.erase(it);
            return userId;
        }
        return -1;
    }
};

#ifndef LEETCODE_SUBMIT
template <class T>
static void sample() {
    vector<vector<int>> init{{1, 101, 10}, {2, 102, 20}, {3, 103, 15}};
    T tm(init);
    tm.add(4, 104, 5);
    tm.edit(102, 8);                                  // 102 drops from 20 to 8
    assert(tm.execTop() == 3);                        // 103 at 15 is now the max
    tm.rmv(101);
    tm.add(5, 105, 15);
    assert(tm.execTop() == 5);                        // 105 at 15 beats 102 at 8
}

template <class T>
static void edges() {
    {   // empty after everything is drained, and -1 repeats
        vector<vector<int>> init{{7, 1, 1}};
        T tm(init);
        assert(tm.execTop() == 7);
        assert(tm.execTop() == -1);
        assert(tm.execTop() == -1);
    }
    {   // the tie rule: equal priority, higher taskId wins
        vector<vector<int>> init{{1, 10, 5}, {2, 30, 5}, {3, 20, 5}};
        T tm(init);
        assert(tm.execTop() == 2);                    // task 30
        assert(tm.execTop() == 3);                    // task 20
        assert(tm.execTop() == 1);                    // task 10
        assert(tm.execTop() == -1);
    }
    {   // one user owning several tasks; the same userId comes back more than once
        vector<vector<int>> init{{9, 1, 1}, {9, 2, 2}, {9, 3, 3}};
        T tm(init);
        assert(tm.execTop() == 9);
        assert(tm.execTop() == 9);
        assert(tm.execTop() == 9);
        assert(tm.execTop() == -1);
    }
    {   // edit UP into the lead, and edit the current leader DOWN out of it
        vector<vector<int>> init{{1, 1, 100}, {2, 2, 50}};
        T tm(init);
        tm.edit(2, 200);
        assert(tm.execTop() == 2);
        tm.edit(1, 0);                                // priority 0 is allowed by the constraints
        tm.add(3, 3, 1);
        assert(tm.execTop() == 3);
        assert(tm.execTop() == 1);
    }
    {   // rmv the top, then rmv a task that was edited: the stale key must not resurface
        vector<vector<int>> init{{1, 1, 10}, {2, 2, 20}, {3, 3, 30}};
        T tm(init);
        tm.edit(1, 99);
        tm.rmv(1);                                    // both the old (10,1) and new (99,1) keys die
        assert(tm.execTop() == 3);
        tm.rmv(2);
        assert(tm.execTop() == -1);
    }
    {   // boundary priorities: 0 and 1e9, ids at 1e5
        vector<vector<int>> init{{0, 0, 0}, {100000, 100000, 1000000000}};
        T tm(init);
        assert(tm.execTop() == 100000);
        assert(tm.execTop() == 0);                    // userId 0 is legal, distinct from -1
        assert(tm.execTop() == -1);
    }
}

int main() {
    sample<TaskManager>();
    sample<TaskManagerHeap>();
    edges<TaskManager>();
    edges<TaskManagerHeap>();

    {   // Randomized run against a dumb oracle: a plain map of live tasks scanned linearly for the
        // max. Both implementations must match it on every execTop. edit and rmv are only ever
        // called on ids the oracle says exist, matching the problem's guarantee.
        mt19937 rng(20260726);
        for (int t = 0; t < 300; ++t) {
            map<int, pair<int, int>> oracle;          // taskId -> (userId, priority)
            vector<vector<int>> init;
            int nextId = 0;
            int k = uniform_int_distribution<int>(1, 5)(rng);
            for (int i = 0; i < k; ++i) {
                int id = nextId++, u = uniform_int_distribution<int>(0, 4)(rng);
                int p = uniform_int_distribution<int>(0, 6)(rng);
                init.push_back({u, id, p});
                oracle[id] = {u, p};
            }
            TaskManager a(init);
            TaskManagerHeap b(init);

            auto oracleTop = [&]() -> int {
                if (oracle.empty()) return -1;
                int bestId = -1, bestP = -1;
                for (auto& [id, up] : oracle)         // ties go to the larger id; map is ascending
                    if (up.second >= bestP) { bestP = up.second; bestId = id; }
                int u = oracle[bestId].first;
                oracle.erase(bestId);
                return u;
            };

            for (int op = 0; op < 100; ++op) {
                int choice = uniform_int_distribution<int>(0, 3)(rng);
                if (choice == 0 || oracle.empty()) {
                    int id = nextId++, u = uniform_int_distribution<int>(0, 4)(rng);
                    int p = uniform_int_distribution<int>(0, 6)(rng);
                    a.add(u, id, p); b.add(u, id, p);
                    oracle[id] = {u, p};
                } else if (choice == 1) {
                    auto it = next(oracle.begin(),
                                   uniform_int_distribution<int>(0, (int)oracle.size() - 1)(rng));
                    int p = uniform_int_distribution<int>(0, 6)(rng);
                    a.edit(it->first, p); b.edit(it->first, p);
                    it->second.second = p;
                } else if (choice == 2) {
                    auto it = next(oracle.begin(),
                                   uniform_int_distribution<int>(0, (int)oracle.size() - 1)(rng));
                    a.rmv(it->first); b.rmv(it->first);
                    oracle.erase(it);
                } else {
                    int want = oracleTop();
                    assert(a.execTop() == want);
                    assert(b.execTop() == want);
                }
            }
            for (;;) {                                // drain and compare to the last task
                int want = oracleTop();
                assert(a.execTop() == want);
                assert(b.execTop() == want);
                if (want == -1) break;
            }
        }
    }

    {   // stress at the stated scale: 1e5 initial tasks then 1e5 mixed ops. O(n) per execTop would
        // not finish here.
        const int n = 100000;
        vector<vector<int>> init;
        init.reserve(n);
        mt19937 rng(11);
        for (int i = 0; i < n; ++i)
            init.push_back({i % 1000, i, (int)uniform_int_distribution<int>(0, 1000000000)(rng)});
        TaskManager tm(init);
        for (int i = 0; i < n / 2; ++i) tm.edit(i, uniform_int_distribution<int>(0, 1000)(rng));
        int drained = 0;
        for (;;) { if (tm.execTop() == -1) break; ++drained; }
        assert(drained == n);
    }
    puts("design-task-manager: ok");
}
#endif
