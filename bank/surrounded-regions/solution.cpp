// surrounded-regions | LC 130 | Medium | https://leetcode.com/problems/surrounded-regions/
// Approaches: 1) flood fill inward from the border 'O's, then flip what was never reached <- primary
//             2) union-find with one virtual "border" node
// Invert the question. Finding the enclosed regions directly needs you to prove a region never
// touches the edge; instead mark everything reachable from the edge, and every 'O' left over is
// by definition enclosed. Board is up to 200x200, so a region can hold 40000 cells: the flood fill
// uses an explicit stack, because recursive DFS at that depth overflows the real stack.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: iterative flood fill from the border. Time O(m*n), Space O(m*n) for the stack. PRIMARY.
class Solution {
public:
    void solve(vector<vector<char>>& board) {
        int m = board.size(), n = board[0].size();
        vector<pair<int, int>> stk;
        auto push = [&](int r, int c) {
            if (r < 0 || r >= m || c < 0 || c >= n || board[r][c] != 'O') return;
            board[r][c] = '#';                             // 'seen and connected to the border'
            stk.emplace_back(r, c);
        };
        for (int r = 0; r < m; ++r) { push(r, 0); push(r, n - 1); }
        for (int c = 0; c < n; ++c) { push(0, c); push(m - 1, c); }
        while (!stk.empty()) {
            auto [r, c] = stk.back();
            stk.pop_back();
            push(r + 1, c); push(r - 1, c); push(r, c + 1); push(r, c - 1);
        }
        for (auto& row : board)
            for (char& ch : row) ch = (ch == '#') ? 'O' : 'X';   // '#' survives, every other 'O' is captured
    }
};

// ===== Approach 2: union-find, every border 'O' joined to a virtual node. Time O(m*n*a(mn)), Space O(m*n).
// Same inversion, different bookkeeping: after unioning neighbouring 'O's, a cell is safe exactly
// when it shares a root with the virtual node. Worth knowing because it extends to streaming
// updates, where the flood fill would have to rerun from scratch.
class SolutionUnionFind {
public:
    void solve(vector<vector<char>>& board) {
        int m = board.size(), n = board[0].size();
        parent.resize(m * n + 1);
        iota(parent.begin(), parent.end(), 0);
        int border = m * n;                                // the virtual node
        auto id = [n](int r, int c) { return r * n + c; };
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) {
                if (board[r][c] != 'O') continue;
                if (r == 0 || c == 0 || r == m - 1 || c == n - 1) unite(id(r, c), border);
                if (r + 1 < m && board[r + 1][c] == 'O') unite(id(r, c), id(r + 1, c));
                if (c + 1 < n && board[r][c + 1] == 'O') unite(id(r, c), id(r, c + 1));
            }
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c)
                if (board[r][c] == 'O' && find(id(r, c)) != find(border)) board[r][c] = 'X';
    }
private:
    vector<int> parent;
    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];   // path halving
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a != b) parent[a] = b;
    }
};

#ifndef LEETCODE_SUBMIT
using Board = vector<vector<char>>;
static Board make(vector<string> rows) {
    Board b;
    for (auto& r : rows) b.emplace_back(r.begin(), r.end());
    return b;
}
static void check(vector<string> in, vector<string> want) {
    Board expect = make(want);
    for (int which = 0; which < 2; ++which) {
        Board b = make(in);
        if (which == 0) Solution().solve(b);
        else SolutionUnionFind().solve(b);
        assert(b == expect);
    }
}
int main() {
    check({"XXXX",                                          // sample 1: the middle region is enclosed,
           "XOOX",                                          // the bottom-left 'O' touches the edge
           "XXOX",
           "XOXX"},
          {"XXXX",
           "XXXX",
           "XXXX",
           "XOXX"});
    check({"X"}, {"X"});                                    // sample 2: 1x1
    check({"O"}, {"O"});                                    // 1x1 'O' is on the border, so it stays
    check({"OOO",                                           // nothing to capture
           "OOO",
           "OOO"},
          {"OOO",
           "OOO",
           "OOO"});
    check({"XXX",                                           // the textbook single enclosed cell
           "XOX",
           "XXX"},
          {"XXX",
           "XXX",
           "XXX"});
    check({"XOXX",                                          // a snake reaching the edge saves the whole region
           "XOOX",
           "XXOX",
           "XXXX"},
          {"XOXX",
           "XOOX",
           "XXOX",
           "XXXX"});
    check({"OXXO",                                          // single row: every cell is a border cell
           "XOOX"},
          {"OXXO",
           "XOOX"});
    {                                                       // 200x200, the stated limit. One region of
        int m = 200, n = 200;                               // 39204 cells: recursive DFS would overflow.
        Board b(m, vector<char>(n, 'O'));
        for (int r = 0; r < m; ++r) b[r][0] = b[r][n - 1] = 'X';
        for (int c = 0; c < n; ++c) b[0][c] = b[m - 1][c] = 'X';
        Board expect(m, vector<char>(n, 'X'));
        Board a = b, u = b;
        Solution().solve(a);
        SolutionUnionFind().solve(u);
        assert(a == expect && u == expect);
    }
    {                                                       // 200x200 all 'O': everything is connected out
        Board b(200, vector<char>(200, 'O')), expect = b;
        Solution().solve(b);
        assert(b == expect);
    }
    puts("surrounded-regions: ok");
}
#endif
