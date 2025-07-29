// PITFALL PROOF: unsigned wall bounds. Isolated because the real bug is an out-of-bounds
// walk / non-terminating loop that cannot be asserted safely. When a wall is decremented
// below its opposite, std::size_t wraps to a huge value instead of going negative, so the
// crossing guard top <= bottom stays true forever. Crossing bounds must be signed int.
#include <cassert>
#include <cstddef>
#include <limits>

int main() {
    // after consuming the only row of a 1-row matrix, the bottom wall is pulled up from 0
    std::size_t top = 0, bottom = 0;
    --bottom;                                                      // wraps, not -1
    assert(bottom == std::numeric_limits<std::size_t>::max());
    assert(top <= bottom);   // BUG: guard never fails, the walk runs off the matrix
    return 0;
}
