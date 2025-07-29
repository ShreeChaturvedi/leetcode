#include <cassert>
#include <vector>

// sink one island: flip its connected land to water
void sink(std::vector<std::vector<char>>& grid, std::size_t r, std::size_t c) {
    if (grid[r][c] != '1') return;              // water, or already sunk
    grid[r][c] = '0';                           // mark visited BEFORE recursing
    if (r + 1 < grid.size())    sink(grid, r + 1, c);   // down
    if (r > 0)                  sink(grid, r - 1, c);   // up
    if (c + 1 < grid[0].size()) sink(grid, r, c + 1);   // right
    if (c > 0)                  sink(grid, r, c - 1);   // left
}

int num_islands(std::vector<std::vector<char>>& grid) {
    int count = 0;
    for (std::size_t r = 0; r < grid.size(); ++r) {
        for (std::size_t c = 0; c < grid[0].size(); ++c) {
            if (grid[r][c] == '1') {            // unvisited land: a new island
                ++count;
                sink(grid, r, c);               // erase its whole component
            }
        }
    }
    return count;
}

int main() {
    // sink mutates the grid, so hand each call its own copy of the board
    auto run = [](std::vector<std::vector<char>> g) { return num_islands(g); };

    assert(run({{'1', '1'}, {'1', '1'}}) == 1);   // one solid block
    assert(run({{'1', '0'}, {'0', '1'}}) == 2);   // diagonal cells stay separate

    assert(run({                                  // the animation grid
        {'1', '1', '0', '0'},
        {'1', '0', '0', '1'},
        {'0', '0', '0', '0'},
        {'0', '1', '1', '0'},
    }) == 3);

    // edge cases
    assert(run({{'0', '0', '0'}}) == 0);          // all water
    assert(run({{'1'}}) == 1);                    // single land cell
    assert(run({{'1', '0', '1', '0', '1'}}) == 3); // one row, alternating land

    // one large snake-shaped island, exercises deep recursion in every direction
    assert(run({
        {'1', '1', '1'},
        {'0', '0', '1'},
        {'1', '1', '1'},
    }) == 1);

    return 0;
}
