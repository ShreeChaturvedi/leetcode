// PITFALL PROOF: matches b[r][c] against w[pos + 1] instead of w[pos].
// Compiles clean, wrong result: the current cell is tested against the NEXT letter,
// so word[0] is never checked and every real match is rejected.
#include <cassert>
#include <vector>
#include <string>

// BUG: compares the current cell to w[pos + 1]
bool dfs(std::vector<std::vector<char>>& b, const std::string& w,
         std::size_t r, std::size_t c, std::size_t pos) {
    if (b[r][c] != w[pos + 1]) return false;   // should be w[pos]
    if (pos + 1 == w.size()) return true;
    char saved = b[r][c];
    b[r][c] = '#';
    if (r + 1 < b.size()    && dfs(b, w, r + 1, c, pos + 1)) return true;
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
    // "A" is plainly in this 1x1 board, but w[pos + 1] reads w[1] (the '\0' terminator),
    // which never equals 'A', so the search wrongly reports absent.
    std::vector<std::vector<char>> one = {{'A'}};
    assert(exist(one, "A") == false);   // wrong: the correct answer is true

    // "AB" is the whole board, yet it is rejected the same way.
    std::vector<std::vector<char>> two = {{'A', 'B'}};
    assert(exist(two, "AB") == false);  // wrong: the correct answer is true
    return 0;
}
