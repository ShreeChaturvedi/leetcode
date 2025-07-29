#include <cassert>
#include <vector>
#include <cstddef>
#include <unordered_set>

// record every zero row and zero col, then blank them in a second pass
void set_zeroes(std::vector<std::vector<int>>& m) {
    std::size_t rows = m.size(), cols = m[0].size();
    std::unordered_set<std::size_t> zero_rows, zero_cols;
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            if (m[r][c] == 0) {
                zero_rows.insert(r);
                zero_cols.insert(c);
            }
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            if (zero_rows.contains(r) || zero_cols.contains(c))
                m[r][c] = 0;
}

int main() {
    using M = std::vector<std::vector<int>>;
    M a = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};             // example 1
    set_zeroes(a);
    assert((a == M{{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}));

    M b = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};    // example 2
    set_zeroes(b);
    assert((b == M{{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}}));

    M c = {{1, 1, 1, 1}, {1, 0, 1, 1}, {1, 1, 1, 1}, {1, 1, 0, 1}};   // the animation matrix
    set_zeroes(c);
    assert((c == M{{1, 0, 0, 1}, {0, 0, 0, 0}, {1, 0, 0, 1}, {0, 0, 0, 0}}));

    M d = {{1, 2}, {3, 4}};                              // edge: no zeros, unchanged
    set_zeroes(d);
    assert((d == M{{1, 2}, {3, 4}}));

    M e = {{5, 0, 7}};                                   // edge: single row
    set_zeroes(e);
    assert((e == M{{0, 0, 0}}));

    M g = {{0}};                                         // edge: 1x1 zero
    set_zeroes(g);
    assert((g == M{{0}}));
    return 0;
}
