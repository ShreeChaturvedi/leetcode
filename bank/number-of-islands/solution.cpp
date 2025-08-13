// number-of-islands | LC 200 | Medium | https://leetcode.com/problems/number-of-islands/
// Approaches: 1) iterative BFS flood fill O(mn)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: scan every cell, BFS-sink each unvisited '1'. Time O(mn), Space O(min(m,n)) queue.
// PRIMARY. Iterative on purpose: m,n <= 300 means a single snake-shaped island is 90000 cells deep,
// and recursive DFS blows the default 8MB stack on the judge.
// Marking '1' -> '0' at ENQUEUE time, not at dequeue, is what keeps a cell from entering twice.
class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size(), n = m ? grid[0].size() : 0, islands = 0;
        const int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
        queue<pair<int, int>> q;
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] != '1') continue;
                ++islands;
                grid[i][j] = '0';
                q.push({i, j});
                while (!q.empty()) {
                    auto [r, c] = q.front();
                    q.pop();
                    for (int d = 0; d < 4; ++d) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nr >= m || nc < 0 || nc >= n) continue;
                        if (grid[nr][nc] != '1') continue;
                        grid[nr][nc] = '0';          // mark on push, not on pop
                        q.push({nr, nc});
                    }
                }
            }
        return islands;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<char>> mk(vector<string> rows) {
    vector<vector<char>> g;
    for (auto& r : rows) g.push_back(vector<char>(r.begin(), r.end()));
    return g;
}
static void check(vector<string> rows, int want) {
    auto a = mk(rows);
    assert(Solution().numIslands(a) == want);
}
int main() {
    check({"11110", "11010", "11000", "00000"}, 1);                  // sample 1
    check({"11000", "11000", "00100", "00011"}, 3);                  // sample 2
    check({"0"}, 0);                                                 // single water cell
    check({"1"}, 1);                                                 // single land cell
    check({"101", "010", "101"}, 5);                                 // checkerboard, diagonals do NOT connect
    check({"111", "010", "111"}, 1);                                 // H shape, one island via the bridge
    {                                                                // stress: 300x300 all land, one island,
        vector<string> rows(300, string(300, '1'));                  // 90000-cell flood fill in one BFS
        check(rows, 1);
    }
    {                                                                // stress: 300x300 snake. Recursive DFS
        vector<string> rows(300, string(300, '0'));                  // would recurse ~45000 deep here.
        for (int i = 0; i < 300; i += 2) {
            rows[i] = string(300, '1');
            if (i + 1 < 300) rows[i + 1][(i / 2) % 2 ? 0 : 299] = '1';
        }
        check(rows, 1);
    }
    puts("number-of-islands: ok");
}
#endif
