// course-schedule-ii | LC 210 | Medium | https://leetcode.com/problems/course-schedule-ii/
// Approaches: 1) Kahn BFS on indegrees O(V+E)  <- primary  2) DFS postorder, three-colour cycle check
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Kahn's algorithm. Time O(V+E), Space O(V+E). PRIMARY.
// prerequisites[i] = [a, b] means b BEFORE a, so the edge points b -> a and indegree[a] counts
// unmet prerequisites. If the queue drains before all V courses come out, the leftovers all still
// have an unmet prerequisite, which is exactly a cycle: return {}.
class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for (auto& p : prerequisites) {
            adj[p[1]].push_back(p[0]);
            ++indeg[p[0]];
        }
        queue<int> q;
        for (int i = 0; i < numCourses; ++i)
            if (indeg[i] == 0) q.push(i);

        vector<int> order;
        order.reserve(numCourses);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        return (int)order.size() == numCourses ? order : vector<int>{};
    }
};

// ===== Approach 2: DFS postorder. Time O(V+E), Space O(V+E).
// A node is pushed after all its dependents finish, so the postorder is a reverse topological
// order. state 1 = on the current recursion stack (a back edge to it is a cycle), 2 = finished.
class SolutionDFS {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& p : prerequisites) adj[p[1]].push_back(p[0]);
        vector<int> state(numCourses, 0), order;

        function<bool(int)> dfs = [&](int u) {
            state[u] = 1;
            for (int v : adj[u]) {
                if (state[v] == 1) return false;            // back edge: cycle
                if (state[v] == 0 && !dfs(v)) return false;
            }
            state[u] = 2;
            order.push_back(u);
            return true;
        };
        for (int i = 0; i < numCourses; ++i)
            if (state[i] == 0 && !dfs(i)) return {};
        reverse(order.begin(), order.end());
        return order;
    }
};

#ifndef LEETCODE_SUBMIT
// Any valid ordering is accepted, so validate instead of comparing: a permutation of 0..n-1 in
// which every prerequisite appears before the course that needs it.
static bool valid(int n, vector<vector<int>>& pre, const vector<int>& order) {
    if ((int)order.size() != n) return false;
    vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) {
        if (order[i] < 0 || order[i] >= n || pos[order[i]] != -1) return false;
        pos[order[i]] = i;
    }
    for (auto& p : pre)
        if (pos[p[1]] > pos[p[0]]) return false;
    return true;
}
static void check(int n, vector<vector<int>> pre, bool possible) {
    for (auto got : {Solution().findOrder(n, pre), SolutionDFS().findOrder(n, pre)}) {
        if (possible) assert(valid(n, pre, got));
        else          assert(got.empty());
    }
}
int main() {
    check(2, {{1, 0}}, true);                                       // sample 1: [0,1]
    check(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}, true);               // sample 2: diamond
    check(1, {}, true);                                             // sample 3: no prerequisites
    check(2, {{0, 1}, {1, 0}}, false);                              // 2-cycle, impossible
    check(3, {{0, 1}, {1, 2}, {2, 0}}, false);                       // longer cycle
    check(5, {}, true);                                             // no edges, every order works
    check(3, {{1, 0}, {1, 0}}, true);                                // duplicate edge
    check(4, {{1, 0}, {3, 2}}, true);                                // two disconnected components
    {                                                                // long chain: 2000 courses
        int n = 2000;
        vector<vector<int>> pre;
        for (int i = 1; i < n; ++i) pre.push_back({i, i - 1});
        auto got = Solution().findOrder(n, pre);
        assert(valid(n, pre, got));
        assert(got.front() == 0 && got.back() == n - 1);             // the chain forces one order
    }
    {                                                                // a cycle hidden in a large DAG
        int n = 1000;
        vector<vector<int>> pre;
        for (int i = 1; i < n; ++i) pre.push_back({i, i - 1});
        pre.push_back({0, n - 1});
        assert(Solution().findOrder(n, pre).empty());
        assert(SolutionDFS().findOrder(n, pre).empty());
    }
    puts("course-schedule-ii: ok");
}
#endif
