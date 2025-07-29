// PITFALL PROOF: top-down recursion over every coin with no cache. Compiles clean and
// returns the CORRECT answer, but every call re-solves the same amounts, so the work
// branches to O(coins^amount). The point: same answer, exponential cost. Memoize each
// amount (or fill a table bottom up) to collapse it to O(amount x coins).
#include <cassert>
#include <climits>
#include <vector>
#include <algorithm>

int fewest(const std::vector<int>& coins, int amount) {
    if (amount == 0) {
        return 0;
    }
    if (amount < 0) {
        return -1;
    }
    int best = INT_MAX;
    for (const int c : coins) {
        int sub = fewest(coins, amount - c);       // re-solves from scratch, no cache
        if (sub != -1) {
            best = std::min(best, sub + 1);
        }
    }
    return best == INT_MAX ? -1 : best;
}

int main() {
    assert(fewest({1, 2, 5}, 11) == 3);        // correct, just slow
    assert(fewest({2}, 3) == -1);
    assert(fewest({1}, 0) == 0);
    assert(fewest({1, 2, 5}, 7) == 2);

    return 0;
}
