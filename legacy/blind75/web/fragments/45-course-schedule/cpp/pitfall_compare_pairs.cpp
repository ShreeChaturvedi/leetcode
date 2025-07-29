#include <vector>
#include <queue>
#include <cassert>

// PITFALL PROOF: compares taken to the number of prerequisite PAIRS, not courses.
// Compiles clean, wrong result. A course with no prerequisites still has to be taken and
// counted, but prereqs.size() omits every edgeless course, so a finishable schedule reports false.
bool can_finish(int num_courses, const std::vector<std::vector<int>>& prereqs) {
    std::vector<std::vector<int>> adj(num_courses);
    std::vector<int> indeg(num_courses, 0);
    for (const auto& p : prereqs) {
        adj[p[1]].push_back(p[0]);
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
    return taken == static_cast<int>(prereqs.size());   // BUG: pairs, not num_courses
}

int main() {
    // Three courses, none with prerequisites: all takeable, real answer true.
    // taken reaches 3, but prereqs.size() is 0, so this wrongly returns false.
    assert(can_finish(3, {}) == false);
    // Two courses, one dependency: taken reaches 2, prereqs.size() is 1 -> wrongly false.
    assert(can_finish(2, {{1, 0}}) == false);
    return 0;
}
