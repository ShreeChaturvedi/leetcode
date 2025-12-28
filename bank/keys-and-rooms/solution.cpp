// keys-and-rooms | LC 841 | Medium | https://leetcode.com/problems/keys-and-rooms/
// Approaches: 1) iterative DFS from room 0  <- primary  2) BFS from room 0
// The whole problem is reachability from node 0 in a directed graph: "collecting keys" never
// unlocks anything a plain graph walk would miss, because taking a key you already used is a
// no-op. So there is no state beyond "visited", and both traversals are O(V + E).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: iterative DFS with an explicit stack. Time O(n + sum|rooms[i]|), Space O(n). PRIMARY.
class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n = rooms.size();
        vector<char> seen(n, 0);
        seen[0] = 1;
        int visited = 1;
        vector<int> stk{0};
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            for (int v : rooms[u]) {
                if (!seen[v]) {
                    seen[v] = 1;
                    ++visited;
                    stk.push_back(v);
                }
            }
        }
        return visited == n;
    }
};

// ===== Approach 2: BFS. Time O(n + sum|rooms[i]|), Space O(n). Same complexity, different order.
class SolutionBFS {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        int n = rooms.size();
        vector<char> seen(n, 0);
        seen[0] = 1;
        int visited = 1;
        queue<int> q;
        q.push(0);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : rooms[u]) {
                if (!seen[v]) {
                    seen[v] = 1;
                    ++visited;
                    q.push(v);
                }
            }
        }
        return visited == n;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto both = [](vector<vector<int>> rooms) {
        auto a = rooms, b = rooms;
        bool x = Solution().canVisitAllRooms(a);
        bool y = SolutionBFS().canVisitAllRooms(b);
        assert(x == y);
        return x;
    };

    // the two samples
    assert(both({{1}, {2}, {3}, {}}) == true);
    assert(both({{1, 3}, {3, 0, 1}, {2}, {0}}) == false);

    // smallest input, n == 2
    assert(both({{1}, {}}) == true);
    assert(both({{}, {0}}) == false);  // room 0 holds no key, room 1 unreachable

    // self-loop and a key to room 0: neither adds reachability
    assert(both({{0, 1}, {1, 0}}) == true);

    // a cycle among 1..3 that room 0 cannot enter
    assert(both({{}, {2}, {3}, {1}}) == false);

    // stress at the stated limit: n = 1000 in a single chain, plus the same chain broken in the middle
    {
        int n = 1000;
        vector<vector<int>> chain(n);
        for (int i = 0; i + 1 < n; ++i) chain[i] = {i + 1};
        assert(both(chain) == true);
        chain[500].clear();
        assert(both(chain) == false);
    }

    // star: room 0 holds every key, sum(rooms[i].length) at 999
    {
        int n = 1000;
        vector<vector<int>> star(n);
        for (int i = 1; i < n; ++i) star[0].push_back(i);
        assert(both(star) == true);
    }

    puts("keys-and-rooms: ok");
}
#endif
