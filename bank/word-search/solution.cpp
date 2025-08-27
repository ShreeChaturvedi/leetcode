// word-search | LC 79 | Medium | https://leetcode.com/problems/word-search/
// Approaches: 1) DFS backtracking, mark the board in place <- primary  2) same DFS + frequency/endpoint pruning
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: DFS with in-place marking. PRIMARY.
// The cell is temporarily overwritten with '\0' instead of keeping a visited matrix: O(1) extra space
// and no second array to keep in sync. Restore it on the way out or a later start cell sees a hole.
// Time O(m * n * 3^L) (after the first step only 3 directions are new), Space O(L) recursion.
class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size(), n = board[0].size();
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c)
                if (dfs(board, r, c, word, 0)) return true;
        return false;
    }

private:
    bool dfs(vector<vector<char>>& b, int r, int c, const string& w, int k) {
        if (k == (int)w.size()) return true;
        if (r < 0 || r >= (int)b.size() || c < 0 || c >= (int)b[0].size()) return false;
        if (b[r][c] != w[k]) return false;
        char saved = b[r][c];
        b[r][c] = '\0';                                  // no board char is '\0', so this blocks reuse
        bool found = dfs(b, r + 1, c, w, k + 1) || dfs(b, r - 1, c, w, k + 1) ||
                     dfs(b, r, c + 1, w, k + 1) || dfs(b, r, c - 1, w, k + 1);
        b[r][c] = saved;
        return found;
    }
};

// ===== Approach 2: same search, two cheap pre-checks that kill the adversarial inputs.
// (a) If the board lacks enough copies of some letter, the word cannot fit: bail before any DFS.
// (b) Search the word from whichever end is rarer on the board. The classic killer case is a board of
//     all 'A' with word "AAAA...AAB": starting from 'B' fails instantly instead of exploring 3^L.
class SolutionPruned {
public:
    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size(), n = board[0].size();
        if ((int)word.size() > m * n) return false;
        array<int, 128> boardCnt{}, wordCnt{};
        for (auto& row : board) for (char ch : row) ++boardCnt[(unsigned char)ch];
        for (char ch : word) ++wordCnt[(unsigned char)ch];
        for (int ch = 0; ch < 128; ++ch)
            if (wordCnt[ch] > boardCnt[ch]) return false;
        string w = word;
        if (boardCnt[(unsigned char)w.front()] > boardCnt[(unsigned char)w.back()])
            reverse(w.begin(), w.end());                 // start from the rarer endpoint
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c)
                if (dfs(board, r, c, w, 0)) return true;
        return false;
    }

private:
    bool dfs(vector<vector<char>>& b, int r, int c, const string& w, int k) {
        if (k == (int)w.size()) return true;
        if (r < 0 || r >= (int)b.size() || c < 0 || c >= (int)b[0].size()) return false;
        if (b[r][c] != w[k]) return false;
        char saved = b[r][c];
        b[r][c] = '\0';
        bool found = dfs(b, r + 1, c, w, k + 1) || dfs(b, r - 1, c, w, k + 1) ||
                     dfs(b, r, c + 1, w, k + 1) || dfs(b, r, c - 1, w, k + 1);
        b[r][c] = saved;
        return found;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<char>> board, string word, bool want) {
    auto a = board, b = board;
    assert(Solution().exist(a, word) == want);
    assert(SolutionPruned().exist(b, word) == want);
    assert(a == board && b == board);            // the board must come back unmodified
}
int main() {
    vector<vector<char>> g{{'A','B','C','E'}, {'S','F','C','S'}, {'A','D','E','E'}};
    check(g, "ABCCED", true);                    // sample 1
    check(g, "SEE", true);                       // sample 2
    check(g, "ABCB", false);                     // sample 3: reusing a cell is not allowed
    check({{'a'}}, "a", true);                   // 1x1 hit
    check({{'a'}}, "b", false);                  // 1x1 miss
    check({{'a','b'}}, "ba", true);              // path runs right to left
    check(g, "ABCESEEEFS", false);               // longer than any simple path from that start
    check({{'a','a'}}, "aaa", false);            // word longer than the board
    {                                            // the classic backtracking killer: all-'A' board, the
        vector<vector<char>> big(6, vector<char>(6, 'A'));   // word ends in a letter that is absent
        check(big, "AAAAAAAAAAAAAAB", false);
        check(big, "AAAAAAAAAAAAAAA", true);     // 15 cells, a snake path exists on 6x6
    }
    puts("word-search: ok");
}
#endif
