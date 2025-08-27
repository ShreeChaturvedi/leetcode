// course-schedule | LC 207 | Medium | https://leetcode.com/problems/course-schedule/
// Approaches: 1) Kahn BFS topological sort O(V+E)  <- primary  2) DFS three-colour cycle detection
// The question is only "does this directed graph have a cycle". You never need the order itself.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Kahn's algorithm. Time O(V+E), Space O(V+E). PRIMARY.
// Repeatedly remove a course with no unmet prerequisite. If every course comes off the queue the
// graph is a DAG; whatever is left over is exactly the set of nodes on or downstream of a cycle.
// Edge direction: prerequisites[i] = [a, b] means b -> a (take b, then a), so indeg[a]++.
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for (auto& e : prerequisites) {
            adj[e[1]].push_back(e[0]);
            ++indeg[e[0]];
        }
        queue<int> q;
        for (int v = 0; v < numCourses; ++v)
            if (indeg[v] == 0) q.push(v);
        int taken = 0;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            ++taken;
            for (int w : adj[v])
                if (--indeg[w] == 0) q.push(w);
        }
        return taken == numCourses;
    }
};

// ===== Approach 2: iterative DFS, three colours. Time O(V+E), Space O(V+E).
// white 0 = untouched, grey 1 = on the current path, black 2 = fully explored.
// Hitting a GREY node is a back edge, i.e. a cycle. Hitting a black one is just a re-reachable
// node and is fine. The two-state "visited" version people reach for first wrongly reports a
// cycle on a diamond (0->1, 0->2, 1->3, 2->3), which is the case worth remembering.
// Iterative because numCourses is 2000 and a path graph recurses 2000 deep; fine here, but the
// pattern generalises to grids where it is not.
class SolutionDFS {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        for (auto& e : prerequisites) adj[e[1]].push_back(e[0]);
        vector<int> colour(numCourses, 0);
        vector<pair<int, size_t>> st;                     // (node, index of next neighbour to try)
        for (int s = 0; s < numCourses; ++s) {
            if (colour[s] != 0) continue;
            colour[s] = 1;
            st.push_back({s, 0});
            while (!st.empty()) {
                auto& [v, i] = st.back();
                if (i < adj[v].size()) {
                    int w = adj[v][i++];
                    if (colour[w] == 1) return false;     // back edge -> cycle
                    if (colour[w] == 0) { colour[w] = 1; st.push_back({w, 0}); }
                } else {
                    colour[v] = 2;
                    st.pop_back();
                }
            }
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int n, vector<vector<int>> pre, bool want) {
    assert(Solution().canFinish(n, pre) == want);
    assert(SolutionDFS().canFinish(n, pre) == want);
}
int main() {
    check(2, {{1, 0}}, true);                            // sample 1
    check(2, {{1, 0}, {0, 1}}, false);                   // sample 2, two-cycle
    check(1, {}, true);                                  // no prerequisites at all
    check(5, {}, true);                                  // all isolated
    check(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}, true);    // diamond: a two-state visited set breaks here
    check(3, {{0, 1}, {1, 2}, {2, 0}}, false);           // three-cycle spanning every node
    check(4, {{1, 0}, {3, 2}, {2, 3}}, false);           // cycle in a component you reach later
    {                                                    // stress: 2000-node path, is a DAG
        int n = 2000;
        vector<vector<int>> pre;
        for (int i = 1; i < n; ++i) pre.push_back({i, i - 1});
        check(n, pre, true);
    }
    {                                                    // stress: same path closed into one big cycle
        int n = 2000;
        vector<vector<int>> pre;
        for (int i = 1; i < n; ++i) pre.push_back({i, i - 1});
        pre.push_back({0, n - 1});
        check(n, pre, false);
    }
    puts("course-schedule: ok");
}
#endif
