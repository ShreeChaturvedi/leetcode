// PITFALL PROOF: seeds prev2 = 0 instead of 1. Compiles clean, undercounts.
// The empty prefix has one decoding, so the first two-digit code loses its contribution.
#include <cassert>
#include <string>
#include <cstddef>

int num_decodings(const std::string& s) {
    if (s.empty()) return 0;
    int prev2 = 0;                          // BUG: empty prefix has 1 decoding, not 0
    int prev1 = (s[0] != '0') ? 1 : 0;
    for (std::size_t i = 1; i < s.size(); ++i) {
        int cur = 0;
        if (s[i] != '0') cur += prev1;
        int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
        if (two >= 10 && two <= 26) cur += prev2;   // adds 0 the first time
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {
    assert(num_decodings("12") == 1);      // correct is 2, the 12 path adds 0
    assert(num_decodings("226") == 2);     // correct is 3
    return 0;
}
