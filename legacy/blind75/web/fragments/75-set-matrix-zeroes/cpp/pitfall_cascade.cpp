// PITFALL PROOF: zeros a row and column the instant a zero is found. Compiles clean,
// cascades. The fresh zeros are re-read by the same scan as if they were originals.
#include <cassert>
#include <vector>
#include <cstddef>

void zero_row_and_col(std::vector<std::vector<int>>& m, std::size_t r, std::size_t c) {
    std::size_t rows = m.size(), cols = m[0].size();
    for (std::size_t j = 0; j < cols; ++j) m[r][j] = 0;
    for (std::size_t i = 0; i < rows; ++i) m[i][c] = 0;
}

void set_zeroes_bug(std::vector<std::vector<int>>& m) {
    std::size_t rows = m.size(), cols = m[0].size();
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            if (m[r][c] == 0)
                zero_row_and_col(m, r, c);   // BUG: mutate during the scan
}

int main() {
    using M = std::vector<std::vector<int>>;
    M a = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    set_zeroes_bug(a);
    // correct is {{1,0,1},{0,0,0},{1,0,1}}; the fresh zeros keep triggering more wipes
    assert((a == M{{1, 0, 0}, {0, 0, 0}, {0, 0, 0}}));
    return 0;
}
