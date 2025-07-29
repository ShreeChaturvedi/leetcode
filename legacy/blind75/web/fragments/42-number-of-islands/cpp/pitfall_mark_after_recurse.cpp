// PITFALL PROOF: overwrites grid[r][c] to '0' AFTER recursing, not before.
// Compiles clean under -Werror. While a cell is still '1' it recurses into a
// neighbor, that neighbor recurses right back into the still-'1' cell, and the two
// bounce forever until the stack overflows. Mark the cell visited before recursing.
#include <vector>

// BUG: the visit mark is the LAST statement, so recursion still sees this cell as land
void sink(std::vector<std::vector<char>>& grid, std::size_t r, std::size_t c) {
    if (grid[r][c] != '1') return;
    if (r + 1 < grid.size())    sink(grid, r + 1, c);   // recurse while still '1'...
    if (r > 0)                  sink(grid, r - 1, c);
    if (c + 1 < grid[0].size()) sink(grid, r, c + 1);
    if (c > 0)                  sink(grid, r, c - 1);
    grid[r][c] = '0';                                   // ...marked only now, too late
}

int num_islands(std::vector<std::vector<char>>& grid) {
    int count = 0;
    for (std::size_t r = 0; r < grid.size(); ++r)
        for (std::size_t c = 0; c < grid[0].size(); ++c)
            if (grid[r][c] == '1') { ++count; sink(grid, r, c); }
    return count;
}

int main() {
    // Two horizontally adjacent land cells are enough: sink(0,0) recurses right into
    // (0,1) while (0,0) is still '1', and (0,1) recurses left back into (0,0), forever.
    // Left uncalled so this proof terminates; running it stack-overflows by design.
    return 0;
}
