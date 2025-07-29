#include <cassert>
#include <vector>
#include <cstddef>

// row 0 and col 0 hold the markers. two bools remember whether
// those two lines themselves began with a zero.
void set_zeroes(std::vector<std::vector<int>>& m) {
    std::size_t rows = m.size(), cols = m[0].size();
    bool row0 = false, col0 = false;
    // pass 1: fold each zero into its row-0 and col-0 marker
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            if (m[r][c] == 0) {
                if (r == 0) row0 = true;
                if (c == 0) col0 = true;
                m[r][0] = 0;
                m[0][c] = 0;
            }
    // pass 2: wipe the interior from the marks, before row 0 / col 0
    for (std::size_t r = 1; r < rows; ++r)
        for (std::size_t c = 1; c < cols; ++c)
            if (m[r][0] == 0 || m[0][c] == 0)
                m[r][c] = 0;
    // pass 3: now clear row 0 and col 0 themselves
    if (row0)
        for (std::size_t c = 0; c < cols; ++c) m[0][c] = 0;
    if (col0)
        for (std::size_t r = 0; r < rows; ++r) m[r][0] = 0;
}

int main() {
    using M = std::vector<std::vector<int>>;
    M a = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};             // example 1
    set_zeroes(a);
    assert((a == M{{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}));

    M b = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};    // example 2: zeros on row 0 and col 0, both bools fire
    set_zeroes(b);
    assert((b == M{{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}}));

    M c = {{1, 1, 1, 1}, {1, 0, 1, 1}, {1, 1, 1, 1}, {1, 1, 0, 1}};   // the animation matrix, both bools stay false
    set_zeroes(c);
    assert((c == M{{1, 0, 0, 1}, {0, 0, 0, 0}, {1, 0, 0, 1}, {0, 0, 0, 0}}));

    M d = {{1, 2}, {3, 4}};                              // edge: no zeros, unchanged
    set_zeroes(d);
    assert((d == M{{1, 2}, {3, 4}}));

    M e = {{5, 0, 7}};                                   // edge: single row, row0 bool true
    set_zeroes(e);
    assert((e == M{{0, 0, 0}}));

    M f = {{5}, {0}, {7}};                               // edge: single column, col0 bool true
    set_zeroes(f);
    assert((f == M{{0}, {0}, {0}}));

    M g = {{0}};                                         // edge: 1x1 zero
    set_zeroes(g);
    assert((g == M{{0}}));
    return 0;
}
