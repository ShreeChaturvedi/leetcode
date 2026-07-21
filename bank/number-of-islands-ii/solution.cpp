// number-of-islands-ii | LC 305 | Hard | https://leetcode.com/problems/number-of-islands-ii/
// Approaches: 1) incremental union-find, hash-free O(k a(mn))  <- primary  2) re-flood-fill per op O(k*mn)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: incremental union-find over the flat grid. Time O(k a(mn)), Space O(mn). PRIMARY.
// Islands can only ever MERGE as land is added, never split, so union-find is the exact fit: the
// operation "join two components" is the only structural change the problem can make.
//
// Per added cell: count += 1, then for each of the 4 neighbours that is already land, if it lives in a
// DIFFERENT component, union it in and count -= 1. Decrementing per neighbour instead of per distinct
// component is the classic bug: a new cell can touch two cells that are already in the same island
// (see the WRONG class below). find() after each union is what makes it per-component.
//
// The other classic bug is DUPLICATE POSITIONS. The constraints allow positions.length up to 1e4 with
// m*n as small as 1, so the same (r,c) can appear repeatedly. A repeat is a no-op: it adds no land and
// must re-report the current count. Guard on "already land" BEFORE touching the counter.
//
// Contrast with LC 200 (bank/number-of-islands/): there the whole grid is handed over at once, so a
// single O(mn) BFS/DFS sweep answers it and union-find is only an alternative. Here the grid arrives
// one cell at a time and each prefix needs an answer, so a sweep per operation is O(k*mn) = 1e8 cells.
// Union-find is not a stylistic choice, it is what makes the incremental version tractable.
class Solution {
    vector<int> parent, rnk;
    int find(int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }  // path halving
        return x;
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;                 // already the same island: not a merge
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) ++rnk[a];
        return true;
    }
public:
    vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) {
        parent.resize((size_t)m * n);
        rnk.assign((size_t)m * n, 0);
        iota(parent.begin(), parent.end(), 0);
        vector<char> land((size_t)m * n, 0);
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};

        vector<int> answer;
        answer.reserve(positions.size());
        int count = 0;
        for (const auto& p : positions) {
            int r = p[0], c = p[1], id = r * n + c;
            if (land[id]) { answer.push_back(count); continue; }   // duplicate position: no-op
            land[id] = 1;
            ++count;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                int nid = nr * n + nc;
                if (!land[nid]) continue;
                if (unite(id, nid)) --count;      // only a real merge lowers the island count
            }
            answer.push_back(count);
        }
        return answer;
    }
};

// ===== Approach 2: rebuild and flood fill after every operation. Time O(k*mn), Space O(mn).
// The obvious first answer, and it is genuinely correct. It is here because it defines the ground
// truth the union-find version is tested against, and because the cost gap is the whole lesson:
// k and m*n are both up to 1e4, so this is up to 1e8 cell visits with a queue, versus ~4e4 near-O(1)
// find operations. The follow-up asks for O(k log(mn)); this is nowhere near it.
class SolutionFlood {
public:
    vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) {
        vector<char> land((size_t)m * n, 0);
        vector<int> answer;
        answer.reserve(positions.size());
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        for (const auto& p : positions) {
            land[(size_t)p[0] * n + p[1]] = 1;       // duplicates are harmless here: a set, not a counter
            vector<char> seen((size_t)m * n, 0);
            int islands = 0;
            queue<int> q;
            for (int s = 0; s < m * n; ++s) {
                if (!land[s] || seen[s]) continue;
                ++islands;
                seen[s] = 1;
                q.push(s);
                while (!q.empty()) {
                    int u = q.front(); q.pop();
                    int r = u / n, c = u % n;
                    for (int d = 0; d < 4; ++d) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                        int v = nr * n + nc;
                        if (land[v] && !seen[v]) { seen[v] = 1; q.push(v); }
                    }
                }
            }
            answer.push_back(islands);
        }
        return answer;
    }
};

// ===== WRONG A: decrements once per land neighbour instead of once per distinct component.
// Reads as the natural thing to write and passes both official samples, because in neither of them
// does a new cell ever touch two already-connected cells.
class SolutionWrongPerNeighbour {
    vector<int> parent;
    int find(int x) { while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x; }
public:
    vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) {
        parent.resize((size_t)m * n);
        iota(parent.begin(), parent.end(), 0);
        vector<char> land((size_t)m * n, 0);
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        vector<int> answer;
        int count = 0;
        for (const auto& p : positions) {
            int r = p[0], c = p[1], id = r * n + c;
            if (land[id]) { answer.push_back(count); continue; }
            land[id] = 1;
            ++count;
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                int nid = nr * n + nc;
                if (!land[nid]) continue;
                parent[find(nid)] = find(id);
                --count;                              // unconditional: the bug
            }
            answer.push_back(count);
        }
        return answer;
    }
};

// ===== WRONG B: no duplicate-position guard. Counts a repeated (r,c) as fresh land.
// Also passes both samples, since neither repeats a position.
class SolutionWrongDup {
    vector<int> parent;
    int find(int x) { while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x; }
public:
    vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) {
        parent.resize((size_t)m * n);
        iota(parent.begin(), parent.end(), 0);
        vector<char> land((size_t)m * n, 0);
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        vector<int> answer;
        int count = 0;
        for (const auto& p : positions) {
            int r = p[0], c = p[1], id = r * n + c;
            land[id] = 1;
            ++count;                                  // no "already land" check: the bug
            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                int nid = nr * n + nc;
                if (!land[nid]) continue;
                int a = find(id), b = find(nid);
                if (a != b) { parent[b] = a; --count; }
            }
            answer.push_back(count);
        }
        return answer;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<int> run(int m, int n, vector<vector<int>> pos) {
    return Solution().numIslands2(m, n, pos);
}

int main() {
    // Sample 1.
    assert((run(3, 3, {{0,0},{0,1},{1,2},{2,1}}) == vector<int>{1,1,2,3}));
    // Sample 2: the 1x1 grid, the smallest legal grid.
    assert((run(1, 1, {{0,0}}) == vector<int>{1}));

    // Single column, filled top down: each add extends the same island.
    assert((run(4, 1, {{0,0},{1,0},{2,0},{3,0}}) == vector<int>{1,1,1,1}));
    // Single row, filled at both ends then bridged: 1, 2, then the bridge merges back to 1.
    assert((run(1, 3, {{0,0},{0,2},{0,1}}) == vector<int>{1,2,1}));

    // Separator for WRONG A. In a 2x2 grid, add (0,0),(0,1),(1,1) to make an L-shaped island, then
    // add (1,0). That cell touches (0,0) and (1,1), which are ALREADY the same component, so exactly
    // one of the two neighbour merges is real and the count must stay 1. Per-neighbour decrementing
    // subtracts twice and lands on 0.
    {
        vector<vector<int>> pos{{0,0},{0,1},{1,1},{1,0}};
        vector<int> want{1,1,1,1};
        assert(run(2, 2, pos) == want);
        assert(SolutionFlood().numIslands2(2, 2, pos) == want);
        auto bad = SolutionWrongPerNeighbour().numIslands2(2, 2, pos);
        assert((bad == vector<int>{1,1,1,0}));
        // ...and it really does pass both official samples, which is why it survives review.
        vector<vector<int>> s1{{0,0},{0,1},{1,2},{2,1}}, s2{{0,0}};
        assert((SolutionWrongPerNeighbour().numIslands2(3, 3, s1) == vector<int>{1,1,2,3}));
        assert((SolutionWrongPerNeighbour().numIslands2(1, 1, s2) == vector<int>{1}));
    }

    // Separator for WRONG B: the smallest possible one, the same cell added twice. The second add
    // changes nothing, so the answer repeats. Without the guard the counter climbs to 2.
    {
        vector<vector<int>> pos{{0,0},{0,0}};
        vector<int> want{1,1};
        assert(run(1, 1, pos) == want);
        assert(SolutionFlood().numIslands2(1, 1, pos) == want);
        auto bad = SolutionWrongDup().numIslands2(1, 1, pos);
        assert((bad == vector<int>{1,2}));
        vector<vector<int>> s1{{0,0},{0,1},{1,2},{2,1}}, s2{{0,0}};
        assert((SolutionWrongDup().numIslands2(3, 3, s1) == vector<int>{1,1,2,3}));
        assert((SolutionWrongDup().numIslands2(1, 1, s2) == vector<int>{1}));
    }

    // A duplicate that arrives after the cell has been merged into a larger island: the repeat must
    // still be a pure no-op, not a re-merge.
    {
        vector<vector<int>> pos{{0,0},{0,1},{0,0},{0,1}};
        assert((run(1, 2, pos) == vector<int>{1,1,1,1}));
    }

    // Randomized cross-check of union-find against flood fill, with duplicates deliberately common.
    {
        mt19937 rng(305);
        for (int t = 0; t < 400; ++t) {
            int m = 1 + rng() % 5, n = 1 + rng() % 5;
            int k = 1 + rng() % 20;
            vector<vector<int>> pos;
            for (int i = 0; i < k; ++i)
                pos.push_back({(int)(rng() % m), (int)(rng() % n)});   // repeats happen naturally
            assert(Solution().numIslands2(m, n, pos) == SolutionFlood().numIslands2(m, n, pos));
        }
    }

    // Stress at the stated limit: m*n = 1e4 and 1e4 operations covering every cell in random order.
    // The final answer must be 1, since a fully filled rectangle is one island. Flood fill would be
    // 1e8 cell visits here, so only the union-find version is run.
    {
        int m = 100, n = 100;
        vector<vector<int>> pos;
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) pos.push_back({r, c});
        mt19937 rng(7);
        shuffle(pos.begin(), pos.end(), rng);
        auto got = Solution().numIslands2(m, n, pos);
        assert((int)got.size() == m * n);
        assert(got.front() == 1 && got.back() == 1);
        // The count never drops below 1 and never rises by more than 1 per operation.
        for (size_t i = 0; i < got.size(); ++i) {
            assert(got[i] >= 1);
            if (i) assert(got[i] <= got[i-1] + 1);
        }
    }

    // Degenerate shape: 1 x 10000, which is the "m*n <= 1e4" bound with one row.
    {
        int m = 1, n = 10000;
        vector<vector<int>> pos;
        for (int c = 0; c < n; c += 2) pos.push_back({0, c});   // every other cell: n/2 islands
        for (int c = 1; c < n; c += 2) pos.push_back({0, c});   // fill the gaps: collapses to 1
        auto got = Solution().numIslands2(m, n, pos);
        assert(got[n/2 - 1] == n/2);
        assert(got.back() == 1);
    }

    puts("number-of-islands-ii: ok");
}
#endif
