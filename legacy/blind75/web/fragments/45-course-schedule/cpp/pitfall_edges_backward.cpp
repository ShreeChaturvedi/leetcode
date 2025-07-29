#include <vector>
#include <queue>
#include <cassert>

// PITFALL PROOF: adjacency built course -> prereq (backwards), indegree still on the course.
// Compiles clean, wrong result. adj now lists each course's prerequisites, so "taking" a course
// decrements its prereqs (the wrong direction) and real dependents never unlock.
bool can_finish(int num_courses, const std::vector<std::vector<int>>& prereqs) {
    std::vector<std::vector<int>> adj(num_courses);
    std::vector<int> indeg(num_courses, 0);
    for (const auto& p : prereqs) {
        adj[p[0]].push_back(p[1]);         // BUG: course -> prereq, every edge reversed
        ++indeg[p[0]];
    }
    std::queue<int> ready;
    for (int c = 0; c < num_courses; ++c) {
        if (indeg[c] == 0) ready.push(c);
    }
    int taken = 0;
    while (!ready.empty()) {
        int c = ready.front();
        ready.pop();
        ++taken;
        for (const int nxt : adj[c]) {
            if (--indeg[nxt] == 0) ready.push(nxt);
        }
    }
    return taken == num_courses;
}

int main() {
    // Take course 0 then course 1: perfectly finishable, real answer true. The reversed edges
    // leave course 1 with indegree 1 that nothing ever clears, so this wrongly returns false.
    assert(can_finish(2, {{1, 0}}) == false);
    return 0;
}
