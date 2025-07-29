// PITFALL PROOF: clears row 0 and col 0 before wiping the interior. Compiles clean,
// over-zeros. Once a bank line is blanked, the interior wipe reads the erased markers.
#include <cassert>
#include <vector>
#include <cstddef>

void set_zeroes_bug(std::vector<std::vector<int>>& m) {
    std::size_t rows = m.size(), cols = m[0].size();
    bool row0 = false, col0 = false;
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            if (m[r][c] == 0) {
                if (r == 0) row0 = true;
                if (c == 0) col0 = true;
                m[r][0] = 0;
                m[0][c] = 0;
            }
    // BUG: pass 3 before pass 2, blanking the flags the wipe still needs
    if (row0)
        for (std::size_t c = 0; c < cols; ++c) m[0][c] = 0;
    if (col0)
        for (std::size_t r = 0; r < rows; ++r) m[r][0] = 0;
    for (std::size_t r = 1; r < rows; ++r)
        for (std::size_t c = 1; c < cols; ++c)
            if (m[r][0] == 0 || m[0][c] == 0)
                m[r][c] = 0;
}

int main() {
    using M = std::vector<std::vector<int>>;
    M b = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    set_zeroes_bug(b);
    // correct is {{0,0,0,0},{0,4,5,0},{0,3,1,0}}; col 0 gets blanked, so every row looks marked
    assert((b == M{{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}));
    return 0;
}
