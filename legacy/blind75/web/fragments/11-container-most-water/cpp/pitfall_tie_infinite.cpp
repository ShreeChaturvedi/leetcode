// PITFALL PROOF: the tie falls through, so neither pointer moves and the loop
// spins forever. A step guard stands in for "forever" so the proof terminates:
// on equal walls the guard trips, showing the pointers never advance.
#include <cassert>
#include <vector>
#include <algorithm>

// returns true if the loop stalls (would run forever) within the guard budget
bool loops_forever(const std::vector<int>& heights) {
    int left = 0;
    int right = static_cast<int>(heights.size()) - 1;
    std::size_t steps = 0;
    const std::size_t guard = 4 * heights.size();
    while (left < right) {
        if (++steps > guard) return true;
        // best = std::max(best, ...);  // omitted, we only watch the pointers
        if (heights[left] < heights[right]) ++left;
        else if (heights[left] > heights[right]) --right;   // BUG: tie moves nothing
    }
    return false;
}

int main() {
    assert(loops_forever({5, 5}));                    // equal walls: stalls at once
    assert(loops_forever({3, 7, 7, 3}));              // shrinks to a tie, then stalls
    assert(!loops_forever({1, 2, 3}));                // no tie reached: terminates
    return 0;
}
