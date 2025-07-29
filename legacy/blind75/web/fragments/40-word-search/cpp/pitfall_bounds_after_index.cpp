// PITFALL PROOF: guards the bound AFTER the recursive call that indexes the grid.
// Compiles clean under -Werror. `dfs(r + 1, ...)` runs first and indexes b[r + 1][c]
// before `r + 1 < b.size()` is ever evaluated, so a move off the bottom row reads out
// of range. && short-circuits left to right, so the bound must be the left operand.
// Demonstrated deterministically with -fsanitize=address (heap-buffer-overflow / OOB);
// a plain run is undefined behavior by design.
#include <vector>
#include <string>

// BUG: bound sits to the RIGHT of the call, so it can't short-circuit the index
bool dfs(std::vector<std::vector<char>>& b, const std::string& w,
         std::size_t r, std::size_t c, std::size_t pos) {
    if (b[r][c] != w[pos]) return false;
    if (pos + 1 == w.size()) return true;
    char saved = b[r][c];
    b[r][c] = '#';
    if (dfs(b, w, r + 1, c, pos + 1) && r + 1 < b.size()) return true;       // reads b[r+1][c] first
    if (r > 0               && dfs(b, w, r - 1, c, pos + 1)) return true;
    if (c + 1 < b[0].size() && dfs(b, w, r, c + 1, pos + 1)) return true;
    if (c > 0               && dfs(b, w, r, c - 1, pos + 1)) return true;
    b[r][c] = saved;
    return false;
}

bool exist(std::vector<std::vector<char>>& b, const std::string& w) {
    for (std::size_t r = 0; r < b.size(); ++r)
        for (std::size_t c = 0; c < b[0].size(); ++c)
            if (dfs(b, w, r, c, 0)) return true;
    return false;
}

int main() {
    // one row: after matching A the down move recurses to row 1, which does not exist,
    // and dfs indexes b[1][0] before the bound check can stop it.
    std::vector<std::vector<char>> b = {{'A', 'B'}};
    (void) exist(b, "AB");   // out-of-range read on the down move; ASan aborts here
    return 0;
}
