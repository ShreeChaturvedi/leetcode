// word-search-ii | LC 212 | Hard | https://leetcode.com/problems/word-search-ii/
// Approaches: 1) trie of all words + one backtracking pass, pruning dead branches  <- primary
//             2) Word Search I per word: DFS the whole board once for each word
// C++ only: the trie node layout is the point and it is the same idea in any language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: build a trie from words, then walk the board once. PRIMARY.
// Time O(m*n*4*3^(L-1)) worst case with L = 10 the max word length, Space O(total letters).
// Why the trie: approach 2 restarts the whole board scan per word, so 3e4 words means 3e4 scans and
// a guaranteed TLE. The trie shares every common prefix, so one traversal tests all words at once
// and a cell that no word can continue from is abandoned immediately.
// Two details that matter more than the trie itself:
//   - store the word's index at its terminal node and clear it once collected, so duplicates cannot
//     be reported twice without a set,
//   - prune: on the way back up, a trie node with no word and no children can never help again, so
//     unlink it. On the classic killer case (12x12 of 'a', words of 'a's) this is what keeps the
//     search from re-exploring the same dead subtree from every cell.
class Solution {
public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        root_ = new Node();
        for (int i = 0; i < (int)words.size(); ++i) insert(words[i], i);
        board_ = &board;
        words_ = &words;
        out_.clear();
        rows_ = (int)board.size();
        cols_ = rows_ ? (int)board[0].size() : 0;
        for (int r = 0; r < rows_; ++r)
            for (int c = 0; c < cols_; ++c)
                dfs(r, c, root_);
        destroy(root_);
        return out_;
    }
private:
    struct Node {
        Node* next[26] = {};
        int word = -1;      // index into words, -1 if no word ends here
        int kids = 0;       // live children, for the pruning test
    };
    Node* root_ = nullptr;
    vector<vector<char>>* board_ = nullptr;
    vector<string>* words_ = nullptr;
    vector<string> out_;
    int rows_ = 0, cols_ = 0;

    void insert(const string& w, int idx) {
        Node* cur = root_;
        for (char ch : w) {
            int k = ch - 'a';
            if (!cur->next[k]) { cur->next[k] = new Node(); ++cur->kids; }
            cur = cur->next[k];
        }
        cur->word = idx;
    }
    void dfs(int r, int c, Node* node) {
        char ch = (*board_)[r][c];
        if (ch == '#') return;                       // already on the current path
        Node* nxt = node->next[ch - 'a'];
        if (!nxt) return;                            // no word continues with this letter
        if (nxt->word >= 0) { out_.push_back((*words_)[nxt->word]); nxt->word = -1; }
        (*board_)[r][c] = '#';
        static const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int k = 0; k < 4; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr >= 0 && nr < rows_ && nc >= 0 && nc < cols_) dfs(nr, nc, nxt);
        }
        (*board_)[r][c] = ch;                        // restore: the cell is free for other paths
        if (nxt->kids == 0 && nxt->word < 0) {       // dead end, unlink it for good
            node->next[ch - 'a'] = nullptr;
            --node->kids;
            delete nxt;
        }
    }
    void destroy(Node* node) {
        if (!node) return;
        for (Node* child : node->next) destroy(child);
        delete node;
    }
};

// ===== Approach 2: run Word Search I once per word. Time O(W * m*n*4^L), Space O(L).
// Correct and simple, and it is what the problem looks like before you notice W can be 3e4. Kept
// because it is the baseline the trie is measured against, and it makes a clean test oracle.
class SolutionPerWord {
public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        vector<string> out;
        for (const string& w : words) if (exists(board, w)) out.push_back(w);
        return out;
    }
private:
    bool exists(vector<vector<char>>& b, const string& w) {
        for (int r = 0; r < (int)b.size(); ++r)
            for (int c = 0; c < (int)b[0].size(); ++c)
                if (dfs(b, r, c, w, 0)) return true;
        return false;
    }
    bool dfs(vector<vector<char>>& b, int r, int c, const string& w, size_t k) {
        if (r < 0 || r >= (int)b.size() || c < 0 || c >= (int)b[0].size() || b[r][c] != w[k]) return false;
        if (k + 1 == w.size()) return true;
        char ch = b[r][c];
        b[r][c] = '#';
        bool ok = dfs(b, r + 1, c, w, k + 1) || dfs(b, r - 1, c, w, k + 1)
               || dfs(b, r, c + 1, w, k + 1) || dfs(b, r, c - 1, w, k + 1);
        b[r][c] = ch;
        return ok;
    }
};

#ifndef LEETCODE_SUBMIT
static vector<vector<char>> grid(vector<string> rows) {
    vector<vector<char>> b;
    for (const string& s : rows) b.push_back(vector<char>(s.begin(), s.end()));
    return b;
}

// The answer may be returned in any order, so sort both sides.
static void check(vector<string> rows, vector<string> words, vector<string> want) {
    sort(want.begin(), want.end());
    for (int which = 0; which < 2; ++which) {
        vector<vector<char>> b = grid(rows);
        vector<string> w = words;
        vector<string> got = which ? SolutionPerWord().findWords(b, w) : Solution().findWords(b, w);
        sort(got.begin(), got.end());
        assert(got == want);
        assert(b == grid(rows));                  // the board must be left exactly as it came in
    }
}

int main() {
    check({"oaan", "etae", "ihkr", "iflv"},                       // sample 1
          {"oath", "pea", "eat", "rain"}, {"oath", "eat"});
    check({"ab", "cd"}, {"abcb"}, {});                            // sample 2: a cell cannot be reused
    check({"a"}, {"a"}, {"a"});                                   // 1x1 board, whole board is the word
    check({"a"}, {"b", "aa"}, {});                                // nothing matches
    check({"ab"}, {"ba", "ab", "a", "b"}, {"ba", "ab", "a", "b"});// both directions along one row
    check({"aaa", "aaa", "aaa"}, {"aaaaaaaaa", "aaaaaaaaaa"},     // snake through all 9 cells; the
          {"aaaaaaaaa"});                                         // 10-letter word cannot fit
    check({"abc", "def", "ghi"}, {"adgheb", "abcfi", "adgh", "xyz"},
          {"adgheb", "abcfi", "adgh"});                           // paths that turn corners
    check({"oaan", "etae", "ihkr", "iflv"},                       // a word that is a prefix of another
          {"oa", "oat", "oath", "oaths"}, {"oa", "oat", "oath"});
    {   // the case that kills the naive search: 12x12 of 'a' plus 30000 words that cannot match.
        // The trie must finish this in well under a second; approach 2 is not run here on purpose.
        vector<vector<char>> b(12, vector<char>(12, 'a'));
        vector<string> words;
        for (int len = 1; len <= 10; ++len) words.push_back(string(len, 'a'));
        mt19937 rng(212);
        for (int i = 0; i < 30000; ++i) {                         // letters b..z only: never found
            string w;
            int len = 1 + (int)(rng() % 10);
            for (int k = 0; k < len; ++k) w += char('b' + rng() % 25);
            words.push_back(w);
        }
        sort(words.begin(), words.end());
        words.erase(unique(words.begin(), words.end()), words.end());   // words are distinct
        vector<string> got = Solution().findWords(b, words);
        sort(got.begin(), got.end());
        vector<string> want;
        for (int len = 1; len <= 10; ++len) want.push_back(string(len, 'a'));
        sort(want.begin(), want.end());
        assert(got == want);
        assert(b == vector<vector<char>>(12, vector<char>(12, 'a')));
    }
    puts("word-search-ii: ok");
}
#endif
