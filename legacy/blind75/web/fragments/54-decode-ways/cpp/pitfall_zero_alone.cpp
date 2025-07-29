// PITFALL PROOF: takes the one-digit branch unconditionally. Compiles clean, overcounts.
// Without the s[i] != '0' guard a standalone '0' is treated as a decodable letter.
#include <cassert>
#include <string>
#include <cstddef>

int num_decodings(const std::string& s) {
    if (s.empty()) return 0;
    int prev2 = 1;
    int prev1 = (s[0] != '0') ? 1 : 0;
    for (std::size_t i = 1; i < s.size(); ++i) {
        int cur = 0;
        cur += prev1;                               // BUG: no s[i] != '0' guard, counts lone '0'
        int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
        if (two >= 10 && two <= 26) cur += prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

int main() {
    assert(num_decodings("10") == 2);      // correct is 1, '0' cannot stand alone
    assert(num_decodings("100") == 2);     // correct is 0
    return 0;
}
