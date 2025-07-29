// PITFALL PROOF: recurses into diagonal neighbors too. Compiles clean, wrong count.
// Islands connect only through up, down, left, right. Sinking diagonals merges land
// that should be separate islands, so the count comes out too low.
#include <cassert>
#include <vector>

// BUG: four diagonal recursions added, so diagonally touching land is over-connected
void sink(std::vector<std::vector<char>>& grid, std::size_t r, std::size_t c) {
    if (grid[r][c] != '1') return;
    grid[r][c] = '0';
    if (r + 1 < grid.size())                            sink(grid, r + 1, c);
    if (r > 0)                                          sink(grid, r - 1, c);
    if (c + 1 < grid[0].size())                         sink(grid, r, c + 1);
    if (c > 0)                                          sink(grid, r, c - 1);
    if (r + 1 < grid.size() && c + 1 < grid[0].size())  sink(grid, r + 1, c + 1);   // diagonal
    if (r + 1 < grid.size() && c > 0)                   sink(grid, r + 1, c - 1);   // diagonal
    if (r > 0 && c + 1 < grid[0].size())                sink(grid, r - 1, c + 1);   // diagonal
    if (r > 0 && c > 0)                                 sink(grid, r - 1, c - 1);   // diagonal
}

int num_islands(std::vector<std::vector<char>>& grid) {
    int count = 0;
    for (std::size_t r = 0; r < grid.size(); ++r)
        for (std::size_t c = 0; c < grid[0].size(); ++c)
            if (grid[r][c] == '1') { ++count; sink(grid, r, c); }
    return count;
}

int main() {
    // two cells touch only at a corner: the correct answer is 2 separate islands,
    // but the diagonal recursion sinks both from one start and reports a single island.
    std::vector<std::vector<char>> g = {
        {'1', '0'},
        {'0', '1'},
    };
    assert(num_islands(g) == 1);   // wrong: the correct count is 2

    return 0;
}
