// parallel-courses-iii | LC 2050 | Hard | https://leetcode.com/problems/parallel-courses-iii/
// Approaches: 1) Kahn topological order + longest-path DP O(n + m)  <- primary
//             2) memoized DFS over the same recurrence O(n + m), recursion instead of a queue
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Kahn's topological sort carrying a longest-path DP. Time O(n + m), Space O(n + m).
// PRIMARY.
//
// "Any number of courses can be taken at the same time" removes all scheduling: a course starts the
// instant its last prerequisite finishes, so
//     finish[v] = time[v] + max(finish[u] over prerequisites u), and 0 if v has none.
// The answer is max(finish), NOT finish[last course] and NOT the sum: several sinks can exist and the
// last one to complete is what "complete all the courses" means. Example 1 with n = 3 has one sink,
// which hides that.
//
// This is a LONGEST path in a DAG, which is only tractable because the graph is acyclic (the statement
// guarantees it, so no cycle check is needed, but Kahn detects one for free if the processed count
// falls short). Greedily taking the shortest prerequisite is meaningless here: a course waits on ALL
// of its prerequisites, so the max is forced.
//
// The Kahn form is the one to write under time pressure. It fuses the topological order with the DP:
// a node leaves the queue only after every incoming edge has already relaxed it, so finish[u] is final
// at that moment. n and relations are both 5e4, so recursion depth in the DFS form can reach 5e4 and
// blow the stack on some judges; the queue cannot.
//
// Courses are labeled 1..n and time is 0-indexed, so time[v - 1] is course v's duration. Getting that
// off by one still passes example 1 by coincidence when the times happen to line up, so keep it
// straight. INT is enough for the total: 5e4 courses at 1e4 months each is 5e8, under 2^31 - 1.
class Solution {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
        vector<vector<int>> next(n + 1);
        vector<int> indeg(n + 1, 0);
        for (const auto &r : relations) {
            next[r[0]].push_back(r[1]);
            ++indeg[r[1]];
        }
        vector<int> finish(n + 1, 0);
        deque<int> q;
        for (int v = 1; v <= n; ++v)
            if (indeg[v] == 0) {
                finish[v] = time[v - 1];
                q.push_back(v);
            }
        int ans = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop_front();
            ans = max(ans, finish[u]);
            for (int v : next[u]) {
                finish[v] = max(finish[v], finish[u] + time[v - 1]);
                if (--indeg[v] == 0) q.push_back(v);
            }
        }
        return ans;
    }
};

// ===== Approach 2: memoized DFS on the reversed graph. Time O(n + m), Space O(n + m) plus the stack.
// Same recurrence, pulled instead of pushed: finish(v) asks its prerequisites for their finish times.
// Kept because it is the recurrence stated literally, and it is the version to reach for when you also
// want to reconstruct the critical path. The cost is real recursion depth: a chain of 5e4 courses
// recurses 5e4 deep, which is why approach 1 is primary.
class SolutionDFS {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
        vector<vector<int>> prev(n + 1);
        for (const auto &r : relations) prev[r[1]].push_back(r[0]);
        vector<int> memo(n + 1, -1);
        int ans = 0;
        for (int v = 1; v <= n; ++v) ans = max(ans, finishOf(v, prev, time, memo));
        return ans;
    }

private:
    int finishOf(int v, const vector<vector<int>> &prev, const vector<int> &time, vector<int> &memo) {
        if (memo[v] != -1) return memo[v];
        memo[v] = 0;                                   // guards against re-entry; the graph is a DAG
        int start = 0;
        for (int u : prev[v]) start = max(start, finishOf(u, prev, time, memo));
        return memo[v] = start + time[v - 1];
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution s;
    SolutionDFS sd;

    // Samples.
    {
        vector<vector<int>> rel{{1, 3}, {2, 3}};
        vector<int> t{3, 2, 5};
        assert(s.minimumTime(3, rel, t) == 8);
        assert(sd.minimumTime(3, rel, t) == 8);
    }
    {
        vector<vector<int>> rel{{1, 5}, {2, 5}, {3, 5}, {3, 4}, {4, 5}};
        vector<int> t{1, 2, 3, 4, 5};
        assert(s.minimumTime(5, rel, t) == 12);
        assert(sd.minimumTime(5, rel, t) == 12);
    }

    // n = 1, no relations: the single course's own time.
    {
        vector<vector<int>> rel;
        vector<int> t{7};
        assert(s.minimumTime(1, rel, t) == 7);
        assert(sd.minimumTime(1, rel, t) == 7);
    }

    // No relations at all: everything runs in parallel, so the answer is the MAX time, not the sum.
    {
        vector<vector<int>> rel;
        vector<int> t{4, 9, 2, 9, 1};
        assert(s.minimumTime(5, rel, t) == 9);
        assert(sd.minimumTime(5, rel, t) == 9);
    }

    // Several sinks, and the LAST course is not the slowest chain. Returning finish[n] would give 2.
    // 1 -> 2 (3 + 10 = 13) and the isolated course 3.
    {
        vector<vector<int>> rel{{1, 2}};
        vector<int> t{3, 10, 2};
        assert(s.minimumTime(3, rel, t) == 13);
        assert(sd.minimumTime(3, rel, t) == 13);
    }

    // A pure chain: the answer is the sum along it.
    {
        int n = 6;
        vector<vector<int>> rel;
        for (int i = 1; i < n; ++i) rel.push_back({i, i + 1});
        vector<int> t{1, 2, 3, 4, 5, 6};
        assert(s.minimumTime(n, rel, t) == 21);
        assert(sd.minimumTime(n, rel, t) == 21);
    }

    // Diamond where the long branch is the one with the small first step: 1 -> {2, 3} -> 4.
    // Branch via 2 finishes at 1 + 1 = 2, via 3 at 1 + 100 = 101, so course 4 starts at 101.
    {
        vector<vector<int>> rel{{1, 2}, {1, 3}, {2, 4}, {3, 4}};
        vector<int> t{1, 1, 100, 1};
        assert(s.minimumTime(4, rel, t) == 102);
        assert(sd.minimumTime(4, rel, t) == 102);
    }

    // Relations given out of topological order, and node labels not ascending along edges. A DP that
    // sweeps v = 1..n in index order instead of topological order gets this wrong: 3 -> 2 -> 1.
    {
        vector<vector<int>> rel{{3, 2}, {2, 1}};
        vector<int> t{5, 4, 3};                        // course 1 = 5, course 2 = 4, course 3 = 3
        assert(s.minimumTime(3, rel, t) == 12);
        assert(sd.minimumTime(3, rel, t) == 12);
    }

    // Brute-force cross-check on random small DAGs: enumerate every course's finish by full recursion
    // with no memo, which is exponential but exact.
    {
        mt19937 rng(2050);
        for (int trial = 0; trial < 400; ++trial) {
            int n = 1 + (int)(rng() % 8);
            vector<int> t(n);
            for (int &x : t) x = 1 + (int)(rng() % 10);
            vector<vector<int>> rel;
            vector<vector<int>> prev(n + 1);
            for (int a = 1; a <= n; ++a)
                for (int b = a + 1; b <= n; ++b)
                    if (rng() % 3 == 0) {              // only a < b, so it is always a DAG
                        rel.push_back({a, b});
                        prev[b].push_back(a);
                    }
            function<int(int)> slow = [&](int v) {
                int start = 0;
                for (int u : prev[v]) start = max(start, slow(u));
                return start + t[v - 1];
            };
            int want = 0;
            for (int v = 1; v <= n; ++v) want = max(want, slow(v));
            assert(s.minimumTime(n, rel, t) == want);
            assert(sd.minimumTime(n, rel, t) == want);
        }
    }

    // Stress at the stated limits: n = 5e4 with 5e4 relations forming one long chain, so the DP has
    // maximum depth. Anything worse than linear, or any repeated relaxation, times out here.
    {
        int n = 50000;
        vector<vector<int>> rel;
        rel.reserve(n - 1);
        for (int i = 1; i < n; ++i) rel.push_back({i, i + 1});
        vector<int> t(n, 10000);                        // time[i] at the stated maximum
        long long want = 1LL * n * 10000;               // 5e8, still inside int
        assert(want == 500000000LL);
        assert(s.minimumTime(n, rel, t) == (int)want);
    }

    // Wide stress: one root feeding 5e4 - 1 leaves, so a single node has 5e4 outgoing edges.
    {
        int n = 50000;
        vector<vector<int>> rel;
        rel.reserve(n - 1);
        for (int i = 2; i <= n; ++i) rel.push_back({1, i});
        vector<int> t(n, 1);
        t[0] = 10000;
        assert(s.minimumTime(n, rel, t) == 10001);
    }

    puts("parallel-courses-iii: ok");
}
#endif
