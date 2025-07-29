#include <cassert>
#include <vector>
#include <string>

// grid mutated in place: '#' marks a cell currently on the path
bool dfs(std::vector<std::vector<char>>& b, const std::string& w,
         std::size_t r, std::size_t c, std::size_t pos) {
    if (b[r][c] != w[pos]) return false;       // cell can't extend the match
    if (pos + 1 == w.size()) return true;      // whole word matched
    char saved = b[r][c];                      // remember this letter
    b[r][c] = '#';                             // mark on-path, block revisits
    if (r + 1 < b.size()    && dfs(b, w, r + 1, c, pos + 1)) return true;    // down
    if (r > 0               && dfs(b, w, r - 1, c, pos + 1)) return true;    // up
    if (c + 1 < b[0].size() && dfs(b, w, r, c + 1, pos + 1)) return true;    // right
    if (c > 0               && dfs(b, w, r, c - 1, pos + 1)) return true;    // left
    b[r][c] = saved;                           // retreat: restore for others
    return false;                              // dead end, this cell fails
}

bool exist(std::vector<std::vector<char>>& b, const std::string& w) {
    for (std::size_t r = 0; r < b.size(); ++r)
        for (std::size_t c = 0; c < b[0].size(); ++c)
            if (dfs(b, w, r, c, 0)) return true;   // try every start cell
    return false;
}

int main() {
    // a successful search leaves '#' marks (it unwinds via return true), so give
    // every call its own copy of the board rather than reusing one reference.
    auto run = [](std::vector<std::vector<char>> b, const std::string& w) {
        return exist(b, w);
    };

    // classic LeetCode board
    std::vector<std::vector<char>> classic = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'},
    };
    assert(run(classic, "ABCCED") == true);   // snake through the grid
    assert(run(classic, "SEE") == true);       // needs a backtrack off the first S
    assert(run(classic, "ABCB") == false);     // no unused B to finish

    // the animation board: one misleading branch then the real path
    std::vector<std::vector<char>> anim = {
        {'C', 'O', 'D', 'E'},
        {'A', 'D', 'B', 'S'},
        {'K', 'E', 'L', 'M'},
    };
    assert(run(anim, "CODES") == true);        // C O D E S, the traced path
    assert(run(anim, "CODED") == false);       // no second D reachable at the end

    // edge cases
    std::vector<std::vector<char>> one = {{'A'}};
    assert(run(one, "A") == true);             // single cell, single letter
    assert(run(one, "AA") == false);           // cannot reuse the only cell

    // reuse across branches must work (restore matters)
    std::vector<std::vector<char>> reuse = {
        {'B', 'A', 'A'},
        {'A', 'A', 'A'},
    };
    assert(run(reuse, "AAB") == true);         // a failed branch must free its cells

    return 0;
}
