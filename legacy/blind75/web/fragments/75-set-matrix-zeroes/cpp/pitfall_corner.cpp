// PITFALL PROOF: uses the single corner m[0][0] to decide both row 0 and col 0.
// Compiles clean, wrong result. The corner cannot say WHICH line held a zero.
#include <cassert>
#include <vector>
#include <cstddef>

void set_zeroes_bug(std::vector<std::vector<int>>& m) {
    std::size_t rows = m.size(), cols = m[0].size();
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            if (m[r][c] == 0) {
                m[r][0] = 0;
                m[0][c] = 0;
            }
    for (std::size_t r = 1; r < rows; ++r)
        for (std::size_t c = 1; c < cols; ++c)
            if (m[r][0] == 0 || m[0][c] == 0)
                m[r][c] = 0;
    // BUG: one shared marker cannot distinguish row 0 from col 0
    if (m[0][0] == 0) {
        for (std::size_t c = 0; c < cols; ++c) m[0][c] = 0;
        for (std::size_t r = 0; r < rows; ++r) m[r][0] = 0;
    }
}

int main() {
    using M = std::vector<std::vector<int>>;
    M a = {{1, 2, 3}, {0, 4, 5}, {6, 7, 8}};   // only col 0 holds a zero, row 0 does not
    set_zeroes_bug(a);
    // correct is {{0,2,3},{0,0,0},{0,7,8}}; the corner wrongly blanks all of row 0
    assert((a == M{{0, 0, 0}, {0, 0, 0}, {0, 7, 8}}));
    return 0;
}
