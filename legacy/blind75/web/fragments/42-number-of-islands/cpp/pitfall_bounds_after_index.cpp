// PITFALL PROOF: indexes grid[r][c] first, then checks the bounds. Compiles clean.
// Signed indices let a neighbor go to -1 or past the last row/col. Because the range
// test sits AFTER the read, sink indexes an out-of-range cell before the guard can
// stop it. Test the bounds before touching grid[r][c], or guard each recursive call.
#include <vector>

// BUG: bounds checked one line too late, after grid[r][c] is already read
void sink(std::vector<std::vector<char>>& grid, int r, int c) {
    int rows = static_cast<int>(grid.size());
    int cols = static_cast<int>(grid[0].size());
    if (grid[r][c] != '1') return;                          // reads grid[r][c] first
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;   // ...bounds, one line too late
    grid[r][c] = '0';
    sink(grid, r + 1, c);                                   // may pass r == rows
    sink(grid, r - 1, c);                                   // may pass r == -1
    sink(grid, r, c + 1);
    sink(grid, r, c - 1);
}

int num_islands(std::vector<std::vector<char>>& grid) {
    int count = 0;
    for (int r = 0; r < static_cast<int>(grid.size()); ++r)
        for (int c = 0; c < static_cast<int>(grid[0].size()); ++c)
            if (grid[r][c] == '1') { ++count; sink(grid, r, c); }
    return count;
}

int main() {
    // sink(0,0) sinks the cell, then recurses to (-1,0): grid[-1][0] is read before the
    // r < 0 guard runs. Out-of-range access, undefined behavior (ASan aborts here).
    // Left uncalled so this proof exits cleanly.
    return 0;
}
