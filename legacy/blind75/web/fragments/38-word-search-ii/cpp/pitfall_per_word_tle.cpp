// PITFALL PROOF: runs one full-grid word search PER word instead of one dfs against
// a trie of all words. It returns the correct answer, so this compiles and asserts
// clean, but it re-walks the grid once for every word and shares no prefix work.
// With a large word list that is the TLE trap. The bug is the SHAPE, not the output.
#include <cassert>
#include <string>
#include <vector>
#include <algorithm>
#include <cstddef>

using Grid = std::vector<std::vector<char>>;

// plain single-word search: does `w` start at (r, c)?
static bool exists_from(Grid& board, std::size_t r, std::size_t c,
                        const std::string& w, std::size_t i) {
    if (board[r][c] != w[i]) {
        return false;
    }
    if (i + 1 == w.size()) {
        return true;
    }
    char ch = board[r][c];
    board[r][c] = '#';
    bool ok = false;
    if (r > 0) {
        ok = ok || exists_from(board, r - 1, c, w, i + 1);
    }
    if (r + 1 < board.size()) {
        ok = ok || exists_from(board, r + 1, c, w, i + 1);
    }
    if (c > 0) {
        ok = ok || exists_from(board, r, c - 1, w, i + 1);
    }
    if (c + 1 < board[0].size()) {
        ok = ok || exists_from(board, r, c + 1, w, i + 1);
    }
    board[r][c] = ch;
    return ok;
}

// ANTI-PATTERN: a fresh whole-grid search for every single word
static std::vector<std::string> find_words(Grid& board,
                                           const std::vector<std::string>& words) {
    std::vector<std::string> found;
    for (const std::string& w : words) {
        bool hit = false;
        for (std::size_t r = 0; r < board.size() && !hit; ++r) {
            for (std::size_t c = 0; c < board[0].size() && !hit; ++c) {
                if (exists_from(board, r, c, w, 0)) {
                    found.push_back(w);
                    hit = true;
                }
            }
        }
    }
    return found;
}

int main() {
    Grid b = {
        {'o', 'a', 'a', 'n'},
        {'e', 't', 'a', 'e'},
        {'i', 'h', 'k', 'r'},
        {'i', 'f', 'l', 'v'},
    };
    auto r = find_words(b, {"oath", "pea", "eat", "rain"});
    std::sort(r.begin(), r.end());
    // correct output, produced the slow way
    assert((r == std::vector<std::string>{"eat", "oath"}));
    return 0;
}
