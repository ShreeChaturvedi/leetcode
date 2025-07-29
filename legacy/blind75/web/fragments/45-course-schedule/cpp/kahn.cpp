#include <vector>
#include <queue>
#include <cassert>

// Kahn topological peel: a course is takeable once its indegree (unmet prereqs) hits 0.
// Repeatedly take every zero-indegree course and relax its dependents. Finishable iff all get taken.
bool can_finish(int num_courses, const std::vector<std::vector<int>>& prereqs) {
    std::vector<std::vector<int>> adj(num_courses);
    std::vector<int> indeg(num_courses, 0);
    for (const auto& p : prereqs) {
        adj[p[1]].push_back(p[0]);     // prereq p[1] unlocks course p[0]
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
    assert(can_finish(2, {{1, 0}}) == true);
    assert(can_finish(2, {{1, 0}, {0, 1}}) == false);
    assert(can_finish(5, {{1, 0}, {2, 0}, {3, 1}, {3, 2}, {4, 3}}) == true);   // the animation graph
    assert(can_finish(3, {}) == true);                          // edge: no prereqs, all courses isolated
    assert(can_finish(1, {}) == true);                          // single course, trivially finishable
    assert(can_finish(4, {{1, 0}, {2, 1}, {0, 2}}) == false);   // 0->1->2->0 cycle, course 3 isolated
    return 0;
}
