// PITFALL: no `if (lo == 0) break;` guard, so --lo wraps std::size_t to a huge value and
// the next s[lo] reads far off the front of the string (undefined behavior). Demonstrated
// here via the wrap itself, without performing the out-of-bounds read.
#include <cassert>
#include <string>
#include <cstddef>
#include <limits>

// BUG: drops the lo == 0 guard before --lo
int expand_unguarded(const std::string& s, std::size_t lo, std::size_t hi) {
    int found = 0;
    while (hi < s.size() && s[lo] == s[hi]) {
        ++found;
        --lo;                          // when lo == 0 this wraps to SIZE_MAX
        ++hi;
    }
    return found;
}

int main() {
    std::size_t lo = 0;
    --lo;                                                     // the unguarded decrement
    assert(lo == std::numeric_limits<std::size_t>::max());   // wrapped, s[lo] would be far OOB
    (void)&expand_unguarded;                                 // referenced so it is part of the build
    return 0;
}
