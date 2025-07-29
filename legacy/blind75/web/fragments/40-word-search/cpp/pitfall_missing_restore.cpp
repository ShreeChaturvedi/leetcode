// PITFALL PROOF: never restores b[r][c] on retreat. Compiles clean, wrong result.
// The '#' marks from a failed branch are never cleared, so cells that a later
// branch legitimately needs are seen as already used, and a present word is missed.
#include <cassert>
#include <vector>
#include <string>

// BUG: no `b[r][c] = saved;` before returning false
bool dfs(std::vector<std::vector<char>>& b, const std::string& w,
         std::size_t r, std::size_t c, std::size_t pos) {
    if (b[r][c] != w[pos]) return false;
    if (pos + 1 == w.size()) return true;
    b[r][c] = '#';                             // mark on-path...
    if (r + 1 < b.size()    && dfs(b, w, r + 1, c, pos + 1)) return true;
    if (r > 0               && dfs(b, w, r - 1, c, pos + 1)) return true;
    if (c + 1 < b[0].size() && dfs(b, w, r, c + 1, pos + 1)) return true;
    if (c > 0               && dfs(b, w, r, c - 1, pos + 1)) return true;
    return false;                              // ...never un-marked
}

bool exist(std::vector<std::vector<char>>& b, const std::string& w) {
    for (std::size_t r = 0; r < b.size(); ++r)
        for (std::size_t c = 0; c < b[0].size(); ++c)
            if (dfs(b, w, r, c, 0)) return true;
    return false;
}

int main() {
    // "AAB" really is here: A(r1,c1) -> A(r1,c0) -> B(r0,c0), so the true answer is true.
    // But the first A-branches mark cells and never free them, so the search stalls.
    std::vector<std::vector<char>> b = {
        {'B', 'A', 'A'},
        {'A', 'A', 'A'},
    };
    assert(exist(b, "AAB") == false);   // wrong: the correct answer is true
    return 0;
}
