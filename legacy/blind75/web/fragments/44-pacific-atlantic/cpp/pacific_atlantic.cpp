#include <vector>
#include <utility>
#include <cstddef>
#include <algorithm>
#include <cassert>

// water climbs from an ocean cell to a neighbor only if that neighbor is >= as high
void climb(const std::vector<std::vector<int>>& h, std::vector<std::vector<bool>>& seen,
           std::size_t r, std::size_t c) {
    seen[r][c] = true;                                       // this cell drains to the ocean
    if (r + 1 < h.size()    && !seen[r + 1][c] && h[r + 1][c] >= h[r][c]) climb(h, seen, r + 1, c);
    if (r > 0               && !seen[r - 1][c] && h[r - 1][c] >= h[r][c]) climb(h, seen, r - 1, c);
    if (c + 1 < h[0].size() && !seen[r][c + 1] && h[r][c + 1] >= h[r][c]) climb(h, seen, r, c + 1);
    if (c > 0               && !seen[r][c - 1] && h[r][c - 1] >= h[r][c]) climb(h, seen, r, c - 1);
}

std::vector<std::pair<std::size_t, std::size_t>>
pacific_atlantic(const std::vector<std::vector<int>>& h) {
    std::size_t m = h.size(), n = h[0].size();
    std::vector<std::vector<bool>> pac(m, std::vector<bool>(n));
    std::vector<std::vector<bool>> atl(m, std::vector<bool>(n));
    for (std::size_t r = 0; r < m; ++r) { climb(h, pac, r, 0); climb(h, atl, r, n - 1); }
    for (std::size_t c = 0; c < n; ++c) { climb(h, pac, 0, c); climb(h, atl, m - 1, c); }
    std::vector<std::pair<std::size_t, std::size_t>> both;
    for (std::size_t r = 0; r < m; ++r)
        for (std::size_t c = 0; c < n; ++c)
            if (pac[r][c] && atl[r][c]) both.push_back({r, c});
    return both;
}

int main() {
    // example: the classic 5x5 grid -> 7 cells drain to both oceans
    std::vector<std::vector<int>> g = {
        {1, 2, 2, 3, 5},
        {3, 2, 3, 4, 4},
        {2, 4, 5, 3, 1},
        {6, 7, 1, 4, 5},
        {5, 1, 1, 2, 4},
    };
    auto got = pacific_atlantic(g);
    std::sort(got.begin(), got.end());
    std::vector<std::pair<std::size_t, std::size_t>> want = {
        {0, 4}, {1, 3}, {1, 4}, {2, 2}, {3, 0}, {3, 1}, {4, 0}};
    assert(got == want);

    // example: a lone cell sits on every edge, so it touches both oceans
    std::vector<std::vector<int>> one = {{1}};
    auto got1 = pacific_atlantic(one);
    std::vector<std::pair<std::size_t, std::size_t>> want1 = {{0, 0}};
    assert(got1 == want1);

    // example: 2x2, only the low corner (0,0) fails to reach the atlantic
    std::vector<std::vector<int>> two = {{1, 2}, {4, 3}};
    auto got2 = pacific_atlantic(two);
    std::sort(got2.begin(), got2.end());
    std::vector<std::pair<std::size_t, std::size_t>> want2 = {{0, 1}, {1, 0}, {1, 1}};
    assert(got2 == want2);

    // edge case: a flat plateau. equal-height climbing (>=) reaches every cell from both oceans
    std::vector<std::vector<int>> flat(3, std::vector<int>(3, 7));
    auto gotf = pacific_atlantic(flat);
    assert(gotf.size() == 9);

    return 0;
}
